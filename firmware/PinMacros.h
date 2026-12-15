#ifndef _PINMACROS_H_
#define _PINMACROS_H_

	/* Includes */
    	#include <avr/io.h>

    /* Defines */
    	#define _SET(type,name,bit)			type ## name  |= _BV(bit)
    	#define _CLEAR(type,name,bit)		type ## name  &= ~ _BV(bit)
    	#define _TOGGLE(type,name,bit)		type ## name  ^= _BV(bit)
    	#define _GET(type,name,bit)			((type ## name >> bit) &  1)
    	#define _PUT(type,name,bit,value)	type ## name = ( type ## name & ( ~ _BV(bit)) ) | ( ( 1 & (unsigned char)value ) << bit )

    	#define OUTPUT(pin)	_SET(DDR,pin)
    	#define INPUT(pin)	_CLEAR(DDR,pin)
    	#define HIGH(pin)	_SET(PORT,pin)
    	#define LOW(pin)	_CLEAR(PORT,pin)
    	#define TOGGLE(pin)	_TOGGLE(PORT,pin)
    	#define READ(pin)	_GET(PIN,pin)

	/* ATMega8u2 */
    	#define JMP1	D,6  // N64; If JMP1 & JMP2 then use GC settings
        #define JMP2	D,4  // SNES; If no jumpers then use NES settings
    	#define DATA	B,5  // Data
    	#define CLOCK	D,1  // Clock
    	#define LATCH	D,0  // Latch

    	typedef enum {
    		NES,
    		SNES,
    		N64,
    		GC
    	} controllerType;

#ifdef __cplusplus
extern "C" {
#endif
extern controllerType thisController;
#ifdef __cplusplus
}
#endif
#endif
