/********************************************************/
/* File Name    : flag.c                                */
/* Description  : Handles RTC edit and emergency flags. */
/* Controller   : LPC2148                               */
/********************************************************/

#include "types.h"
#include <LPC214X.H>
#include "output.h"
#include "flag.h"

/* Global flag to indicate RTC configuration mode */
volatile u8 edit_flag = 0;

/* Global flag to indicate emergency activation */
volatile u8 emergency_flag = 0;

/* Enables RTC editing mode */
void RTC_EDIT(void)
{
    edit_flag = 1;
}

/* Activates emergency response */
void EMERGENCY(void)
{
    LED1_OFF();          /* Turns OFF LED1 */
    LED2_OFF();          /* Turns OFF LED2 */
    BUZZER_ON();         /* Activates the buzzer */

    emergency_flag = 1;  /* Sets emergency status flag */
}
