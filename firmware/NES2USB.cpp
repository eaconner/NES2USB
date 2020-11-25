#include "NES2USB.h"

int main(void) {
	SetupHardware();

	GlobalInterruptEnable();

	for (;;) {
		HID_Task();
		USB_USBTask();
	}
}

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

void EVENT_USB_Device_ConfigurationChanged(void) {
	bool ConfigSuccess = true;

	/* Setup HID Report Endpoint */
	ConfigSuccess &= Endpoint_ConfigureEndpoint(NES2USB_EPADDR, EP_TYPE_INTERRUPT, NES2USB_EPSIZE, 1);
}

void EVENT_USB_Device_ControlRequest(void) {
	/* Handle HID Class specific requests */
	switch (USB_ControlRequest.bRequest) {
		case HID_REQ_GetReport:
			if (USB_ControlRequest.bmRequestType == (REQDIR_DEVICETOHOST | REQTYPE_CLASS | REQREC_INTERFACE)) {
				USB_JoystickReport_Data_t JoystickReportData;

				/* Create the next HID report to send to the host */
				GetNextReport(&JoystickReportData);

				Endpoint_ClearSETUP();

				/* Write the report data to the control endpoint */
				Endpoint_Write_Control_Stream_LE(&JoystickReportData, sizeof(JoystickReportData));
				Endpoint_ClearOUT();
			}

			break;
	}
}

bool GetNextReport(USB_JoystickReport_Data_t* const ReportData) {
	uint64_t Prev_Status = 0;
    uint64_t Status = Controller_Status();
	bool InputChanged = false;

	/* Clear the report contents */
	memset(ReportData, 0, sizeof(USB_JoystickReport_Data_t));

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

        int8_t tempX = 0;
        int8_t tempY = 0;

        for (int i = 0; i < 8; i++) {
			tempX |= rawData[16+i] ? (0x80 >> i) : 0;
			tempY |= rawData[24+i] ? (0x80 >> i) : 0;
        }

        ReportData->X = tempX;
        ReportData->Y = tempY;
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

        int8_t tempX = 0;
        int8_t tempY = 0;
        int8_t tempCX = 0;
        int8_t tempCY = 0;

        for (int i = 0; i < 8; i++) {
            tempX |= rawData[16+i] ? (0x80 >> i) : 0;
            tempY |= rawData[24+i] ? (0x80 >> i) : 0;
            tempCX |= rawData[32+i] ? (0x80 >> i) : 0;
            tempCY |= rawData[40+i] ? (0x80 >> i) : 0;
            ReportData->AL |= rawData[48+i] ? (0x80 >> i) : 0;
            ReportData->AR |= rawData[56+i] ? (0x80 >> i) : 0;
        }

        ReportData->X = tempX - 0x80;
        ReportData->Y = tempY - 0x80;
        ReportData->CX = tempCX - 0x80;
        ReportData->CY = tempCY - 0x80;
    }

	/* Check if the new report is different to the previous report */
	InputChanged = (uint64_t)(Prev_Status ^ Status);

	/* Save the current joystick status for later comparison */
	Prev_Status = Status;

	/* Return whether the new report is different to the previous report or not */
	return InputChanged;
}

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

void Controller_Init(void) {
	HIGH(JMP1);
	INPUT(JMP1);

	HIGH(JMP2);
	INPUT(JMP2);

	LOW(DATA);
	INPUT(DATA);

	LOW(CLOCK);
	OUTPUT(CLOCK);

	LOW(LATCH);
	OUTPUT(LATCH);

	uint8_t jumpers = (READ(JMP2) << 1) + READ(JMP1);

	switch (jumpers) {
		case 3:  // NES
			dataSize = 8;
			thisController = NES;
			break;
		case 2:  // SNES
			dataSize = 16;
			thisController = SNES;
			break;
		case 1: // N64
			dataSize = 32;
			thisController = N64;
			break;
		case 0:  // GC
			dataSize = 64;
			thisController = GC;
            cli();  // Disable interrupts

            /* Get ID */
            uint8_t gcCMD1[] = {0x00};
            N64_send(gcCMD1, 1);

            /* Get Origins */
            uint8_t gcCMD2[] = {0x41, 0x00, 0x00};
            N64_send(gcCMD2, 3);

            /* Calibrate */
            uint8_t gcCMD3[] = {0x42, 0x00, 0x00};
            N64_send(gcCMD3, 3);
			sei();  // Enable interrupts
			break;
	}
}

uint64_t Controller_Status(void) {
	uint64_t value = 0;
	uint8_t n64CMD[] = {0x01};
    uint8_t gcCMD[] = {0x40, 0x03, 0x02};

	switch (thisController) {
		case NES:
		case SNES:
			HIGH(LATCH);
			asm volatile ("nop\nnop\nnop\nnop\nnop\n");
			LOW(LATCH);
			asm volatile ("nop\nnop\nnop\nnop\nnop\n");

			for (int i = 0; i < dataSize; i++) {
				value |= READ(DATA) << i;
				HIGH(CLOCK);
				asm volatile ("nop\nnop\nnop\nnop\nnop\n");
				LOW(CLOCK);
				asm volatile ("nop\nnop\nnop\nnop\nnop\n");
			}
			break;
		case N64:
			cli();  // Disable interrupts
			N64_send(n64CMD, 1);
			N64_get(32);
			sei();  // Enable interrupts
			break;
		case GC:
			cli();  // Disable interrupts
            N64_send(gcCMD, 3);
			N64_get(64);
			sei();  // Enable interrupts
            break;
	}

	return value;
}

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

void N64_get(uint8_t bitcount) {
	// listen for the expected 8 bytes of data back from the controller and
	// blast it out to the rawData array, one bit per byte for extra speed.
	// Afterwards, call translate_raw_data() to interpret the raw data and pack
	// it into the N64_status struct.
	asm volatile (";Starting to listen");
	uint8_t timeout;
	uint8_t *bitbin = rawData;

	// Again, using gotos here to make the assembly more predictable and
	// optimization easier (please don't kill me)
read_loop:
	timeout = 0x3f;
	// wait for line to go low
	while (READ(DATA)) {
		if (!--timeout) return;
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
	if (bitcount == 0) return;

	// wait for line to go high again
	// it may already be high, so this should just drop through
	timeout = 0x3f;
	while (!READ(DATA)) {
		if (!--timeout) return;
	}

	goto read_loop;
}
