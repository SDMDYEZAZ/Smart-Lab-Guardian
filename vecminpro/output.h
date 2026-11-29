/*********************************************************************/
/* File Name   : output.h                                            */
/* Description : LED (Device 1, Device 2) and buzzer control         */
/* Controller  : LPC2148                                             */
/*********************************************************************/ 

#ifndef OUTPUT_H
#define OUTPUT_H 

/*======================================*/
/* Hardware connections (all on PORT0): */
/*   LED1   (Device 1) -> P0.21         */
/*   LED2   (Device 2) -> P0.30         */
/*   BUZZER (Alert)    -> P0.23         */ 
/*======================================*/ 

#define LED1_PIN     21
#define LED2_PIN     30
#define BUZZER_PIN   23

void INIT_OUT(void);          /* configure pins as outputs, all OFF */
void LED1_ON(void);
void LED1_OFF(void);
void LED2_ON(void);
void LED2_OFF(void);
void BUZZER_ON(void);
void BUZZER_OFF(void);
void BEEP(unsigned int ms);   /* buzzer ON for ms milliseconds */

#endif /* OUTPUT_H */


