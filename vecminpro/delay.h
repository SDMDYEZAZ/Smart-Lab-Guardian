/*********************************************************************/
/* File Name   : delay.h                                             */
/* Description : Function declarations of software delays            */
/* Controller  : LPC2129 / LPC2148 (assumes 60 MHz CCLK)             */
/*********************************************************************/

#ifndef DELAY_H
#define DELAY_H

#include "types.h"

/* Software delay in microseconds */
void delay_us(u32 dly_us);

/* Software delay in milliseconds */
void delay_ms(u32 dly_ms);

/* Software delay in seconds */
void delay_s(u32 dly_s);

#endif /* DELAY_H */
