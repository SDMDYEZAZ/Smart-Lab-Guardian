/************************************************************/
/* File Name    : ir.h                                      */
/* Description  : Contains IR module function declarations. */
/* Controller   : LPC2148                                   */
/************************************************************/

#ifndef IR_H
#define IR_H

#include "types.h"

/* Function prototypes for IR receiver operations */
void INIT_IR(void);
u32  IR_READ(u32 *addr, u32 *cmd, u32 *tog);
void IR_WAIT_IDLE(void);

#endif
