/* Interface for the multi-protocol controller adapter firmware: it polls an NES, SNES, N64 or
 * GameCube controller over the AVR's I/O lines and presents its state to the host as a generic
 * USB joystick (HID game pad) on the LUFA virtual serial/joystick endpoint.
 */
#ifndef _NES2USB_H_
#define _NES2USB_H_

	/* Includes: */
	#include "LUFA/Drivers/USB/USB.h"
	#include <avr/wdt.h>
	#include <avr/power.h>
	#include <avr/interrupt.h>
	#include <string.h>
	#include "Descriptors.h"
	#include "PinMacros.h"

	/* Raw bit indices, per controller protocol, of each input within the bit stream the
	 * controller shifts out on its data line.
	 */

	/* NES */
	#define NES_A_BTN		0
	#define NES_B_BTN		1
	#define NES_SELECT_BTN	2
	#define NES_START_BTN	3
	#define NES_UP			4
	#define NES_DOWN		5
	#define NES_LEFT		6
	#define NES_RIGHT		7

	/* SNES */
	#define SNES_B_BTN		0
	#define SNES_Y_BTN		1
	#define SNES_SELECT_BTN 2
	#define SNES_START_BTN	3
	#define SNES_UP			4
	#define SNES_DOWN		5
	#define SNES_LEFT		6
	#define SNES_RIGHT		7
	#define SNES_A_BTN		8
	#define SNES_X_BTN		9
	#define SNES_L_BTN		10
	#define SNES_R_BTN		11

	/* N64 */
	#define N64_A_BTN		0
	#define N64_B_BTN		1
	#define N64_Z_BTN		2
	#define N64_START_BTN	3
	#define N64_D_UP		4
	#define N64_D_DOWN		5
	#define N64_D_LEFT		6
	#define N64_D_RIGHT		7
	#define N64_L_BTN		10
	#define N64_R_BTN		11
	#define N64_C_UP		12
	#define N64_C_DOWN		13
	#define N64_C_LEFT		14
	#define N64_C_RIGHT		15

	/* GC */
	#define GC_START_BTN	3
	#define GC_Y_BTN		4
	#define GC_X_BTN		5
	#define GC_B_BTN		6
	#define GC_A_BTN		7
	#define GC_L_BTN		9
	#define GC_R_BTN		10
	#define GC_Z_BTN		11
	#define GC_D_UP			12
	#define GC_D_DOWN		13
	#define GC_D_RIGHT		14
	#define GC_D_LEFT		15

	/* Layout of a single HID report sent to the host: a bitfield of the pressed buttons, the
	 * two main stick axes, the two analog triggers, and the two C-stick axes used by the
	 * GameCube controller.
	 */
	typedef struct {
		uint16_t Buttons;	/* Bitfield of the pressed buttons (see the defines above) */
		int8_t X;		/* Main stick X axis, -128..127 (0 = centre) */
		int8_t Y;		/* Main stick Y axis, -128..127 (0 = centre) */
		uint8_t AL;		/* Left analog trigger, 0..255 */
		int8_t CX;		/* C-stick X axis (GameCube only), -128..127 */
		int8_t CY;		/* C-stick Y axis (GameCube only), -128..127 */
		uint8_t AR;		/* Right analog trigger, 0..255 */
	} USB_JoystickReport_Data_t;

	/* Number of bits read from the attached controller (8, 16, 32 or 64 depending on the
	 * protocol selected by the jumpers), and the raw per-bit samples captured on the data line.
	 */
	extern uint8_t dataSize;
	extern uint8_t rawData[80];

	/* Function Prototypes: */
	/* Configure the clock, the watchdog and the controller/USB hardware for operation. */
	void SetupHardware(void);
	/* Poll the controller and send an updated joystick report to the host, if it is ready. */
	void HID_Task(void);

	/* LUFA USB event callbacks, invoked by the library during bus and control transfers. */
	void EVENT_USB_Device_Connect(void);
	void EVENT_USB_Device_Disconnect(void);
	void EVENT_USB_Device_ConfigurationChanged(void);
	void EVENT_USB_Device_ControlRequest(void);

	/* Translate the current raw controller state into the next HID report to be sent. */
	void GetNextReport(USB_JoystickReport_Data_t* const ReportData);

	/* Controller communication layer: identify the attached controller, read its state, and
	 * exchange raw bit streams with N64/GC controllers over their serial-like protocol.
	 */
	void Controller_Init(void);
	uint64_t Controller_Status(void);
	void N64_send(uint8_t *buffer, uint8_t length);
	bool N64_get(uint8_t bitcount);
#endif
