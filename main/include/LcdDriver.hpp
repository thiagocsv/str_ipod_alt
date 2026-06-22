#pragma once

#include <string>
#include "driver/gpio.h"
#include "esp_rom_sys.h"

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

class LcdDriver
{
public:
    struct PINS
    {
        uint8_t rs, en;
        uint8_t data[8];
    };

    LcdDriver(const PINS& p) : pins(p) {}

    void init();
    void write(std::string txt, uint8_t x, uint8_t y, uint8_t offset);
    void clear();

private:
    PINS pins;
    void sendByte(uint8_t val, bool rs);
};
