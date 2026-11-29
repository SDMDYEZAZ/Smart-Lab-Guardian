/*********************************************************************/
/* File Name   : smart_lab_guardian.c                                */
/* Description : SmartLab Guardian main: only calls lab functions    */
/* Controller  : LPC2148                                             */
/*********************************************************************/

#include "types.h"
#include "flag.h"
#include "lab.h"
#include "kpm.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "ir_defines.h"
#include "ir.h"


int main()
{
        LAB_INIT();     //Initializations lcd,ir,ext_int,kpm,rtc,output.
                 
        while(1)
        { 
        if(emergency_flag)  
        { 
					LAB_EMERGENCY();  //turn off the 2 leds and give alert with buzzer 
          continue;
        } 
        if(edit_flag) 
        { 
					u32 choice;
          CMD_LCD(CLEAR_LCD);
          CMD_LCD(GOTO_LINE1_POS0);
          STR_LCD("|1.RTC|  |2.LAB|");

          choice = READ_NUM();   //reads the number from keypad 

          switch(choice)
          {
						case 1:
							LAB_RTC_EDIT();
              break;
            case 2:
							LAB_TIME_EDIT();
              break;
            default:
							CMD_LCD(CLEAR_LCD);
              STR_LCD("INVALID CHOICE");
              delay_s(1);         
              delay_ms(200);
              EXTINT = (1 << 0);       //firing the interrupt
              edit_flag = 0;           //making the flag zero
              break;
					}
          CMD_LCD(CLEAR_LCD);   //clears the lcd
          continue;
				} 
 
        if(!LAB_IN_HOURS()) 
        { 
         LAB_CLOSED();         // During lab closed all devices turn off 
                 continue; 
        } 
        else if(!LAB_IS_AUTH())    //password 
        { 
                LAB_SHOW_CLOCK(); 
        if(COL_SCAN() != 0) 
            LAB_LOGIN();    //verification of the user 
                continue; 
            } 
        else 
        {
        if(IR_PIN == 0)  
                LAB_IR_CONTROL();    //remote control 
        }
                LAB_SHOW_CLOCK(); //Displaying the clock continuosly 
		}
}
