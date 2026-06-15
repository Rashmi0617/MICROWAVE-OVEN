/* 
 * File:   matrix_keypad.h
 */

#ifndef MATRIX_KEYPAD_H
#define	MATRIX_KEYPAD_H

#define MATRIX_KEYPAD_COLUMN_PORT_DDR           TRISB
#define MATRIX_KEYPAD_ROW_PORT_DDR              TRISD

#define ROW1                                    RD3
#define ROW2                                    RD2
#define ROW3                                    RD1
#define ROW4                                    RD0

#define COL1                                    RB0
#define COL2                                    RB1
#define COL3                                    RB2

#define HI                                      1
#define LOW                                     0

#define STATE                                   1
#define LEVEL                                   0

#define STATE_CHANGE                            1

#define MK_SW1                                  1
#define MK_SW2                                  2
#define MK_SW3                                  3
#define MK_SW4                                  4

#define ALL_RELEASED                            0xFF

unsigned char read_matrix_keypad(unsigned char mode);
void init_matrix_keypad(void);
unsigned char read_switches(unsigned char mode);

#endif	/* MATRIX_KEYPAD_H */

