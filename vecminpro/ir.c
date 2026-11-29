/*********************************************************/
/* File Name    : ir.c                                   */
/* Description  : Handles IR receiver initialization and */
/*                RC5 protocol data reception.           */
/* Controller   : LPC2148                                */
/*********************************************************/

#include <LPC214X.H>
#include "types.h"
#include "delay.h"
#include "ir.h"
#include "ir_defines.h"

/* Waits for the IR signal to change its logic level */
static u32 WAIT_EDGE(u32 level, u32 max_us)
{
    u32 t = 0;

    while(t < max_us)
    {
        if(IR_PIN != level)
            return 1;

        delay_us(STEP_US);
        t += STEP_US;
    }
    return 0;
}

/* Configures the IR receiver pin as GPIO input */
void INIT_IR(void)
{
    PINSEL1 &= ~(3u << ((IR_PIN_NO - 16) * 2));
    IODIR0  &= ~(1u << IR_PIN_NO);
}

/* Receives and decodes 13-bit RC5 protocol data */
u32 IR_READ(u32 *addr, u32 *cmd, u32 *tog)
{
    u32 data = 1;
    u32 i, level;

    if(IR_PIN == 1)
        return 0;

    delay_us(RC5_T - RC5_Q);

    /* Reads the 13-bit RC5 data frame */
    for(i = 0; i < 13; i++)
    {
        level = IR_PIN;

        if(!WAIT_EDGE(level, RC5_T))
            return 0;

        delay_us(RC5_Q);

        data = (data << 1) | ((IR_PIN == 0) ? 1 : 0);

        delay_us(RC5_H);
    }

    /* Validates the RC5 start bit */
    if(((data >> 12) & 1) == 0)
        return 0;

    /* Extracts toggle, address and command fields */
    *tog  = (data >> 11) & 1;
    *addr = (data >> 6) & 0x1F;
    *cmd  = data & 0x3F;

    return 1;
}

/* Waits until the IR receiver returns to idle state */
void IR_WAIT_IDLE(void)
{
    u32 quiet = 0, total = 0;

    while(quiet < 4000 && total < 30000)
    {
        if(IR_PIN == 0)
            quiet = 0;
        else
            quiet += STEP_US;

        delay_us(STEP_US);
        total += STEP_US;
    }
}
