/*********************************************************************/
/* File Name   : rtc_defines.h                                       */
/* Description : Clock configuration and RTC control bit definitions */
/* Controller  : LPC2129 / LPC2148                                   */
/*********************************************************************/
#ifndef RTC_DEFINES_H
#define RTC_DEFINES_H

/*==================================================================*/
/* Oscillator and processor clock.                                  */
/* 12 MHz crystal x 5 (PLL) = 60 MHz CCLK (the LPC2148 maximum).    */
/* If your board uses a 15 MHz crystal, change FOSC to 15000000 AND */
/* set PLL M=4 instead (15 x 4 = 60 MHz), otherwise CCLK is wrong.  */
/*==================================================================*/

#define FOSC 12000000
#define CCLK (FOSC * 5)
#define PCLK (CCLK / 4)

/* Prescaler values (used only for the LPC2129 path in rtc.c) */
#define PREINT_VAL   ((int)((PCLK / 32768) - 1))
#define PREFRAC_VAL  (PCLK - ((PREINT_VAL + 1) * 32768))

/* RTC CCR bit definitions */
#define RTC_ENABLE  (1 << 0)
#define RTC_RESET   (1 << 1)
#define RTC_CLKSRC  (1 << 4)   /* 1 = external 32.768 kHz crystal */

#endif /* RTC_DEFINES_H */
