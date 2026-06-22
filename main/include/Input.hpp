#pragma once

#include "esp_peripherals.h"
#include "periph_button.h"
#include "audio_event_iface.h"
#include "include/AppConfig.hpp"

class InputManager
{
public:
    void init();
    uint32_t processEvent(audio_event_iface_msg_t& msg);

    audio_event_iface_handle_t evt_queue; // Adicionado e tornado público - debug
    esp_periph_set_handle_t set;          // Tornado público - debug

private:
    uint8_t tap_count = 0;
    uint32_t last_tap_time = 0;
    uint8_t last_btn_id = 254;
};
