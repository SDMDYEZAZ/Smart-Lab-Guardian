/*********************************************************************/
/* File Name   : ext_int_defines.h                                   */
/* Description : PINSEL masks and VIC channel numbers for EINT0-3    */
/* Controller  : LPC2148                                             */
/*********************************************************************/

#ifndef EXT_INT_DEFINES_H
#define EXT_INT_DEFINES_H

#include <LPC214X.H>

/* EINT0 : P0.1, PINSEL0 bits 3:2 = 11 */
#define EINT0_PIN_FUNC    0x0000000C
#define EINT0_VIC_CHNO    14
#define EINT0_STATUS_LED  16

/* EINT1 : P0.3, PINSEL0 bits 7:6 = 11 */
#define EINT1_PIN_FUNC    0x000000C0
#define EINT1_VIC_CHNO    15
#define EINT1_STATUS_LED  17

/* EINT2 : P0.7, PINSEL0 bits 15:14 = 11 */
#define EINT2_PIN_FUNC    0x0000C000
#define EINT2_VIC_CHNO    16
#define EINT2_STATUS_LED  18

/* EINT3 : P0.9, PINSEL0 bits 19:18 = 11 */
#define EINT3_PIN_FUNC    0x000C0000
#define EINT3_VIC_CHNO    17
#define EINT3_STATUS_LED  19

#endif /* EXT_INT_DEFINES_H */
