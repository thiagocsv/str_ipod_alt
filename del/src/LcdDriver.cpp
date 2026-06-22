#include "include/LcdDriver.hpp"

void LcdDriver::init()
{
    gpio_set_direction(PIN_LCD::rs, GPIO_MODE_OUTPUT);
    gpio_set_direction(PIN_LCD::en, GPIO_MODE_OUTPUT);

    vTaskDelay(pdMS_TO_TICKS(50));
}

void LcdDriver::sendByte(uint8_t value, bool rs)
{
    gpio_set_level(PIN_LCD::rs, rs);

    for(int i=0;i<8;i++)
        gpio_set_level(PIN_LCD::d[i], (value >> i) & 0x01);

    gpio_set_level(PIN_LCD::en, 1);
    esp_rom_delay_us(1);
    gpio_set_level(PIN_LCD::en, 0);
    esp_rom_delay_us(50);
}

void LcdDriver::write(std::string txt, uint8_t x, uint8_t y, uint8_t offset)
{
    uint8_t base_addr = (y == 0) ? 0x80 : 0xC0;
    uint8_t place = base_addr + x;

    sendByte(place, 0);

    for(int i=0;i<txt.length();i++)
        sendByte(txt[i], 1);

    if(txt.length() > 16)
        for(int i=0;i<(txt.length() - 16);i++)
        {
            vTaskDelay(pdMS_TO_TICKS(500));
            sendByte(0x18, 0);
        }
}
