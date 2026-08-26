#ifndef LCD_I2C_H
#define LCD_I2C_H

int lcd_init(int address);
void lcd_clear();
void lcd_set_cursor(int line);
void lcd_print(char message[]);
void lcd_update_status(const char *statusText);
void lcd_close();

#endif