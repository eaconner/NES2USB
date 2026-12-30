/* Pin definitions and low-level access macros for the AVR ports wired to the controller
 * connector. A "pin" is passed around this firmware as a pair of tokens (port letter, bit number)
 * -- e.g. DATA is B,5 -- which the macros below paste together into the corresponding AVR I/O
 * register name and bit.
 */
#ifndef _PINMACROS_H_
#define _PINMACROS_H_

	/* Includes */
    	#include <avr/io.h>

    /* Defines */
    /* Bit-twiddling macros: the first two arguments are concatenated to form an AVR I/O register
     * name (e.g. DDR + D -> DDRD), and the third selects the bit within it.
     */
    	#define _SET(type,name,bit)			type ## name  |= _BV(bit)
    	#define _CLEAR(type,name,bit)		type ## name  &= ~ _BV(bit)
    	#define _TOGGLE(type,name,bit)		type ## name  ^= _BV(bit)
    	#define _GET(type,name,bit)			((type ## name >> bit) &  1)
    	#define _PUT(type,name,bit,value)	type ## name = ( type ## name & ( ~ _BV(bit)) ) | ( ( 1 & (unsigned char)value ) << bit )

    /* Convenience wrappers over the macros above so that the code can speak in terms of pins
     * and lines rather than raw registers and bits.
     */
    	#define OUTPUT(pin)	_SET(DDR,pin)	/* Configure the pin as an output (drives the line) */
    	#define INPUT(pin)	_CLEAR(DDR,pin)	/* Configure the pin as an input (releases the line) */
    	#define HIGH(pin)	_SET(PORT,pin)	/* Drive the pin high (or enable its pull-up as an input) */
    	#define LOW(pin)	_CLEAR(PORT,pin)	/* Drive the pin low */
    	#define TOGGLE(pin)	_TOGGLE(PORT,pin)	/* Invert the current output level of the pin */
    	#define READ(pin)	_GET(PIN,pin)	/* Read the current logic level present on the pin */

	/* ATMega8u2 */
    /* Pins on the ATMega8u2 wired to the controller connector. The two jumper pins are read as
     * a two-bit value in Controller_Init(), so both low selects GC, only JMP1 high selects N64,
     * only JMP2 high selects SNES, and both high selects NES.
     */
    	#define JMP1	D,6  /* Controller select jumper 1, also used as the SNES sense line */
    	#define JMP2	D,4  /* Controller select jumper 2, also used as the N64 sense line */
    	#define DATA	B,5  /* Bidirectional data line shared by all supported controllers */
    	#define CLOCK	D,1  /* Clock line driven by the AVR for NES, SNES and GC polling */
    	#define LATCH	D,0  /* Latch line: starts/ends an NES or SNES read cycle */

    /* Supported controller protocols. The enum value also selects the matching set of USB
     * descriptors reported to the host (see Descriptors.c).
     */
    	typedef enum {
    		NES,
    		SNES,
    		N64,
    		GC
    	} controllerType;

/* Declared here so that both the C descriptor table and the C++ firmware can share it; the
 * extern "C" wrapper keeps the linkage identical in both languages.
 */
#ifdef __cplusplus
extern "C" {
#endif
extern controllerType thisController;
#ifdef __cplusplus
}
#endif
#endif
