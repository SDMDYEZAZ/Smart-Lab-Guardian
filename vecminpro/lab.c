/*************************************************************************************************/
/* File Name   : lab.c                                                                           */
/* Description : SmartLab Guardian lab module: emergency, RTC edit, operating hours/days, login, */
/*               IR control and clock display                                                    */
/* Controller  : LPC2148                                                                         */
/*************************************************************************************************/

#include <LPC214X.H>
#include "types.h"
#include "delay.h"
#include "defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "ext_int.h"
#include "ext_int_defines.h"
#include "rtc.h"
#include "rtc_defines.h"
#include "ir.h"
#include "ir_defines.h"
#include "flag.h"
#include "output.h"
#include "pwd.h"
#include "pwd_defines.h"
#include "lab_defines.h"
#include "lab.h"

/* convert hour/min/sec to seconds since midnight */
#define HMS_TO_SEC(h,m,s)   ((u32)(h) * 3600UL + (u32)(m) * 60UL + (u32)(s))

static u8  last_closed = 9;       /* last open/closed state drawn */

/* editable opening/closing time, stored as seconds since midnight */
static u32 open_secs  = HMS_TO_SEC(LAB_OPEN_HOUR,  0, 0);
static u32 close_secs = HMS_TO_SEC(LAB_CLOSE_HOUR, 0, 0);

/* open days mask: bit0=Sun, bit1=Mon ... bit6=Sat ; 1 = lab open that day */
static u8  open_days = 0x7F;      /* default: open all 7 days (0x7E = Mon-Sat) */

/* ---------------- module state (private to this file) ------------- */
static u8  dev1 = 0;              /* Device 1 (LED1) state */
static u8  dev2 = 0;              /* Device 2 (LED2) state */
static u8  authenticated = 0;     /* 1 = user logged in */
static u32 last_tog = 2;          /* last RC5 toggle bit, 2 = none yet */
static u32 last_sec = 99;
static u8  last_d1 = 9, last_d2 = 9;
static u8  was_open = 2;          /* last open state seen: 2 = unknown, forces a sync */

/* ---------------- private helpers -------------------------------- */
/* Switch both devices OFF and clear their state */
static void DEVICES_OFF(void)
{
        dev1 = 0;
        dev2 = 0;
        LED1_OFF();
        LED2_OFF();
}

/* day of week from date: 0=Sun ... 6=Sat (does not use the RTC DOW register) */
static u8 DAY_OF_WEEK(u32 d, u32 m, u32 y)
{
        static const u8 t[12] = {0,3,2,5,0,3,5,1,4,6,2,4};
        if(m < 3) y--;
        return (u8)((y + y/4 - y/100 + y/400 + t[m-1] + d) % 7);
}

/* 1 = open right now (correct day AND inside the time window) */
static u8 IS_OPEN_NOW(void)
{
        u32 hour, min, sec, day, month, year, now;

        RTC_GET_TIME(&hour, &min, &sec);
        RTC_GET_DATE(&day, &month, &year);
        now = HMS_TO_SEC(hour, min, sec);

        if(!(open_days & (1 << DAY_OF_WEEK(day, month, year))))
                return 0;
        return (now >= open_secs && now < close_secs) ? 1 : 0;
}

static u8 VALID_DATE(u32 d, u32 m, u32 y)
{
        static const u8 dim[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
        u32 max;

        if(y < 2000 || y > 2099 || m < 1 || m > 12) return 0;
        max = dim[m-1];
        if(m == 2 && (y % 4 == 0)) max = 29;
        return (d >= 1 && d <= max);
}

/* ---------------- initialization ---------------------------------- */
void LAB_INIT(void)
{
        INIT_LCD();
        INIT_KPM();
        INIT_RTC();
        INIT_OUT();
        INIT_IR();

        DEVICES_OFF();             /* schedule decides ON/OFF on first clock refresh */
        was_open = 2;

        emergency_flag = 0;
        edit_flag = 0;

        EINT0_FUN = RTC_EDIT;      /* EINT0: RTC edit request */
        EINT1_FUN = EMERGENCY;     /* EINT1: emergency request */

        EINT0_INIT();
        EINT1_INIT();
}

/* ---------------- emergency --------------------------------------- */
void LAB_EMERGENCY(void)
{
        DEVICES_OFF();
        BUZZER_ON();

        CMD_LCD(CLEAR_LCD); STR_LCD("EMERGENCY!");
        CMD_LCD(GOTO_LINE2_POS0); STR_LCD("ALL DEVICES OFF");
        delay_s(2);

        while(PWD_AUTH() == 0);    /* stay latched until the password is entered */

        delay_ms(200);
        EXTINT = (1 << 1);
        emergency_flag = 0;
        BUZZER_OFF();
        authenticated = 0;
        was_open = 2;              /* re-sync: devices ON if lab open, OFF if closed */
        CMD_LCD(CLEAR_LCD);
        last_sec = 99;
} 

/*====================================================================*/
/* Function Name : LAB_RTC_EDIT                                       */
/* Editable: HOUR, MIN, SEC, DAY, MONTH, YEAR                         */
/* After each value:                                                  */
/*   1 = edit more, 2 = save and return to clock, 3 = cancel          */
/* Only the fields you edited are changed; everything else is taken   */
/* from the live RTC at the moment you press SAVE.                    */ 
/*====================================================================*/ 

void LAB_RTC_EDIT(void)
{
        u32 hour = 0, min = 0, sec = 0, day = 0, month = 0, year = 0;
        u32 group, choice, val, next;
        u8  e_time = 0;            /* bit0=hour, bit1=min, bit2=sec    edited */
        u8  e_date = 0;            /* bit0=day, bit1=month, bit2=year  edited */
        u8  done = 0;

        edit_flag = 0;

        if(PWD_AUTH())
        {
                CMD_LCD(CLEAR_LCD); STR_LCD("ACCESS GRANTED");
                delay_s(1);

                while(!done && !emergency_flag)
                {
                        CMD_LCD(CLEAR_LCD);
                        STR_LCD("1.TIME 2.DATE");
                        //CMD_LCD(GOTO_LINE2_POS0);
                        //STR_LCD("3.EXIT");

                        group = READ_NUM();

                        if(group == 3)
                        {
                                done = 1;                       /* exit, nothing changed */
                        }
                        else if(group == 1 || group == 2)
                        {
                                CMD_LCD(CLEAR_LCD);
                                if(group == 1) STR_LCD("1.HR 2.MIN 3.SEC");
                                else           STR_LCD("1.DAY 2.MTH 3.YR");

                                choice = READ_NUM();

                                if(choice >= 1 && choice <= 3)
                                {
                                        CMD_LCD(CLEAR_LCD);
                                        STR_LCD("ENTER VALUE:");
                                        val = READ_NUM();

                                        if(group == 1)
                                        {
                                                if(choice == 1)      hour = val;
                                                else if(choice == 2) min  = val;
                                                else                 sec  = val;
                                                e_time |= (u8)(1 << (choice - 1));
                                        }
                                        else
                                        {
                                                if(choice == 1)      day   = val;
                                                else if(choice == 2) month = val;
                                                else                 year  = val;
                                                e_date |= (u8)(1 << (choice - 1));
                                        }

                                        /* what next? */
                                        CMD_LCD(CLEAR_LCD);
                                        STR_LCD("1.EDIT 2.SAVE");
                                        //CMD_LCD(GOTO_LINE2_POS0);
                                        //STR_LCD("2.SAVE 3.CANCEL");
                                        next = READ_NUM();

                                        if(next == 2)
                                        {
                                                u32 h, m, s, d, mo, y;

                                                /* start from the live RTC, overwrite only edited fields */
                                                RTC_GET_TIME(&h, &m, &s);
                                                RTC_GET_DATE(&d, &mo, &y);

                                                if(e_time & 1) h  = hour;
                                                if(e_time & 2) m  = min;
                                                if(e_time & 4) s  = sec;
                                                if(e_date & 1) d  = day;
                                                if(e_date & 2) mo = month;
                                                if(e_date & 4) y  = year;

                                                CMD_LCD(CLEAR_LCD);
                                                if(h < 24 && m < 60 && s < 60 &&
                                                   VALID_DATE(d, mo, y))
                                                {
                                                        RTC_SET_TIME(h, m, s);
                                                        RTC_SET_DATE(d, mo, y);
                                                        STR_LCD("RTC UPDATED");
                                                        done = 1;       /* back to clock screen */
                                                }
                                                else
                                                {
                                                        STR_LCD("INVALID INPUT");
                                                        e_time = 0;     /* drop bad values, start again */
                                                        e_date = 0;
                                                }
                                                delay_s(1);
                                        }
                                        else if(next == 3)
                                        {
                                                done = 1;               /* discard, back to clock */
                                        }
                                        /* next == 1: loop and edit another field */
                                }
                        }
                }
        }
        CMD_LCD(CLEAR_LCD);
        last_sec = 99;
        last_closed = 9;

        delay_ms(200);
        EXTINT = (1 << 0);
        edit_flag = 0;
}

/* ---------------- operating hours --------------------------------- */
u8 LAB_IN_HOURS(void)
{
        return IS_OPEN_NOW();
}

void LAB_CLOSED(void)
{
        DEVICES_OFF();
        authenticated = 0;
        last_tog = 2;
        LAB_SHOW_CLOCK();          /* draws CLOSED; redraws only on change */
}

void LAB_LOGIN(void)
{
        u32 i;

        while(COL_SCAN() == 0);
        delay_ms(20);

        if(PWD_AUTH())
        {
                authenticated = 1;
                last_tog = 2;
                BEEP(100);
        }
        else
        {
                CMD_LCD(CLEAR_LCD); STR_LCD("LOCKED 10s");
                BEEP(1000);
                for(i = 0; i < 100 && !emergency_flag; i++)
                        delay_ms(100);
        }
        CMD_LCD(CLEAR_LCD);
        last_sec = 99;
}

/* ---------------- IR remote control ------------------------------- */
void LAB_IR_CONTROL(void)
{
        u32 addr, cmd, tog;
        static const char hex[] = "0123456789ABCDEF";

        if(emergency_flag)
        {
                return;
        }

        if(!IS_OPEN_NOW())
        {
                return;                        /* no IR control while lab is closed */
        }

        if(IR_PIN != 0)
        {
                return;
        }

        if(!IR_READ(&addr, &cmd, &tog))
        {
                IR_WAIT_IDLE();
                return;
        }

        IR_WAIT_IDLE();

        if(tog == last_tog)
                return;                        /* same key still held down */
        last_tog = tog;

        /* ----- show receiver screen ----- */
        CMD_LCD(CLEAR_LCD);
        CMD_LCD(GOTO_LINE1_POS0);
        STR_LCD("RC5 RECEIVER");
        CMD_LCD(GOTO_LINE2_POS0);
        STR_LCD("KEY:");
        CHAR_LCD(hex[(cmd >> 4) & 0xF]);
        CHAR_LCD(hex[cmd & 0xF]);
        CHAR_LCD(' ');

        if(cmd == CMD_DEV1_ON)
        {
                dev1 = 1;
                LED1_ON();
                STR_LCD("DEV1 ON");
        }
        else if(cmd == CMD_DEV1_OFF)
        {
                dev1 = 0;
                LED1_OFF();
                STR_LCD("DEV1 OFF");
        }
        else if(cmd == CMD_DEV2_ON)
        {
                dev2 = 1;
                LED2_ON();
                STR_LCD("DEVICE 2 ON");
        }
        else if(cmd == CMD_DEV2_OFF)
        {
                dev2 = 0;
                LED2_OFF();
                STR_LCD("DEVICE 2 OFF");
        }
        else if(cmd == CMD_ALL_ON)
        {
                dev1 = 1;
                dev2 = 1;
                LED1_ON();
                LED2_ON();
                STR_LCD("ALL ON");
        }
        else if(cmd == CMD_ALL_OFF)
        {
                DEVICES_OFF();
                authenticated = 0;             /* all-off also logs out */
                STR_LCD("ALL OFF");
        }
        else
        {
                STR_LCD("UNKNOWN");
        }

        /* keep the message visible for about 1 s, but stop if emergency is pressed */
        {
                u32 i;
                for(i = 0; i < 10 && !emergency_flag; i++)
                        delay_ms(100);
        }

        CMD_LCD(CLEAR_LCD);
        last_sec = 99;                     /* force clock redraw */
        last_closed = 9;
        IR_WAIT_IDLE();
}

/* ---------------- clock display ----------------------------------- */
void LAB_SHOW_CLOCK(void) 
{ 
        u32 hour, min, sec, day, month, year, now; 
        u8 closed; 
 
        RTC_GET_TIME(&hour, &min, &sec); 
        now = HMS_TO_SEC(hour, min, sec); 
        closed = (now >= open_secs && now < close_secs) ? 0 : 1; 
 
        if(sec == last_sec && dev1 == last_d1 && dev2 == last_d2 && 
           closed == last_closed) 
                return; 
 
        last_sec = sec; last_d1 = dev1; last_d2 = dev2; last_closed = closed; 
         
        RTC_DISPLAY_TIME(hour, min, sec); 
        RTC_GET_DATE(&day, &month, &year); 
 
 
        CMD_LCD(GOTO_LINE1_POS0+11); 
        if(closed) 
        { 
                STR_LCD("CLOSED"); 
        } 
        else 
        { 
                STR_LCD("OPEN"); 
        } 
        RTC_DISPLAY_DATE(day, month, year); 
}

/*====================================================================*/
/* Function Name : LAB_TIME_EDIT                                      */
/* Description : lab opening/closing time edit                        */
/* Menu: 1.OPEN time  2.CLOSE time  3.EXIT                            */
/* After each edit: 1 = edit more, 2 = save, 3 = cancel               */
/*====================================================================*/

void LAB_TIME_EDIT(void)
{
        u32 oh, om, os, ch, cm, cs;
        u32 which, field, val, next;
        u8  edited;
        u8  done = 0;

        edit_flag = 0;

        if(PWD_AUTH())
        {
                CMD_LCD(CLEAR_LCD); STR_LCD("ACCESS GRANTED");
                delay_s(1);

                /* working copy of current settings */
                oh = open_secs / 3600UL;  om = (open_secs % 3600UL) / 60UL;  os = open_secs % 60UL;
                ch = close_secs / 3600UL; cm = (close_secs % 3600UL) / 60UL; cs = close_secs % 60UL;

                while(!done && !emergency_flag)
                {
                        edited = 0;

                        CMD_LCD(CLEAR_LCD);
                        STR_LCD("1.OPEN 2.CLOSE");
                        //CMD_LCD(GOTO_LINE2_POS0);
                        //STR_LCD("3.EXIT");
                        which = READ_NUM();

                        if(which == 3)
                        {
                                done = 1;                       /* exit, nothing changed */
                        }
                        else if(which == 1 || which == 2)
                        {
                                CMD_LCD(CLEAR_LCD);
                                STR_LCD("1.HR 2.MIN 3.SEC"); 

                                field = READ_NUM();

                                if(field >= 1 && field <= 3)
                                {
                                        CMD_LCD(CLEAR_LCD);
                                        STR_LCD((const s8 *)(which == 1 ? "OPEN VALUE:" : "CLOSE VALUE:"));
                                        val = READ_NUM();

                                        if(which == 1)
                                        {
                                           
                                                if(field == 1) oh = val;
                                                else if(field == 2) om = val;
                                                else os = val;
                                        }
                                        else
                                        {
                                                if(field == 1) ch = val;
                                                else if(field == 2) cm = val;
                                                else cs = val;
                                        }
                                        edited = 1;
                                }
                        }

                        if(edited)
                        {
                                CMD_LCD(CLEAR_LCD);
                                STR_LCD("1.EDIT 2.SAVE");
                                //CMD_LCD(GOTO_LINE2_POS0);
                                //STR_LCD("2.SAVE 3.CANCEL");
                                next = READ_NUM();

                                if(next == 2)
                                {
                                        CMD_LCD(CLEAR_LCD);
                                        if(oh < 24 && om < 60 && os < 60 &&
                                           ch <= 24 && cm < 60 && cs < 60 &&
                                           HMS_TO_SEC(oh, om, os) < HMS_TO_SEC(ch, cm, cs) &&
                                           HMS_TO_SEC(ch, cm, cs) <= 86400UL)
                                        {
                                                open_secs  = HMS_TO_SEC(oh, om, os);
                                                close_secs = HMS_TO_SEC(ch, cm, cs);

                                                /* make devices follow the new schedule immediately */
                                                if(IS_OPEN_NOW())
                                                {
                                                        dev1 = 1; dev2 = 1;
                                                        LED1_ON(); LED2_ON();
                                                        was_open = 1;
                                                }
																								else
                                                {
                                                        DEVICES_OFF();
                                                        authenticated = 0;
                                                        last_tog = 2;
                                                        was_open = 0;
                                                }

                                                STR_LCD("LAB TIME UPDATED");
                                                CMD_LCD(GOTO_LINE2_POS0);
                                                STR_LCD((const s8 *)(dev1 ? "DEVICES ON" : "DEVICES OFF"));
                                                done = 1;       /* back to RTC main page */
                                        }
                                        else
                                        {
                                                STR_LCD("INVALID INPUT"); /* stay and fix it */
                                        }
                                        delay_s(1);
                                }
                                else if(next == 3)
                                {
                                        done = 1;               /* discard, back to RTC main page */
                                }
                                /* next == 1: loop and edit more */
                        }
                }
        }
        CMD_LCD(CLEAR_LCD);
        last_sec = 99;             /* force clock redraw */
        last_closed = 9;           /* force OPEN/CLOSED redraw */

        delay_ms(200);
        EXTINT = (1 << 0);         /* clear EINT0 pending bit */
        edit_flag = 0;
}


/* ---------------- login ------------------------------------------- */
u8 LAB_IS_AUTH(void)
{
        return authenticated;
}

