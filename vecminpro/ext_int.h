/*********************************************************************/
/* File Name   : ext_int.h                                           */
/* Description : Prototypes and callback pointer declarations for    */
/*               external interrupt operations                       */
/* Controller  : LPC2129 / LPC2148                                   */
/*********************************************************************/
#ifndef EXT_INT_H
#define EXT_INT_H

#include "types.h"

/* Initialization functions */
void EINT0_INIT(void);
void EINT1_INIT(void);
void EINT2_INIT(void);
void EINT3_INIT(void);

/* Interrupt service routines */
void EINT0_ISR(void) __irq;
void EINT1_ISR(void) __irq;
void EINT2_ISR(void) __irq;
void EINT3_ISR(void) __irq;

/* User callback pointers (defined in ext_int.c) */
extern void (*EINT0_FUN)(void);
extern void (*EINT1_FUN)(void);
extern void (*EINT2_FUN)(void);
extern void (*EINT3_FUN)(void);

#endif /* EXT_INT_H */
