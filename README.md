# STM32 Blue pill pomodoro timer

## Installation
You don't need to compile the code. Just download the latest `.bin` or `.hex` file from the **[Releases](../../releases)** page.
### Using st-link (Linux/Mac)
```bash
st-flash write Timer.bin 0x8000000
```

## Features v1.0
![Device Photo](assets/photo.jpg)
- **Time Management:** Standard Pomodoro cycle (25 min work / 5 min break).
- **Display:** Remaining time visualization on OLED (SPI protocol).
- **Controls:** Button handling via TIM2 interrupt (Start/Pause).
- **Feedback:** LED status indicator.
## Configuration

### Button
>PA10 > 1pin

>GND > 2pin

### Display
>PA3 (OLED_CS) > CS

>PA2 (OLED_DC) > DC

>PA1 (OLED_RES) > RES

>PA7 (SPI1_MOSI) > SDA

>PA5 (SPI1_SCK) > SCK

>3.3V > VCC

>GND > GND

## Equipment

- [STM32F103C8T6](https://aliexpress.ru/item/1005006310678506.html?sku_id=12000053102855578)

- [STLink V2](https://aliexpress.ru/item/1005006310678506.html?sku_id=12000053102855594)

- [TZT 1.3 OLED](https://aliexpress.ru/item/1005008365029314.html?sku_id=12000052570384991)

- [Button 12x12mm](https://aliexpress.ru/item/33004148697.html?sku_id=67104760630)


## Contributing

Pull requests are welcome. For major changes, please open an issue first
to discuss what you would like to change.

## License

[MIT](https://choosealicense.com/licenses/mit/)