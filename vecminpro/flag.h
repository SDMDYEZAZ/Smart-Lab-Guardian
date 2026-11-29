/************************************************************/
/* File Name    : flag.h                                    */
/* Description  : Contains flag declarations and function   */
/*                prototypes for RTC and emergency control. */
/* Controller   : LPC2148                                   */
/************************************************************/

#ifndef FLAG_H
#define FLAG_H

#include "types.h"

/* External declarations of global status flags */
extern volatile u8 edit_flag;
extern volatile u8 emergency_flag;

/* Function prototypes */
void RTC_EDIT(void);
void EMERGENCY(void);

#endif

