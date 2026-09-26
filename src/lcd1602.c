#include <8051.h>
#include "delay.h"
#include "lcd1602.h"

/* PuZhong A2 8-bit parallel LCD1602 pin map. */
__sbit __at (0xA6) LCD_RS; /* P2.6 */
__sbit __at (0xA5) LCD_RW; /* P2.5 */
__sbit __at (0xA7) LCD_E;  /* P2.7 */

static void LCD1602_Delay50us(void)
{
    /* About 46 Timer0 counts at 11.0592MHz in classic 12T mode. */
    TR0 = 0;
    TMOD = (TMOD & 0xF0) | 0x01;
    TH0 = 0xFF;
    TL0 = 0xD2;
    TF0 = 0;
    TR0 = 1;
    while (!TF0) { ; }
    TR0 = 0;
    TF0 = 0;
}

static void LCD1602_WriteCommand(unsigned char command)
{
    LCD_E = 0;
    LCD_RS = 0;
    LCD_RW = 0;
    P0 = command;
    LCD1602_Delay50us(); /* settle command bus */

    LCD_E = 1;
    LCD1602_Delay50us();
    LCD_E = 0;
    LCD1602_Delay50us();
    /*
     * The A2 board shares P0 with the common-cathode 7-segment segment bus.
     * LCD has latched the byte on E's falling edge, so clear P0 afterward to
     * keep every 7-segment segment off while P2.2..P2.4 select digits.
     */
    P0 = 0x00;
    if (command == 0x01)
    {
        Delay_ms(2); /* clear-display instruction needs extra execution time */
    }
}

static void LCD1602_WriteData(unsigned char data)
{
    LCD_E = 0;
    LCD_RS = 1;
    LCD_RW = 0;
    P0 = data;
    LCD1602_Delay50us();

    LCD_E = 1;
    LCD1602_Delay50us();
    LCD_E = 0;
    LCD1602_Delay50us();
    /* The LCD already latched data; zero blanks the A2 board's 7-segment bus. */
    P0 = 0x00;
}

static void LCD1602_SetCursor(unsigned char address)
{
    LCD1602_WriteCommand((unsigned char)(0x80 | address));
}

static void LCD1602_WriteText(const char *text)
{
    unsigned char count = 0;

    while (*text && (count < 16U))
    {
        LCD1602_WriteData((unsigned char)*text++);
        ++count;
    }
}

void LCD1602_Init(void)
{
    unsigned char i;

    LCD_RS = 0;
    LCD_RW = 0;
    LCD_E = 0;
    /* Blank the shared 7-segment segment bus during LCD startup as well. */
    P0 = 0x00;
    Delay_ms(50);

    /* Initialize in 8-bit, 2-line mode. */
    for (i = 0; i < 3U; ++i)
    {
        LCD1602_WriteCommand(0x38);
    }
    LCD1602_WriteCommand(0x0C); /* display on, cursor off */
    LCD1602_WriteCommand(0x06); /* increment cursor */
    LCD1602_WriteCommand(0x01); /* clear display */
    Delay_ms(2);
}

void LCD1602_ShowText(const char *line1, const char *line2)
{
    LCD1602_WriteCommand(0x01);
    Delay_ms(2);

    LCD1602_SetCursor(0x00);
    LCD1602_WriteText(line1);

    LCD1602_SetCursor(0x40);
    LCD1602_WriteText(line2);
}
