#include "oled.h"
#include "spi.h" 
#include "fonts.h"

static void OLED_WriteCommand(uint8_t cmd) {
    // Выбираем экран (CS = 0)
    HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_RESET);
    // Это команда (DC = 0)
    HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_RESET);
    
    // Отправка
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 10);
    
    // Отпускаем экран (CS = 1)
    HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_SET);
}

static void OLED_WriteData(uint8_t data) {
    HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_RESET);
    // Это данные (DC = 1)
    HAL_GPIO_WritePin(OLED_DC_GPIO_Port, OLED_DC_Pin, GPIO_PIN_SET);
    
    HAL_SPI_Transmit(&hspi1, &data, 1, 10);
    
    HAL_GPIO_WritePin(OLED_CS_GPIO_Port, OLED_CS_Pin, GPIO_PIN_SET);
}


void OLED_Init(void) {
    // 1. Аппаратный сброс (Reset)
    HAL_GPIO_WritePin(OLED_RES_GPIO_Port, OLED_RES_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(OLED_RES_GPIO_Port, OLED_RES_Pin, GPIO_PIN_SET);
    HAL_Delay(100);

    // 2. Настройка контроллера (Magic Sequence)
    OLED_WriteCommand(0xAE); // Выключить дисплей
    
    OLED_WriteCommand(0x20); // Режим адресации
    OLED_WriteCommand(0x00); // Горизонтальный режим (удобно заливать)
    
    OLED_WriteCommand(0x8D); // Управление насосом заряда
    OLED_WriteCommand(0x14); // Включить насос (ОБЯЗАТЕЛЬНО для 3.3V)
    
    OLED_WriteCommand(0xAF); // Включить дисплей
    
    OLED_Clear();
}

void OLED_Clear(void) {
    OLED_Fill(0x00);
}

void OLED_Fill(uint8_t color){
    for (int page = 0; page < 8; page++){
        OLED_WriteCommand(0xB0 + page);
        OLED_WriteCommand(0x00);
        OLED_WriteCommand(0x10);

        for (int i = 0; i<132; i++){
            OLED_WriteData(color);
        }
    }

}

void OLED_PrintDigit(uint8_t x, uint8_t y, uint8_t digit_index){
    if (digit_index > 10){
        return ;
    }else{
        x += 2;
        OLED_WriteCommand(0xB0 + y);
        OLED_WriteCommand(0x00 + (x & 0x0F));
        OLED_WriteCommand(0x10 + (x >> 4));
        for (int i = 0; i < 5; i++){
            OLED_WriteData(Font_Digits[digit_index][i]);
        }
        OLED_WriteData(0x00);
    }
}

void OLED_UpdateScreen(void){}

