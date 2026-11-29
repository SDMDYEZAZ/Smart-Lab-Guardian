/*************************************************************************/
/* File Name   : kpm.c                                                   */
/* Description : 4x4 matrix keypad: init, key scan and numeric input.    */
/* Controller  : LPC2148                                                 */
/* Pins        : rows P1.16-P1.19 (outputs), cols P1.20-P1.23 (inputs)   */
/*************************************************************************/

#include <LPC214X.H>
#include "kpm.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "defines.h"
#include "types.h"
#include "delay.h"

/*=================================================================*/
/* Key layout matching the schematic.                              */
/* '=' is used as ENTER and 'C' (ON/C key) as CLEAR in READ_NUM(). */ 
/*=================================================================*/

u8 KPMLUT[4][4] = { 
                  {'1','2','3','A'}, 
                  {'4','5','6','B'}, 
                  {'7','8','9','C'}, 
                  {'*','0','#','D'} 
                  };

/* Rows as outputs (driven LOW), columns as inputs */
void INIT_KPM(void)
{
        IODIR1 |=  (0xFu << ROW0);
        IODIR1 &= ~(0xFu << COL0);
        IOCLR1  =  (0xFu << ROW0);
}

/* Returns 0 if a key is pressed (any column LOW), 1 if none */
u8 COL_SCAN(void)
{
        return (READNIBBLE(IOPIN1, COL0) < 15) ? 0 : 1;
}

/*============================================================*/
/* Returns the row (0-3) of the pressed key, 4 if none found. */
/* Uses IOSET1/IOCLR1 so the LED and buzzer bits on port 1    */
/* are never rewritten.                                       */
/*============================================================*/

u8 ROW_CHECK(void)
{
        u8 r;
        for(r = 0; r < 4; r++)
        {
                IOSET1 = (0xFu << ROW0);         /* all rows HIGH */
                IOCLR1 = (1u << (ROW0 + r));     /* activate row r (LOW) */
                delay_us(10);                    /* let the lines settle */
                if(!COL_SCAN())
                {
                        break;
                }
        }
        return r;
}

/* Returns the column (0-3) of the pressed key, 4 if none found */
u8 COL_CHECK(void)
{
        u8 c;
        for(c = 0; c < 4; c++)
        {
                if(READBIT(IOPIN1, COL0 + c) == 0)
                {
                                 break;
                }
        }
        return c;
}

/* Waits for a key press and release, returns its ASCII value */
u8 KEY_SCAN(void)
{
        u8 r, c, keyv;

        while(1)
        {
                while(COL_SCAN());               /* wait for a press */
                delay_ms(20);                    /* debounce */

                r = ROW_CHECK();
                c = COL_CHECK();
                IOCLR1 = (0xFu << ROW0);         /* all rows LOW again */

                if(r < 4 && c < 4)               /* valid key found */
                {
                        keyv = KPMLUT[r][c];
                        break;
                }
        }

        while(COL_SCAN() == 0);              /* wait for release */
        delay_ms(20);                        /* debounce */
        return keyv;
}

/*================================================================*/
/* Reads a number (max 4 digits) typed on the keypad.             */
/* Digits are echoed on line 2.                                   */
/* 'C' clears the entry, any other key ('=' by default) ends it.  */
/*================================================================*/

u32 READ_NUM(void)
{
        u32 sum = 0;
        u8  cnt = 0;
        u8  keyv;

        CMD_LCD(GOTO_LINE2_POS0);
        while(1)
        {
                keyv = KEY_SCAN();

                if((keyv >= '0') && (keyv <= '9'))
                {
                        if(cnt < 4)
                        {
                                sum = (sum * 10) + (keyv - '0');
                                CHAR_LCD(keyv);          /* echo the digit */
                                cnt++;
                        }
                }
                else if(keyv == 'C')             /* clear the entry */
                {
                        sum = 0;
                        cnt = 0;
                        CMD_LCD(GOTO_LINE2_POS0);
                        STR_LCD("                ");
                        CMD_LCD(GOTO_LINE2_POS0);
                }
                else                             /* '=' or any other key: done */
                {
                        break;
                }
                                 }
        return sum;
}

/*========================================================================*/
/* Reads digits into *num; stops on a non-digit key (stored in *lastkey). */
/* Digits are echoed as '*' (used for the password).                      */
/*========================================================================*/

void READ_NUM2(u32 *num, u8 *lastkey)
{
        while(1)
        {
                *lastkey = KEY_SCAN();

                if((*lastkey >= '0') && (*lastkey <= '9'))
                {
                        *num = (*num * 10) + (*lastkey - '0');
                        CHAR_LCD('*');
                }
                else
                {
                        break;
                }
        }
}
