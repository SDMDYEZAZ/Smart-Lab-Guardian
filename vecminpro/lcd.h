/*********************************************************************/
/* File Name   : lcd.h                                               */
/* Description : Prototypes for LCD initialization and display       */
/* Controller  : LPC2129 / LPC2148                                   */
/* Interface   : 8-bit LCD mode                                      */
/*********************************************************************/
#ifndef LCD_H
#define LCD_H

#include <LPC214X.H>
#include "types.h"
#include "defines.h"
#include "lcd_defines.h"
#include "delay.h"

/* Data and command transmission */
void WRITE_LCD(u32 dat);
void CMD_LCD(u8 cmd);
void CHAR_LCD(u8 asciival);

/* String and number display */
void STR_LCD(const s8 *s);
void U32_LCD(u32 n);
void S32_LCD(s32 n);
void F32_LCD(f32 F, u8 n);

/* Custom character generation */
void BUILD_CGRAM(const u8 *p, u8 bytes);

/* Initialization */
void INIT_LCD(void);

#endif /* LCD_H */
