#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include "i2c.h"
#include "i2c_LCD.h"

#define _XTAL_FREQ 4000000UL

#pragma config FOSC = INTOSC
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config CPD = OFF
#pragma config BOREN = OFF
#pragma config CLKOUTEN = OFF
#pragma config IESO = OFF
#pragma config FCMEN = OFF
#pragma config WRT = OFF
#pragma config PLLEN = OFF
#pragma config STVREN = ON
#pragma config BORV = LO
#pragma config LVP = ON

#define SPBRG_VALUE 25   // 9600 baud at 4 MHz with BRGH = 1
#define I2C_SLAVE 0x27


//Prototypes
void I2C_LCD_Command(unsigned char,unsigned char);
void I2C_LCD_SWrite(unsigned char,unsigned char *, char);
void I2C_LCD_Init(unsigned char);
void I2C_LCD_Pos(unsigned char,unsigned char);
unsigned char I2C_LCD_Busy(unsigned char);


//Variables
int gameStatus = 0;
int HEIGHT = 32;
int curLevel = 1;
//unsigned char Sout[16];
//unsigned char * Sptr; //We also created a pointer
//Sptr = Sout; //and set it equal to the Array start address

void UART_Init(void)
{
    OSCCON = 0x6A;   // 4 MHz internal oscillator

    ANSELA = 0x00;
    ANSELB = 0x00;
    ANSELC = 0x00;

    TRISCbits.TRISC4 = 1;   // RX input
    TRISCbits.TRISC5 = 0;   // TX output

    APFCON0bits.RXDTSEL = 1;
    APFCON0bits.TXCKSEL = 1;

    SPBRG = SPBRG_VALUE;

    TXSTAbits.SYNC = 0;   // async mode
    TXSTAbits.BRGH = 1;   // high speed
    RCSTAbits.SPEN = 1;   // serial port enable
    TXSTAbits.TXEN = 1;   // enable transmitter
    RCSTAbits.CREN = 1;   // enable receiver
   
}

void LCD_Init(void) {
    
    i2c_Init(); // Start I2C as Master 100KH
    I2C_LCD_Init(I2C_SLAVE); //pass I2C_SLAVE to the init function to create an instance
}

void UART_Write(char data)
{
    while (!PIR1bits.TXIF) {
        ;
    }
    TXREG = data;
}

char UART_Data_Ready(void)
{
    return PIR1bits.RCIF;
}

char UART_Read(void)
{
    if (RCSTAbits.OERR) {
        RCSTAbits.CREN = 0;
        RCSTAbits.CREN = 1;
    }

    while (!PIR1bits.RCIF) {
        ;
    }

    return RCREG;
}





//LCD functions
void preGame(char * Sout) {
    
    I2C_LCD_Command(I2C_SLAVE, 0x01);
    I2C_LCD_Pos(I2C_SLAVE, 0x44);
    
    sprintf(Sout, "Press Button");
    I2C_LCD_SWrite(I2C_SLAVE, Sout, 12);
    
    I2C_LCD_Pos(I2C_SLAVE, 0x1A);
    
    sprintf(Sout, "To Begin");
    I2C_LCD_SWrite(I2C_SLAVE, Sout, 8);
    
    gameStatus = 0;     //initialized to 0, gameStatus for preGame
}

void gameStart(char * Sout, int curLevel) {
  
    I2C_LCD_Command(I2C_SLAVE, 0x01);
    I2C_LCD_Pos(I2C_SLAVE, 0x44);
    
    sprintf(Sout, "Game Start");
    I2C_LCD_SWrite(I2C_SLAVE, Sout, 10);
    
    I2C_LCD_Pos(I2C_SLAVE, 0x17);
    sprintf(Sout, "Level: %d/%d", curLevel, HEIGHT);
    
    if (curLevel <= 9) {
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 11);
    }
    else {
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 12);
    }
    
    gameStatus = 1;     //changed to 1, this is now the gameStatus for gameProgress
}

void gameProgress(char * Sout, int curLevel){
    
    I2C_LCD_Command(I2C_SLAVE, 0x01);
    I2C_LCD_Pos(I2C_SLAVE, 0x44);
    
    sprintf(Sout, "Level: %d/%d", curLevel, HEIGHT);
    
    if (curLevel <= 9) {
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 11);
    }
    else {
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 12);
    }
}


void gameEnd(char * Sout, int level, int status) {
    
    I2C_LCD_Command(I2C_SLAVE, 0x01);
    I2C_LCD_Pos(I2C_SLAVE, 0x45);
    
    if (!status) {
        I2C_LCD_Pos(I2C_SLAVE, 0x46);
        sprintf(Sout, "Game End");
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 8);
    
        I2C_LCD_Pos(I2C_SLAVE, 0x19);
        sprintf(Sout, "Level: %d", level);
        
        if (level <= 9) {
            I2C_LCD_SWrite(I2C_SLAVE, Sout, 8);
        }
        else {
            I2C_LCD_SWrite(I2C_SLAVE, Sout, 9);
        }
        
    }
    else if (status) {
     
        I2C_LCD_Pos(I2C_SLAVE, 0x46);   // Line 1, column 6
        sprintf(Sout, "Game End");
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 8);

        I2C_LCD_Pos(I2C_SLAVE, 0x19);   // Line 2, column 5
        sprintf(Sout, "Completed!");
        I2C_LCD_SWrite(I2C_SLAVE, Sout, 10);
    }
    
    __delay_ms(4500);
    
    preGame(Sout);
}

void main(void)
{
    char receivedChar = 0;
    
    unsigned char Sout[16];
    unsigned char * Sptr; //We also created a pointer
    Sptr = Sout; //and set it equal to the Array start address

    UART_Init();
    LCD_Init();
    
    preGame(Sout);
    
    TRISAbits.TRISA4 = 1;     // RA4 set as input pin (button)
    ANSELAbits.ANSA4 = 0;      // RA4 set as digital 
    OPTION_REGbits.nWPUEN = 0; //globally allows for pin weak pull ups to be used
    WPUAbits.WPUA4 = 1;       //pull-up enabled for RA4

            
    TRISCbits.TRISC6 = 0;   // Red LED output
    LATCbits.LATC6 = 1;
    

    while (1)
    {
        if (PORTAbits.RA4 == 0)
        {
            __delay_ms(20);

            if (PORTAbits.RA4 == 0)
            {
                if(receivedChar != 'L' && receivedChar != 'W') {
                    
                    if (gameStatus == 0){   //gameStatus for gameStart
                        gameStart(Sout, curLevel);      //first time press
                    } else {            //gameStatus updates at gameStart to 1, will not be called anymore
                        gameProgress(Sout, curLevel);   //continuing game after that
                    }
                    
                    UART_Write('S'); 
                    
                    __delay_ms(50);
                    
                    if(UART_Data_Ready()){    
                    
                    receivedChar = UART_Read();
                    
                    }
                    
                    if(receivedChar == 'P'){
                        curLevel +=1;
                    }
                }
               
              
                //UART_Write('S');   // send to Arduino
                //receivedChar = UART_Read();   // wait for Arduino reply

                // Example: do something with returned char
                if (receivedChar == 'L') //If game lost
                {
                    // put your PIC action here later
                    // example: Reading the UART from arduino chip to PIC
                    gameEnd(Sout, curLevel - 1 , 0);
                    __delay_ms(2000);
                    UART_Write('R'); // for sending reset comand
                    curLevel = 1;
                    receivedChar = 0; 
                    
                    while(PORTAbits.RA4 == 0)
                    {
                        ;
                    }
                    
                    __delay_ms(200);
                    continue;
                        

                }
                else if (receivedChar == 'W') { //If Game won
                    gameEnd(Sout, curLevel - 1, 1);
                    __delay_ms(2000);
                    UART_Write('R'); // for sendign the reset command
                    curLevel = 1;
                    receivedChar = 0; 
                    
                    while(PORTAbits.RA4 == 0)
                    {
                        ;
                    }
                    __delay_ms(200);
                    continue;
                }

                while (PORTAbits.RA4 == 0)
                {
                    ;
                }

                __delay_ms(20);
            }
        }
    }
}
