#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"
#include <stdio.h>

#pragma config WDTE = OFF

unsigned char menu_pos = 1;
extern unsigned int current_temp;

/* Function Prototype */
void operation_menu(char time[]);
void convection_start(unsigned char target_temp);
void micro_mode(void);
void grill_mode(void);

/* Menu Display Function */
void display_menu(unsigned char menu_pos)
{
    clcd_print(" 1.Micro      ", LINE1(0));
    clcd_print(" 2.Grill      ", LINE2(0));
    clcd_print(" 3.Convection ", LINE3(0));
    clcd_print(" 4.Start      ", LINE4(0));

    switch(menu_pos)
    {
        case 1:
            clcd_putch('>', LINE1(0));
            break;

        case 2:
            clcd_putch('>', LINE2(0));
            break;

        case 3:
            clcd_putch('>', LINE3(0));
            break;

        case 4:
            clcd_putch('>', LINE4(0));
            break;
    }
}

void display_micro_screen(void)
{
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("                ", LINE4(0));

    clcd_print("SET TIME<MM:SS>", LINE1(0));
    clcd_print("TIME:00:00", LINE2(0));
    clcd_print("                ", LINE3(0));
    clcd_print("*:CLEAR #:ENTER ", LINE4(0));
}

/* Microwave Mode */
void micro_mode(void)
{
    unsigned char key;
    char time[4] = {'0','0','0','0'};

   display_micro_screen();
   
   while (1)
    {
        key = read_matrix_keypad(STATE);

        if (key != ALL_RELEASED)
        {
            if (key <= 9)
            {
                time[0] = time[1];
                time[1] = time[2];
                time[2] = time[3];
                time[3] = key + '0';

                clcd_putch(time[0], LINE2(5));
                clcd_putch(time[1], LINE2(6));
                clcd_putch(':', LINE2(7));
                clcd_putch(time[2], LINE2(8));
                clcd_putch(time[3], LINE2(9));
            }

            if (key == '*')
            {
                time[0] = time[1] = time[2] = time[3] = '0';
                clcd_print("TIME:00:00", LINE2(0));
            }

            if (key == '#')
            {
                operation_menu(time);
                return;
            }
        }
    }
}
void grill_mode(void)
{
    unsigned char key;
    char time[4] = {'0','0','0','0'};

    clcd_print("SET TIME<MM:SS>", LINE1(0));
    clcd_print("TIME:00:00", LINE2(0));
    clcd_print("*CLR #ENTER", LINE4(0));

    while (1)
    {
        key = read_matrix_keypad(STATE);

        if (key != ALL_RELEASED)
        {
            if (key <= 9)
            {
                time[0] = time[1];
                time[1] = time[2];
                time[2] = time[3];
                time[3] = key + '0';

                clcd_putch(time[0], LINE2(5));
                clcd_putch(time[1], LINE2(6));
                clcd_putch(':', LINE2(7));
                clcd_putch(time[2], LINE2(8));
                clcd_putch(time[3], LINE2(9));
            }

            if (key == '*')
            {
                time[0] = time[1] = time[2] = time[3] = '0';
                clcd_print("TIME:00:00", LINE2(0));
            }

            if (key == '#')
            {
                operation_menu(time);
                return;
            }
        }
    }
}
void operation_menu(char time[])
{
    unsigned char key;

    clcd_print("TIME = ", LINE1(0));
    clcd_putch(time[0], LINE1(7));
    clcd_putch(time[1], LINE1(8));
    clcd_putch(':', LINE1(9));
    clcd_putch(time[2], LINE1(10));
    clcd_putch(time[3], LINE1(11));

    clcd_print("4.START", LINE2(0));
    clcd_print("5.PAUSE", LINE3(0));
    clcd_print("6.STOP", LINE4(0));

    while (1)
    {
        key = read_matrix_keypad(STATE);

        if (key == 4)
        {
            
            clcd_print("RUNNING", LINE1(0));
        }
        else if (key == 5)
        {
           
            clcd_print("PAUSED ", LINE1(0));
        }
        else if (key == 6)
        {
           
            return;   // return safely to mode
        }
    }
}
