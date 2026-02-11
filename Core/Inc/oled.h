#ifndef OLED_H
#define OLED_H

#include "main.h"
#include "stdint.h"


void OLED_Init(void);
void OLED_Clear(void);
void OLED_Fill(uint8_t color);
void OLED_UpdateScreen(void);
void OLED_PrintDigit(uint8_t x, uint8_t y, uint8_t digit_index);

#endif