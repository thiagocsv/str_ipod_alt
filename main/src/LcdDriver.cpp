#include "include/LcdDriver.hpp"
#include "driver/gpio.h"
#include "esp_rom_sys.h" // Atualizado para v5.x - debug

void LcdDriver::init()
{
    gpio_reset_pin((gpio_num_t)pins.rs); // Usar membro pins - debug
    gpio_set_direction((gpio_num_t)pins.rs, GPIO_MODE_OUTPUT);
    gpio_reset_pin((gpio_num_t)pins.en);
    gpio_set_direction((gpio_num_t)pins.en, GPIO_MODE_OUTPUT);

    for(int i=0; i<8; i++) {
        gpio_reset_pin((gpio_num_t)pins.data[i]);
        gpio_set_direction((gpio_num_t)pins.data[i], GPIO_MODE_OUTPUT);
    }

    vTaskDelay(pdMS_TO_TICKS(50));
}

void LcdDriver::sendByte(uint8_t value, bool rs)
{
    gpio_set_level((gpio_num_t)pins.rs, rs);

    for(int i=0;i<8;i++)
        gpio_set_level((gpio_num_t)pins.data[i], (value >> i) & 0x01);

    gpio_set_level((gpio_num_t)pins.en, 1);
    esp_rom_delay_us(1);
    gpio_set_level((gpio_num_t)pins.en, 0);
    esp_rom_delay_us(50);
}

void LcdDriver::write(std::string txt, uint8_t x, uint8_t y, uint8_t offset)
{
    uint8_t base_addr = (y == 0) ? 0x80 : 0xC0;
    uint8_t place = base_addr + x;

    sendByte(place, 0);

    for(size_t i=0; i<txt.length(); i++) // size_t - debug
        sendByte(txt[i], 1);

    if(txt.length() > 16)
        for(size_t i=0; i<(txt.length() - 16); i++)
        {
            vTaskDelay(pdMS_TO_TICKS(500));
            sendByte(0x18, 0);
        }
}

void LcdDriver::clear() {
    sendByte(0x01, false);
    vTaskDelay(pdMS_TO_TICKS(2));
}
