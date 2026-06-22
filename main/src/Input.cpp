#include "include/Input.hpp"
#include "include/AppConfig.hpp"
#include "iot_knob.h"
#include "driver/gpio.h" // Adicionado driver/gpio.h - debug

static knob_handle_t s_knob = nullptr;

static void knob_left_cb(void *arg, void *usr_data) {
    InputManager* manager = (InputManager*)usr_data;
    audio_event_iface_msg_t msg = {0};
    msg.cmd = 1001;
    audio_event_iface_sendout(manager->evt_queue, &msg);
}

static void knob_right_cb(void *arg, void *usr_data) {
    InputManager* manager = (InputManager*)usr_data;
    audio_event_iface_msg_t msg = {0};
    msg.cmd = 1002;
    audio_event_iface_sendout(manager->evt_queue, &msg);
}

void InputManager::init()
{
    // Na v5.x, recomenda-se resetar os pinos antes de usar - debug
    gpio_reset_pin((gpio_num_t)PIN_ENC::SW);
    gpio_set_direction((gpio_num_t)PIN_ENC::SW, GPIO_MODE_INPUT);
    gpio_pullup_en((gpio_num_t)PIN_ENC::SW);

    esp_periph_config_t periph_cfg = DEFAULT_ESP_PERIPH_SET_CONFIG();
    set = esp_periph_set_init(&periph_cfg);

    periph_button_cfg_t btn_config = {
        .gpio_mask = (1ULL << PIN_ENC::SW),
        .long_press_time_ms = 800
    };
    esp_periph_start(set, periph_button_init(&btn_config));

    audio_event_iface_cfg_t evt_cfg = AUDIO_EVENT_IFACE_DEFAULT_CFG();
    evt_queue = audio_event_iface_init(&evt_cfg);
    audio_event_iface_set_listener(esp_periph_set_get_event_iface(set), evt_queue);

    knob_config_t knob_cfg = {
        .default_direction = 0,
        .gpio_encoder_a = (gpio_num_t)PIN_ENC::CLK,
        .gpio_encoder_b = (gpio_num_t)PIN_ENC::DT,
    };
    s_knob = iot_knob_create(&knob_cfg);

    iot_knob_register_cb(s_knob, KNOB_LEFT, knob_left_cb, this);
    iot_knob_register_cb(s_knob, KNOB_RIGHT, knob_right_cb, this);
}

uint32_t InputManager::processEvent(audio_event_iface_msg_t& msg)
{
    if(msg.cmd == 1001) return EVENT::NAV_DOWN;
    if(msg.cmd == 1002) return EVENT::NAV_UP;

    if (msg.cmd == PERIPH_BUTTON_PRESSED || msg.cmd == PERIPH_BUTTON_RELEASE)
    {
        if ((int)msg.data == PIN_ENC::SW) return EVENT::ENTER;
    }

    return EVENT::NONE;
}
