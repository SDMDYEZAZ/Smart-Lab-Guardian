/*************************************************************/ 
/* File Name   : output.c                                    */  
/* Description : here the definitions for the output devices */ 
/*               ==> led1 as the device 1                    */ 
/*               ==> led2 as the device 2                    */ 
/*               ==> buzzer as the alerting device           */ 
/* Controller  : LPC2148                                     */ 
/*************************************************************/ 
 
// Include LPC214x register definitions
#include <LPC214X.H>

// Include delay function declarations
#include "delay.h"

// Include LED and Buzzer pin definitions and function prototypes
#include "output.h"

// Initialize LED and Buzzer GPIO pins
void INIT_OUT(void)
{
    // Configure LED1, LED2 and Buzzer pins as output pins
    IODIR0 |= (1 << LED1_PIN) | (1 << LED2_PIN) | (1 << BUZZER_PIN);

    // Active-low LEDs: HIGH = OFF, so set the pins to start with LEDs OFF
    IOSET0 = (1 << LED1_PIN) | (1 << LED2_PIN);

    // Buzzer is active-high: LOW = OFF
    IOCLR0 = (1 << BUZZER_PIN);
}

// Turn ON LED1 (Device 1): active low
void LED1_ON(void)
{
    IOCLR0 = (1 << LED1_PIN);
}

// Turn OFF LED1 (Device 1)
void LED1_OFF(void)
{
    IOSET0 = (1 << LED1_PIN);
}

// Turn ON LED2 (Device 2): active low
void LED2_ON(void)
{
    IOCLR0 = (1 << LED2_PIN);
}

// Turn OFF LED2 (Device 2)
void LED2_OFF(void)
{
    IOSET0 = (1 << LED2_PIN);
}

// Turn ON the Buzzer (active high)
void BUZZER_ON(void)
{
    IOSET0 = (1 << BUZZER_PIN);
}

// Turn OFF the Buzzer
void BUZZER_OFF(void)
{
    IOCLR0 = (1 << BUZZER_PIN);
}

// Turn ON the buzzer for the specified time in milliseconds
void BEEP(u32 ms)
{
    BUZZER_ON();
    delay_ms(ms);
    BUZZER_OFF();
}
