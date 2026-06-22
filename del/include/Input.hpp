#pragma once

#include "esp_peripherals.h"
#include "periph_button.h"
#include "audio_event_iface.h"
#include "include/AppConfig.hpp"

class InputManager
{
public:
    void init();
    EVENT::Type processEvent(audio_event_iface_msg_t& msg);


private:
    esp_periph_set_handle_t set;
    uint8_t tap_count = 0;
    uint32_t last_tap_time = 0; // Antes era last_tap
    uint8_t last_btn_id = 254;   // Antes era last_btn
};
