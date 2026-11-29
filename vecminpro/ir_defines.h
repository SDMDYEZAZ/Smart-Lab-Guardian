/**********************************************************/
/* File Name    : ir_defines.h                            */
/* Description  : Contains IR receiver pin and RC5 timing */
/*                definitions.                            */
/* Controller   : LPC2148                                 */
/**********************************************************/

#ifndef IR_DEFINES_H
#define IR_DEFINES_H

#define IR_PIN_NO   20  /* port 0.20 as input */
#define IR_PIN      ((IO0PIN >> IR_PIN_NO) & 1)

#define RC5_T       1778      /* Full bit duration (us) */
#define RC5_H       889       /* Half bit duration (us) */
#define RC5_Q       444       /* Quarter bit duration (us) */
#define STEP_US     20        /* IR signal polling interval (us) */


/* Remote button 1: toggle Device 1 (LED1) ON */
#define CMD_DEV1_ON         1 
 
/* Remote button 2: toggle Device 1 (LED1) OFF */ 
#define CMD_DEV1_OFF        2

/* Remote button 3: toggle Device 2 (LED2) ON */
#define CMD_DEV2_ON         3 
 
/* Remote button 4: toggle Device 2 (LED2) OFF */ 
#define CMD_DEV2_OFF        4 

/* Remote button 5: switch all devices ON */
#define CMD_ALL_ON          5 

/* Remote button 6: switch all devices OFF and log out */
#define CMD_ALL_OFF         6 

#endif
