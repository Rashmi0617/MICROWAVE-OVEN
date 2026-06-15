#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"
#include "microwave_def.h"

#pragma config WDTE = OFF

unsigned char menu_pos = 1;

void micro_mode(void);
void grill_mode(void);
void convection_mode(void);

void init_config(void)
{
    ADCON1 = 0x06;

    init_clcd();
    init_matrix_keypad();
    
     

    TRISC2 = 0;
    RC2 = 0;
}

void main(void)
{
    unsigned char key;

    init_config();

    /* Power ON Screen */
    clcd_print("----------------", LINE1(0));
    clcd_print(" POWERING ON ", LINE2(1));
    clcd_print("MICROWAVE OVEN", LINE3(1));
    clcd_print("----------------", LINE4(0));

    __delay_ms(2000);

    /* Power Screen */
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));
    clcd_print("  POWER = 900W  ", LINE3(0));
    clcd_print("                ", LINE4(0));

    __delay_ms(2000);

    display_menu(menu_pos);

    while (1)
    {
        key = read_matrix_keypad(LEVEL);

        if (key == 2)
        {
            if (menu_pos > 1)
                menu_pos--;

            display_menu(menu_pos);
        }
        else if (key == 8)
        {
            if (menu_pos < 4)
                menu_pos++;

            display_menu(menu_pos);
        }
        else if (key == 5)
        {
            switch (menu_pos)
            {
                case 1:
                    micro_mode();
                    break;

                case 2:
                    grill_mode();
                    break;

                case 3:
                    convection_mode();
                    break;

                case 4:
                    clcd_print("START COOKING", LINE2(1));
                    __delay_ms(1500);
                    break;
            }

            display_menu(menu_pos); // return to menu safely
        }
    }
}