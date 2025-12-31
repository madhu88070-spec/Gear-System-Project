/*
 * File:   GEAR_SYSTEM_PROJECT.c
 * Author: Lenovo
 *
 * Created on 29 December, 2025, 3:21 PM
 */
// PIC16F887 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
void transmit(char data)
{
    TXREG=data;
    while(TXIF==0);
    TXIF=0;
}
void main(void)
{
    PORTA=PORTC=ANSEL=ANSELH=0X00;
    TRISC=0X00;
    TRISA=0X3F;
    RCSTA=0X90;
    SPBRG=25;
    TXSTA=0X26;
    while(1)
    {
        
        if(RA0==1)
        {
            transmit('A');
            while(RA0==1);
            transmit('N');
        }
        if(RA1==1)
        {
            transmit('B');
            while(RA1==1);
            transmit('N');
        }
        if(RA2==1)
        {
            transmit('C');
            while(RA2==1);
            transmit('N');
        }
        if(RA3==1)
        {
            transmit('D');
            while(RA3==1);
            transmit('N');
        }
        if(RA4==1)
        {
            transmit('E');
            while(RA4==1);
            transmit('N');
        }
        if(RA5==1)
        {
            transmit('F');
            while(RA5==1);
            transmit('N');
        }
    }
    return;
}
