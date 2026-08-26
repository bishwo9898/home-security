#include <stdio.h>
#include <string.h>
#include <time.h>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include "lcd_i2c.h"

#define LCD_CHR 1
#define LCD_CMD 0

/* starting addresses for the two rows on a standard 16x2 LCD. */
#define LCD_LINE_1 0x80
#define LCD_LINE_2 0xC0

#define LCD_BACKLIGHT 0x08
#define ENABLE 0x04

int lcdFile = -1;

void lcd_write_word(int data)
{
     int temp;

     temp = data | LCD_BACKLIGHT;

     wiringPiI2CWrite(lcdFile, temp);
}

void lcd_toggle_enable(int data)
{
     delay(1);
     lcd_write_word(data | ENABLE);

     delay(1);
     lcd_write_word(data & ~ENABLE);

     delay(1);
}

void lcd_send_byte(int bits, int mode)
{
     int highBits;
     int lowBits;

     highBits = mode | (bits & 0xF0);
     lowBits = mode | ((bits << 4) & 0xF0);

     lcd_write_word(highBits);
     lcd_toggle_enable(highBits);

     lcd_write_word(lowBits);
     lcd_toggle_enable(lowBits);
}

int lcd_init(int address)
{
     lcdFile = wiringPiI2CSetup(address);

     if (lcdFile == -1)
     {
          printf("LCD setup failed.\n");
          return -1;
     }

     delay(50);

     lcd_send_byte(0x33, LCD_CMD);
     delay(5);

     lcd_send_byte(0x32, LCD_CMD);
     delay(5);

     lcd_send_byte(0x28, LCD_CMD);
     delay(5);

     lcd_send_byte(0x0C, LCD_CMD);
     delay(5);

     lcd_send_byte(0x06, LCD_CMD);
     delay(5);

     lcd_send_byte(0x01, LCD_CMD);
     delay(5);

     return 0;
}

void lcd_clear()
{
     if (lcdFile != -1)
     {
          lcd_send_byte(0x01, LCD_CMD);
          delay(5);
     }
}

void lcd_set_cursor(int line)
{
     if (lcdFile != -1)
     {
          if (line == 1)
          {
               lcd_send_byte(LCD_LINE_1, LCD_CMD);
          }
          else
          {
               lcd_send_byte(LCD_LINE_2, LCD_CMD);
          }
     }
}

void lcd_print(char message[])
{
     int i;

     if (lcdFile != -1)
     {
          i = 0;

          while (message[i] != '\0')
          {
               lcd_send_byte(message[i], LCD_CHR);
               i++;
          }
     }
}

void lcd_get_date_time(char text[], int size)
{
     time_t now;
     struct tm *timeInfo;

     time(&now);
     timeInfo = localtime(&now);

     strftime(text, size, "%m/%d %H:%M:%S", timeInfo);
}

void lcd_update_status(const char *statusText)
{
     char line1[17];
     char line2[17];
     char dateTime[20];

     lcd_get_date_time(dateTime, sizeof(dateTime));

     snprintf(line1, sizeof(line1), "%-16s", statusText);
     snprintf(line2, sizeof(line2), "%-16s", dateTime);

     lcd_set_cursor(1);
     lcd_print(line1);

     lcd_set_cursor(2);
     lcd_print(line2);
}

void lcd_close()
{
     lcd_clear();
}
