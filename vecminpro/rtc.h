/*********************************************************************/
/* File Name   : rtc.h                                               */
/* Description : Prototypes for RTC init, set/get and LCD display    */
/* Controller  : LPC2129 / LPC2148                                   */
/*********************************************************************/
#ifndef RTC_H
#define RTC_H

#include "types.h"

void INIT_RTC(void);

/* Set */
void RTC_SET_TIME(u32 hour, u32 min, u32 sec);
void RTC_SET_DATE(u32 day, u32 month, u32 year);
void RTC_SET_DAY(u32 dow);

/* Get */
void RTC_GET_TIME(u32 *hour, u32 *min, u32 *sec);
void RTC_GET_DATE(u32 *day, u32 *month, u32 *year);
void RTC_GET_DAY(u32 *dow);

/* LCD display (time on line 1, date on line 2) */
void RTC_DISPLAY_TIME(u32 hour, u32 min, u32 sec);
void RTC_DISPLAY_DATE(u32 day, u32 month, u32 year);

#endif /* RTC_H */

