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
    #define SNES_SELECT_BTN	2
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
    #define N64_Z_BTN	    2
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
    #define GC_L_BTN	    9
    #define GC_R_BTN	   	10
    #define GC_Z_BTN	   	11
    #define GC_D_UP         12
    #define GC_D_DOWN		13
    #define GC_D_RIGHT		14
    #define GC_D_LEFT		15

	typedef struct {
        uint16_t Buttons;
        int8_t X;
		int8_t Y;
        uint8_t AL;
        int8_t CX;
		int8_t CY;
		uint8_t AR;
	} USB_JoystickReport_Data_t;

	extern uint8_t dataSize;
	extern uint8_t rawData[80];

	/* Function Prototypes: */
	void SetupHardware(void);
	void HID_Task(void);

	void EVENT_USB_Device_Connect(void);
	void EVENT_USB_Device_Disconnect(void);
	void EVENT_USB_Device_ConfigurationChanged(void);
	void EVENT_USB_Device_ControlRequest(void);

	bool GetNextReport(USB_JoystickReport_Data_t* const ReportData);

	void Controller_Init(void);
	uint64_t Controller_Status(void);
	void N64_send(uint8_t *buffer, uint8_t length);
	bool N64_get(uint8_t bitcount);
#endif
