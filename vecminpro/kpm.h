/*********************************************************************/
/* File Name   : kpm.h                                               */
/* Description : Prototypes for 4x4 matrix keypad                    */
/* Controller  : LPC2129 / LPC2148                                   */
/*********************************************************************/
#ifndef KPM_H
#define KPM_H

#include "types.h"

/* Configure row pins as outputs and drive them LOW */
void INIT_KPM(void);

/* Returns 0 if a key is pressed (any column LOW), 1 if none */
u8   COL_SCAN(void);

/* Returns the row index (0-3) of the pressed key; 4 if none found */
u8   ROW_CHECK(void);

/* Returns the column index (0-3) of the pressed key; 4 if none found */
u8   COL_CHECK(void);

/* Waits for a key press and release, returns its ASCII value */
u8   KEY_SCAN(void);

/* Reads digits until a non-digit key, returns the number */
u32  READ_NUM(void);

/* Reads digits into *num until a non-digit key; last key in *lastkey */
void READ_NUM2(u32 *num, u8 *lastkey);

#endif /* KPM_H */
