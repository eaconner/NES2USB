#include "NES2USB.h"

extern "C" {
controllerType thisController;
}

/* Number of bits read from the attached controller (8, 16, 32 or 64 depending on the protocol
 * selected by the jumpers), and the raw per-bit samples captured on the data line.
 */
uint8_t dataSize;
uint8_t rawData[80];

/* Neutral (centred) axis values for the GameCube controller, captured at startup and used as
 * the origin for its analog axes.
 */
static uint8_t GCOriginX = 0x80;
static uint8_t GCOriginY = 0x80;
static uint8_t GCOriginCX = 0x80;
static uint8_t GCOriginCY = 0x80;

/* Assemble 8 consecutive samples of rawData, starting at the given bit offset, into a single
 * byte with the first sample as the most significant bit.
 */
static uint8_t ReadRawByte(const uint8_t FirstBit) {
	uint8_t Value = 0;

	for (uint8_t i = 0; i < 8; i++) {
		if (rawData[FirstBit + i]) {
			Value |= (uint8_t)(0x80 >> i);
		}
	}

	return Value;
}

/* Split a byte into 8 individual samples and write them into rawData starting at the given bit
 * offset, with the most significant bit first.
 */
static void WriteRawByte(const uint8_t FirstBit, const uint8_t Value) {
	for (uint8_t i = 0; i < 8; i++) {
		rawData[FirstBit + i] = (Value & (uint8_t)(0x80 >> i)) != 0;
	}
}

/* Reset the raw state to a neutral controller: clear all captured bits, and for the GameCube
 * controller re-write the stick/trigger values so the axes read as centred.
 */
static void SetNeutralRawData(void) {
	memset(rawData, 0, sizeof(rawData));

	if (thisController == GC) {
		WriteRawByte(16, GCOriginX);
		WriteRawByte(24, GCOriginY);
		WriteRawByte(32, GCOriginCX);
		WriteRawByte(40, GCOriginCY);
	}
}

/* Convert a raw GameCube axis value into a signed value centred on the controller's calibrated
 * origin, saturating to the -128..127 range used by the HID report.
 */
static int8_t CenterGameCubeAxis(const uint8_t Value, const uint8_t Origin) {
	int16_t CenteredValue = (int16_t)Value - Origin;

	if (CenteredValue < -128) {
		CenteredValue = -128;
	} else if (CenteredValue > 127) {
		CenteredValue = 127;
	}

	return (int8_t)CenteredValue;
}

/* Entry point: bring up the hardware and the USB stack, then poll the controller and report its
 * state to the host for as long as the device is powered.
 */
int main(void) {
	SetupHardware();

	GlobalInterruptEnable();

	for (;;) {
		HID_Task();
		USB_USBTask();
	}
}

/* Configure the AVR and the controller connector pins for polling mode. */
void SetupHardware(void) {
	/* Disable watchdog if enabled by bootloader/fuses */
	MCUSR &= ~(1 << WDRF);
	wdt_disable();

	/* Disable clock division */
	clock_prescale_set(clock_div_1);

	/* Hardware Initialization */
	Controller_Init();
	USB_Init();
}

void EVENT_USB_Device_Connect(void) {
	return;
}

void EVENT_USB_Device_Disconnect(void) {
	return;
}

/* Called by LUFA once the host has selected a USB configuration: set up the HID report
 * endpoint used to send controller state to the host.
 */
void EVENT_USB_Device_ConfigurationChanged(void) {
	/* Setup HID Report Endpoint */
	if (!Endpoint_ConfigureEndpoint(NES2USB_EPADDR, EP_TYPE_INTERRUPT, NES2USB_EPSIZE, 1)) {
		USB_DeviceState = DEVICE_STATE_Unattached;
		USB_Disable();
	}
}

/* Called by LUFA on control endpoint requests. Only the HID class-specific Get Report request is
 * handled here; the report is read from the controller and returned as a HID report packet.
 */
void EVENT_USB_Device_ControlRequest(void) {
	/* Handle HID Class specific requests */
	switch (USB_ControlRequest.bRequest) {
		case HID_REQ_GetReport:
			/* Only respond to a Get Report addressed to our interface and report ID */
			if ((USB_ControlRequest.bmRequestType == (REQDIR_DEVICETOHOST | REQTYPE_CLASS | REQREC_INTERFACE)) &&
				(USB_ControlRequest.wIndex == INTERFACE_ID_Joystick) &&
				(USB_ControlRequest.wValue == ((HID_REPORT_ITEM_In + 1) << 8))) {
				USB_JoystickReport_Data_t JoystickReportData;

				/* Create the next HID report to send to the host */
				GetNextReport(&JoystickReportData);

				Endpoint_ClearSETUP();

				/* Write the report data to the control endpoint */
				Endpoint_Write_Control_Stream_LE(&JoystickReportData, sizeof(JoystickReportData));
				Endpoint_ClearOUT();
			} else {
				Endpoint_StallTransaction();
			}

			break;
	}
}

/* Read the current state of the controller and encode it into the next HID report: buttons,
 * main stick axes, and (for the GameCube) the analog triggers and C-stick axes.
 */
void GetNextReport(USB_JoystickReport_Data_t* const ReportData) {
	uint64_t Status = Controller_Status();

	/* Clear the report contents */
	memset(ReportData, 0, sizeof(USB_JoystickReport_Data_t));

	/* NES and SNES controllers report active-low button bits: a pressed button reads as 0. */
	if (thisController == NES) {
		if (!(Status & (1 << NES_A_BTN))) {
			ReportData->Buttons |= (1 << 4);
		}

		if (!(Status & (1 << NES_B_BTN))) {
			ReportData->Buttons |= (1 << 5);
		}

		if (!(Status & (1 << NES_START_BTN))) {
			ReportData->Buttons |= (1 << 6);
		}

		if (!(Status & (1 << NES_SELECT_BTN))) {
			ReportData->Buttons |= (1 << 7);
		}

		if (!(Status & (1 << NES_UP))) {
			ReportData->Buttons |= (1 << 0);
			ReportData->Y = -100;
		} else if (!(Status & (1 << NES_DOWN))) {
			ReportData->Buttons |= (1 << 1);
			ReportData->Y = 100;
		}

		if (!(Status & (1 << NES_LEFT))) {
			ReportData->Buttons |= (1 << 2);
			ReportData->X = -100;
		} else if (!(Status & (1 << NES_RIGHT))) {
			ReportData->Buttons |= (1 << 3);
			ReportData->X = 100;
		}
	} else if (thisController == SNES) {
		if (!(Status & (1 << SNES_A_BTN))) {
			ReportData->Buttons |= (1 << 0);
		}

		if (!(Status & (1 << SNES_B_BTN))) {
			ReportData->Buttons |= (1 << 1);
		}

		if (!(Status & (1 << SNES_START_BTN))) {
			ReportData->Buttons |= (1 << 2);
		}

		if (!(Status & (1 << SNES_SELECT_BTN))) {
			ReportData->Buttons |= (1 << 3);
		}

		if (!(Status & (1 << SNES_X_BTN))) {
			ReportData->Buttons |= (1 << 4);
		}

		if (!(Status & (1 << SNES_Y_BTN))) {
			ReportData->Buttons |= (1 << 5);
		}

		if (!(Status & (1 << SNES_R_BTN))) {
			ReportData->Buttons |= (1 << 6);
		}

		if (!(Status & (1 << SNES_L_BTN))) {
			ReportData->Buttons |= (1 << 7);
		}

		if (!(Status & (1 << SNES_UP))) {
			ReportData->Y = -100;
		} else if (!(Status & (1 << SNES_DOWN))) {
			ReportData->Y = 100;
		}

		if (!(Status & (1 << SNES_LEFT))) {
			ReportData->X = -100;
		} else if (!(Status & (1 << SNES_RIGHT))) {
			ReportData->X = 100;
		}
	} else if (thisController == N64) {
		if (rawData[N64_A_BTN]) {
			ReportData->Buttons |= (1 << 0);
		}

		if (rawData[N64_B_BTN]) {
			ReportData->Buttons |= (1 << 1);
		}

		if (rawData[N64_L_BTN]) {
			ReportData->Buttons |= (1 << 2);
		}

		if (rawData[N64_R_BTN]) {
			ReportData->Buttons |= (1 << 3);
		}

		if (rawData[N64_Z_BTN]) {
			ReportData->Buttons |= (1 << 4);
		}

		if (rawData[N64_START_BTN]) {
			ReportData->Buttons |= (1 << 5);
		}

		if (rawData[N64_C_UP]) {
			ReportData->Buttons |= (1 << 6);
		}

		if (rawData[N64_C_DOWN]) {
			ReportData->Buttons |= (1 << 7);
		}

		if (rawData[N64_C_LEFT]) {
			ReportData->Buttons |= (1 << 8);
		}

		if (rawData[N64_C_RIGHT]) {
			ReportData->Buttons |= (1 << 9);
		}

		if (rawData[N64_D_UP]) {
			ReportData->Buttons |= (1 << 10);
		}

		if (rawData[N64_D_DOWN]) {
			ReportData->Buttons |= (1 << 11);
		}

		if (rawData[N64_D_LEFT]) {
			ReportData->Buttons |= (1 << 12);
		}

		if (rawData[N64_D_RIGHT]) {
			ReportData->Buttons |= (1 << 13);
		}

		uint8_t tempX = ReadRawByte(16);
		uint8_t tempY = ReadRawByte(24);

		ReportData->X = tempX < 0x80 ? tempX : (int16_t)tempX - 0x100;
		ReportData->Y = tempY < 0x80 ? tempY : (int16_t)tempY - 0x100;
	} else if (thisController == GC) {
		if (rawData[GC_A_BTN]) {
			ReportData->Buttons |= (1 << 0);
		}

		if (rawData[GC_B_BTN]) {
			ReportData->Buttons |= (1 << 1);
		}

		if (rawData[GC_L_BTN]) {
			ReportData->Buttons |= (1 << 2);
		}

		if (rawData[GC_R_BTN]) {
			ReportData->Buttons |= (1 << 3);
		}

		if (rawData[GC_X_BTN]) {
			ReportData->Buttons |= (1 << 4);
		}

		if (rawData[GC_Y_BTN]) {
			ReportData->Buttons |= (1 << 5);
		}

		if (rawData[GC_Z_BTN]) {
			ReportData->Buttons |= (1 << 6);
		}

		if (rawData[GC_START_BTN]) {
			ReportData->Buttons |= (1 << 7);
		}

		if (rawData[GC_D_UP]) {
			ReportData->Buttons |= (1 << 8);
		}

		if (rawData[GC_D_DOWN]) {
			ReportData->Buttons |= (1 << 9);
		}

		if (rawData[GC_D_LEFT]) {
			ReportData->Buttons |= (1 << 10);
		}

		if (rawData[GC_D_RIGHT]) {
			ReportData->Buttons |= (1 << 11);
		}

		ReportData->X = CenterGameCubeAxis(ReadRawByte(16), GCOriginX);
		ReportData->Y = CenterGameCubeAxis(ReadRawByte(24), GCOriginY);
		ReportData->CX = CenterGameCubeAxis(ReadRawByte(32), GCOriginCX);
		ReportData->CY = CenterGameCubeAxis(ReadRawByte(40), GCOriginCY);
		ReportData->AL = ReadRawByte(48);
		ReportData->AR = ReadRawByte(56);
	}
}

/* Poll the controller once: if the host has an IN packet queued, build a joystick report from
 * the controller's current state and send it on the HID report endpoint.
 */
void HID_Task(void) {
	/* Device must be connected and configured for the task to run */
	if (USB_DeviceState != DEVICE_STATE_Configured) {
		return;
	}

	/* Select the Joystick Report Endpoint */
	Endpoint_SelectEndpoint(NES2USB_EPADDR);

	/* Check to see if the host is ready for another packet */
	if (Endpoint_IsINReady()) {
		USB_JoystickReport_Data_t JoystickReportData;

		/* Create the next HID report to send to the host */
		GetNextReport(&JoystickReportData);

		/* Write Joystick Report Data */
		Endpoint_Write_Stream_LE(&JoystickReportData, sizeof(JoystickReportData), NULL);

		/* Finalize the stream transfer to send the last packet */
		Endpoint_ClearIN();

		/* Clear the report data afterwards */
		memset(&JoystickReportData, 0, sizeof(JoystickReportData));
	}
}

/* Set up the controller connector pins and determine which controller protocol is attached by
 * reading the state of the two jumper-selection pins.
 */
void Controller_Init(void) {
	/* Pull the jumper selection pins high with the internal pull-ups before sampling them. */
	HIGH(JMP1);
	INPUT(JMP1);

	HIGH(JMP2);
	INPUT(JMP2);

	/* Drive the data line low to initialise the controller bus. */
	LOW(DATA);
	INPUT(DATA);

	/* Clock and latch lines are outputs driven by the AVR. */
	LOW(CLOCK);
	OUTPUT(CLOCK);

	LOW(LATCH);
	OUTPUT(LATCH);

	/* Read the two jumper pins as a two-bit value to select the controller protocol:
	 * both high = NES, only JMP2 high = SNES, only JMP1 high = N64, both low = GC.
	 */
	uint8_t jumpers = (READ(JMP2) << 1) + READ(JMP1);

	switch (jumpers) {
		case 3:	 // NES
			dataSize = 8;
			thisController = NES;
			break;
		case 2:	 // SNES
			dataSize = 16;
			thisController = SNES;
			break;
		case 1: // N64
			dataSize = 32;
			thisController = N64;
			break;
		case 0:	 // GC
			dataSize = 64;
			thisController = GC;
			{
				uint8_t SavedSREG = SREG;
				cli();

				/* Get ID */
				uint8_t gcCMD1[] = {0x00};
				N64_send(gcCMD1, 1);
				N64_get(24);

				/* Get the controller's stick origins */
				uint8_t gcCMD2[] = {0x41};
				N64_send(gcCMD2, 1);
				if (N64_get(80)) {
					/* Capture the neutral (centred) stick and trigger positions so that the
					 * axes can be centred on the controller's actual resting values.
					 */
					GCOriginX = ReadRawByte(16);
					GCOriginY = ReadRawByte(24);
					GCOriginCX = ReadRawByte(32);
					GCOriginCY = ReadRawByte(40);
				}

				SREG = SavedSREG;
			}
			break;
	}
}

/* Read the current state of the attached controller and return it as a single bitfield.
 * NES/SNES controllers are read directly over the shift-register style data/clock/latch lines,
 * while N64 and GameCube controllers are polled by sending a request command and reading back
 * the response bits. Interrupts are disabled around the timed N64/GC transactions.
 */
uint64_t Controller_Status(void) {
	uint64_t value = 0;
	uint8_t n64CMD[] = {0x01};
	uint8_t gcCMD[] = {0x40, 0x03, 0x02};

	switch (thisController) {
		case NES:
		case SNES:
			/* Latch the controller's button data onto the data line, then clock in each bit. */
			HIGH(LATCH);
			asm volatile ("nop\nnop\nnop\nnop\nnop\n");
			LOW(LATCH);
			asm volatile ("nop\nnop\nnop\nnop\nnop\n");

			for (int i = 0; i < dataSize; i++) {
				value |= (uint64_t)READ(DATA) << i;
				HIGH(CLOCK);
				asm volatile ("nop\nnop\nnop\nnop\nnop\n");
				LOW(CLOCK);
				asm volatile ("nop\nnop\nnop\nnop\nnop\n");
			}
			break;
		case N64:
			{
				uint8_t SavedSREG = SREG;
				cli();
				/* Send the "read buttons" command and collect the 32-bit response. */
				N64_send(n64CMD, 1);
				if (N64_get(32)) {
					for (uint8_t i = 0; i < dataSize; i++) {
						value |= (uint64_t)rawData[i] << i;
					}
				}
				SREG = SavedSREG;
			}
			break;
		case GC:
			{
				uint8_t SavedSREG = SREG;
				cli();
				/* Send the "read buttons and sticks" command and collect the 64-bit response. */
				N64_send(gcCMD, 3);
				if (N64_get(64)) {
					for (uint8_t i = 0; i < dataSize; i++) {
						value |= (uint64_t)rawData[i] << i;
					}
				}
				SREG = SavedSREG;
			}
			break;
	}

	return value;
}

/* Send a command to an N64 or GameCube controller over its serial-like data line: each byte is
 * clocked out MSB first, where a short low pulse followed by a long high pulse is a 0 bit and the
 * reverse is a 1 bit.
 */
void N64_send(uint8_t *buffer, uint8_t length) {
	uint8_t bits;

	// This routine is very carefully timed by examining the assembly output.
	// Do not change any statements, it could throw the timings off
	//
	// We get 16 cycles per microsecond, which should be plenty, but we need to
	// be conservative. Most assembly ops take 1 cycle, but a few take 2
	//
	// I use manually constructed for-loops out of gotos so I have more control
	// over the outputted assembly. I can insert nops where it was impossible
	// with a for loop

	asm volatile (";Starting outer for loop");
	outer_loop: {
		asm volatile (";Starting inner for loop");
		bits = 8;
	inner_loop: {
			// Starting a bit, set the line low
			asm volatile (";Setting line to low");
			OUTPUT(DATA); // 1 op, 2 cycles
			LOW(DATA);

			asm volatile (";branching");
			if (*buffer >> 7) {
				asm volatile (";Bit is a 1");
				// 1 bit
				// remain low for 1us, then go high for 3us
				// nop block 1
				asm volatile ("nop\nnop\nnop\nnop\nnop\n");

				asm volatile (";Setting line to high");
				HIGH(DATA);

				// nop block 2
				// we'll wait only 2us to sync up with both conditions
				// at the bottom of the if statement
				asm volatile (
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
				);

			} else {
				asm volatile (";Bit is a 0");
				// 0 bit
				// remain low for 3us, then go high for 1us
				// nop block 3
				asm volatile (
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\n"
				);

				asm volatile (";Setting line to high");
				HIGH(DATA);

				// wait for 1us
				asm volatile (";end of conditional branch, need to wait 1us more before next bit");

			}
			// end of the if, the line is high and needs to remain
			// high for exactly 16 more cycles, regardless of the previous
			// branch path

			asm volatile (";finishing inner loop body");
			--bits;
			if (bits != 0) {
				// nop block 4
				// this block is why a for loop was impossible
				asm volatile (
					"nop\nnop\nnop\nnop\nnop\n"
					"nop\nnop\nnop\nnop\n"
				);
				// rotate bits
				asm volatile (";rotating out bits");
				*buffer <<= 1;

				goto inner_loop;
			} // fall out of inner loop
		}

		asm volatile (";continuing outer loop");
		// In this case: the inner loop exits and the outer loop iterates,
		// there are /exactly/ 16 cycles taken up by the necessary operations.
		// So no nops are needed here (that was lucky!)
		--length;
		if (length != 0) {
			++buffer;
			goto outer_loop;
		} // fall out of outer loop
	}

	// send a single stop (1) bit
	// nop block 5
	asm volatile ("nop\nnop\nnop\nnop\n");
	LOW(DATA);
	// wait 1 us, 16 cycles, then raise the line
	// 16-2=14
	// nop block 6
	asm volatile (
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\n"
	);
	INPUT(DATA);
}

/* Read the requested number of bits back from an N64 or GameCube controller: the line is held
 * low by the controller for a 0 bit and released for a 1 bit, with each bit separated by a
 * short pause.
 */
bool N64_get(uint8_t bitcount) {
	// Store each received bit separately so report fields can be decoded directly.
	asm volatile (";Starting to listen");
	uint8_t timeout;
	uint8_t *bitbin = rawData;

	// Again, using gotos here to make the assembly more predictable and
	// optimization easier (please don't kill me)
read_loop:
	timeout = 0x3f;
	// wait for line to go low
	while (READ(DATA)) {
		if (!--timeout) {
			SetNeutralRawData();
			return false;
		}
	}

	// wait approx 2us and poll the line
	asm volatile (
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\nnop\n"
		"nop\nnop\nnop\nnop\nnop\n"
	);

	*bitbin = READ(DATA);
	++bitbin;
	--bitcount;
	if (bitcount == 0) return true;

	// wait for line to go high again
	// it may already be high, so this should just drop through
	timeout = 0x3f;
	while (!READ(DATA)) {
		if (!--timeout) {
			SetNeutralRawData();
			return false;
		}
	}

	goto read_loop;

	return false;
}
