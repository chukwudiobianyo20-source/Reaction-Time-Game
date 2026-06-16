/*
 * File:   Reaction Speed Test.
 * Author: Farouq Adio & Chukwudi Obianyo
 *
 * Created on 30 November 2023, 15:32
 * Use potentiometer to select amount of attempts.
 */

#pragma config FOSC = XT   // Oscillator Selection bits (XT oscillator)
#pragma config WDTE = OFF  // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF   // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF   // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF   // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF    // Flash Program Memory Code Protection bit (Code protection off)

#include <xc.h>
#include <stdio.h>    // Include Standard I/O header file
#include "ee302lcd.h" // Include LCD header file.
#include "I2C_EE302.h"

#ifndef _XTAL_FREQ
// Unless already defined assume 4MHz system frequency
// This definition is required to calibrate the delay functions, __delay_us() and __delay_ms()
#define _XTAL_FREQ 4000000
#endif

// Definitions____________________________________________________________
#define OPEN 1   // Define switch action "Open" as 1
#define CLOSED 0 // Define switch action "Closed" as 0
#define SW1 RB0  // Assign Label SW1 to PortB bit 0 (RB0)
#define SW2 RB1  // Assign Label SW2 to PortB bit 1 (RB1)
#define LEDg RC0 // Assign Label LEDg to PortC bit 0 (RC0)
#define LEDr RC1 // Assign Label LED2 to PortC bit 1 (RC1)
#define POT RA2  // Assign Label POT to PortA bit 2 (RA2)

// globals _______________________________________________________________
unsigned char gOutString[16];
unsigned int counter = 0;
unsigned char gArr[35] = {0};

// Prototypes_____________________________________________________________
void setup(void);                                                                     // Declare setup function.
void data2LCD(int x);                                                                 // Declare data to LCD function.
void lcdTitle(void);                                                                  // Declare title to LCD function.
void clear_outString(void);                                                           // Declare outString clear function.
void send_A(char *str);                                                               // Sends strings to putty.
void send_B(char array[], int length);                                                // Sends char arrays to putty.
void received(void);                                                                  // Receives inputs from putty.
void loop(void);                                                                      // Loops functions.
void startUp(void);                                                                   // Initialises gameplay.
int test(void);                                                                       // Gameplay function.
void restart(void);                                                                   // Restarts or ends game.
void writer(unsigned char address_hi, unsigned char address_lo, char *data);          // Writes memory to EEProm
unsigned char reader(unsigned char address_hi, unsigned char address_lo, int length); // Reads from EEProm

// Setup__________________________________________________________________
void setup(void)
{
    ADCON0 = 0b01000001;
    ADCON1 = 0b00000010;

    PORTA = 0x00;
    TRISA = 0b00010001;
    RCSTA = 0x90;
    TXSTA = 0x24;

    PORTB = 0b00000000;
    TRISB = 0b00000111;

    PORTC = 0x00;
    TRISC = 0xC0;

    PORTD = 0xFF;

    SPBRG = 0x19;
    OPTION_REG = 0b00000111;
    INTCON = 0xC0;
    T1CON = 0x01;
    TMR1IE = 0;
    TMR1IF = 0;
    GIE = 1;

    Lcd8_Init();
    lcdTitle();
    i2c_init();
}

void main(void)
{
    setup();
    writer(0x00, 0x00, "Welcome to the Reaction Speed test."); // Stores this message to EEProm.
    loop();
}

void data2LCD(int x)
{
    Lcd8_Clear();
    clear_outString();
    Lcd8_Write_String("    Results:    ");
    Lcd8_Set_Cursor(2, 1);               // Selects the second line of the LCD.
    clear_outString();                   // Empties the output string.
    sprintf(gOutString, "    %d ms", x); // Splits up the counter variable into the OutString array.
    Lcd8_Write_String(gOutString);       // Puts counter variable on the second line of the LCD using the OutString array.
    __delay_ms(3000);
}

void lcdTitle(void)
{
    Lcd8_Write_String("   Test  Your   ");
    Lcd8_Set_Cursor(2, 1); // Selects line 2 to be edited.
    Lcd8_Write_String("Reaction Speed ");
}

// Clears output string.
void clear_outString(void)
{
    int i;
    for (i = 0; i < 16; i++)
    {
        gOutString[i] = 0x00;
    }
}

void send_A(char *str)
{
    while (*str != '\0')
    {
        while (!TXIF)
            ;
        TXREG = *str;
        str++;
    }
}

void received(void)
{
    int check = 1;
    while (check == 1)
    {
        char input;
        if (RCIF == 1)
        {
            input = RCREG; // Takes input from putty.
            if (input == 'r' || input == 'R')
            {
                send_A("\n \n The test will begin soon. Get ready! \n");
                check = 0;
                __delay_ms(1000);
            }
            else
            {
                send_A("\n That was an invalid entry. \n");
                __delay_ms(1000);
            }
        }
    }
}

void __interrupt() isr(void)
{
    if (TMR1IF == 1)
    {
        TMR1IF = 0;
        TMR1 = 40535; // Pre-load Timer1
        counter = counter + 1;
    }
}

void loop(void)
{
    while (1)
    {
        startUp();
        int output = test();
        data2LCD(output);
        restart();
    }
}

void startUp(void)
{
    reader(0x00, 0x00, 35); // Reads welcome message from EEProm and sends it to putty.
    __delay_ms(1000);
    send_A("\nType 'r' when ready to start.\n"); // Asks for input
    LEDg = 0;
    LEDr = 1;
    received(); // Receives input from putty.
}

int test(void)
{
    __delay_ms(2000);
    int tout = 0;
    Lcd8_Clear();
    Lcd8_Write_String("  GO! GO! GO!  ");
    while (1)
    {
        LEDg = 1; // Turns on green LED
        LEDr = 0; // Turns off red LED
        while (LEDg == 1)
        {
            TMR1IE = 1; // Turns on the timer interrupt.
            while (SW1 != CLOSED)
                ; // Waits for SW1 to be pressed
            Lcd8_Clear();
            Lcd8_Write_String("      Done      ");
            Lcd8_Set_Cursor(2, 1);
            Lcd8_Write_String("Look at Putty. ");
            LEDg = 0;              // Turns off green LED
            LEDr = 1;              // Turns on red LED
            tout = (counter * 25); // Calculates time in ms.
            send_A("Good Job!\n");
            send_A("You can see your time soon on the LCD. :) \n");
            __delay_ms(3000);
        }
        counter = 0;
        TMR1IE = 0;
        break;
    }
    return tout;
}

void restart(void)
{
    send_A("Turn the potentiometer to the right and press switch 2 to restart or turn it left to end game. \n");
    unsigned int check = 1;
    while (check == 1)
    {
        unsigned int adcval;
        __delay_us(30);
        GO_nDONE = 1; // Start ADC conversion
        // Wait for conversion to finish
        while (GO_nDONE)
            ;
        adcval = ADRESH; // Return 10-bit ADC result
        // Depending on the orientation of the potentiometer, it either restarts the game or ends it.
        if (SW2 == CLOSED)
        {
            if (adcval < 0x6e)
            {
                send_A("Thanks for playing!\n");
            }
            if (adcval > 0x6e)
            {
                check = 0;
                send_A("Restarting...\n");
            }
        }
    }
}

unsigned char reader(unsigned char address_hi, unsigned char address_lo, int length)
{
    i2c_start();           // Send Start Condition
    i2c_write(0xa0);       // Write Control Byte (A2,A1,A0 all low, R/W = 0)
    i2c_write(address_hi); // Write high byte of address
    i2c_write(address_lo); // Write low byte of address
    i2c_repStart();        // Send reStart Condition
    i2c_write(0xa1);       // Write Control Byte (A2,A1,A0 all low, R/W = 1)
    for (int j = 0; j < length - 1; j++)
    {
        gArr[j] = i2c_read(1);
    }
    i2c_read(0);
    i2c_stop();       // Send Stop condition
    send_B(gArr, 35); // Sends the string in this address to putty.
}

void send_B(char array[], int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        while (!TXIF)
            ; // set when transmit register (TXREG) is empty
        TXREG = array[i];
    }
}

void writer(unsigned char address_hi, unsigned char address_lo, char *data)
{
    i2c_start();           // Send Start Condition
    i2c_write(0xa0);       // Write Control Byte (A2,A1,A0 all low, R/W = 0)
    i2c_write(address_hi); // Write high byte of address
    i2c_write(address_lo); // Write low byte of address
    while (*data != '\0')
    {
        i2c_write(*data);
        *data++;
    }
    i2c_stop();    // Send Stop condition
    __delay_ms(5); // 5ms delay for write to propagate
}
