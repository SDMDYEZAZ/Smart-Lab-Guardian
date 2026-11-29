/*********************************************************************/
/* File Name   : defines.h                                           */
/* Description : Bit manipulation macros for embedded systems        */
/* Controller  : LPC2129 / LPC2148                                   */
/*********************************************************************/
#ifndef DEFINES_H
#define DEFINES_H

/* Write an 8-bit value at STARTBIT without touching other bits */
#define WRITEBYTE(WORD, STARTBIT, BYTE) \
    ((WORD) = ((WORD) & ~(0xFFu << (STARTBIT))) | (((BYTE) & 0xFFu) << (STARTBIT)))

/* Write a 4-bit value at STARTBIT without touching other bits */
#define WRITENIBBLE(WORD, STARTBIT, NIBBLE) \
    ((WORD) = ((WORD) & ~(0xFu << (STARTBIT))) | (((NIBBLE) & 0xFu) << (STARTBIT)))

/* Read a 4-bit value starting at bit position NIBBLE */
#define READNIBBLE(WORD, NIBBLE) \
    (((WORD) >> (NIBBLE)) & 0xFu)

/* Read one bit */
#define READBIT(WORD, BIT) \
    (((WORD) >> (BIT)) & 1u)

/* Set one bit to 1 */
#define SETBIT(WORD, BIT) \
    ((WORD) |= (1u << (BIT)))

/* Clear one bit to 0 */
#define CLRBIT(WORD, BIT) \
    ((WORD) &= ~(1u << (BIT)))

#endif /* DEFINES_H */
