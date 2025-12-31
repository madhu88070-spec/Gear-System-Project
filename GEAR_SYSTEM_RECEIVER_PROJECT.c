/*
 * File:   GEAR_SYSTEM_RECEIVER_PROJECT.c
 * Author: Lenovo
 *
 * Created on 29 December, 2025, 3:33 PM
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
void delay(unsigned int t)
{
    while(t--);
}
void enable()
{
    RE1=1;
    delay(10);
    RE1=0;
    delay(10);
}
void lcd(char rs ,char data)
{
    RE0=rs;
    PORTD=data;
    enable();
}
void string(char *ptr)
{
    while(*ptr)
    {
        lcd(1,*ptr++);
    }
}
void pwm(int i)
{
    CCPR1L=i>>2;
    CCP1CON|=(i&0X30)<<4;
}
void receiver()
{
    while(RCIF==0);
    char val=RCREG;
    if(val=='A')
    {
        //RC0=1;
        lcd(0,0x80);
        string("First Gear"); 
        pwm(10);
    }
    if(val=='B')
    {
       // RC0=1;
        lcd(0,0x80);
        string("Second Gear"); 
        pwm(20);
    }
    if(val=='C')
    {
       // RC0=1;
        lcd(0,0x80);
        string("Third Gear"); 
        pwm(40);
    }
    if(val=='D')
    {
       //RC0=1;
        lcd(0,0x80);
        string("Fourth Gear"); 
        pwm(50);
    }
    if(val=='E')
    {
     
        lcd(0,0x80);
        string("Fifth Gear"); 
        pwm(60);
    }
    if(val=='F')
    {
        
        lcd(0,0x80); 
        CCPR1=0X00;
        string("Reverse Gear"); 
        
    }
    if(val=='N')
    {
        lcd(0,0x80);
        lcd(0,0x01);
        //lcd(0,0xc0);
        CCPR1=0X00;
        string(" Neutral"); 
        
    }
    RCIF=0;
    
}
void main(void)
{
    PORTC=PORTD=PORTE=ANSEL=ANSELH=0X00;
    TRISD=TRISE=0X00;
    TRISC=0X80;
    TXSTA=0X26;
    RCSTA=0X90;
    SPBRG=25;  
    PR2=124;
      RC2=0;
    CCPR1=0X00;
    CCP1CON=0X0C;
    T2CON=0X05;
    lcd(0,0x38);
    lcd(0,0x0E);
    while(1)
    {
       receiver(); 
    }
    return;
}
