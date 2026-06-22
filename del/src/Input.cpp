#include "include/Input.hpp"
#include "iot_knob.h"

static knob_handle_t s_knob = nullptr;

// --- Callbacks do Encoder ---
// Eles são disparados de forma assíncrona pelo hardware do ESP32 (PCNT)
static void knob_left_cb(void *arg, void *usr_data) {
    InputManager* manager = (InputManager*)usr_data;
    audio_event_iface_msg_t msg = {0};
    msg.cmd = EVENT_KNOB_LEFT;

    // Injeta a mensagem de "giro para a esquerda" na fila do sistema de áudio
    audio_event_iface_sendout(manager->evt_queue, &msg);
}

static void knob_right_cb(void *arg, void *usr_data) {
    InputManager* manager = (InputManager*)usr_data;
    audio_event_iface_msg_t msg = {0};
    msg.cmd = EVENT_KNOB_RIGHT;

    // Injeta a mensagem de "giro para a direita" na fila do sistema de áudio
    audio_event_iface_sendout(manager->evt_queue, &msg);
}


static void knob_left_cb(void *arg, void *usr_data) {
    InputManager* manager = (InputManager*)usr_data;
    audio_event_iface_msg_t msg = {0};
    msg.cmd = EVENT_KNOB_LEFT;

    // Injeta a mensagem de "giro para a esquerda" na fila do sistema de áudio
    audio_event_iface_sendout(manager->evt_queue, &msg);
}

static void knob_right_cb(void *arg, void *usr_data) {
    InputManager* manager = (InputManager*)usr_data;
    audio_event_iface_msg_t msg = {0};
    msg.cmd = EVENT_KNOB_RIGHT;

    // Injeta a mensagem de "giro para a direita" na fila do sistema de áudio
    audio_event_iface_sendout(manager->evt_queue, &msg);
}

esp_periph_set_config_t periph_cfg = DEFAULT_ESP_PERIPH_SET_CONFIG();
set = esp_periph_set_init(&periph_cfg);

// 1. Configura os botões
// Aproveitamos e adicionamos o clique do encoder (PIN_ENC::SW) na máscara!
periph_button_cfg_t btn_config =
{
    .gpio_mask = (1ULL << EVENT::PIN_ENTER) |
    (1ULL << EVENT::PIN_PREV) |
    (1ULL << EVENT::PIN_NEXT) |
    (1ULL << PIN_ENC::SW),
    .long_press_time_ms = 800
};
esp_periph_set_add_peripheral(set, periph_button_init(&btn_config));

// 2. Inicializa a fila de eventos do áudio ANTES de configurar os callbacks
audio_event_iface_cfg_t evt_cfg = AUDIO_EVENT_IFACE_DEFAULT_CFG();
evt_queue = audio_event_iface_init(&evt_cfg);
audio_event_iface_set_listener(esp_periph_set_get_event_iface(set), evt_queue);

// 3. Configura a leitura da Rotação usando a nova biblioteca
knob_config_t knob_cfg = {
    .default_direction = 0,
    .gpio_encoder_a = PIN_ENC::CLK, // Substitua pelo nome correto do seu pino CLK (A)
    .gpio_encoder_b = PIN_ENC::DT,  // Substitua pelo nome correto do seu pino DT (B)
};
s_knob = iot_knob_create(&knob_cfg);

// Registramos os eventos de giro passando 'this' no último argumento.
// Isso permite que o callback acesse as variáveis dessa classe (como evt_queue).
iot_knob_register_cb(s_knob, KNOB_LEFT, knob_left_cb, this);
iot_knob_register_cb(s_knob, KNOB_RIGHT, knob_right_cb, this);
}

EVENT::Type InputManager::processEvent(audio_event_iface_msg_t& msg)
{
    if(msg.cmd == EVENT_KNOB_LEFT) return EVENT::NAV_DOWN;
    if(msg.cmd == EVENT_KNOB_RIGHT) return EVENT::NAV_UP;

    if (msg.cmd == PERIPH_BUTTON_LONG_PRESSED)
    {
        if ((int)msg.data == PIN_PLAY_PAUSE) return EVENT::STOP;
        if ((int)msg.data == PIN_ENTER) return EVENT::BACK;
    }

    if (msg.cmd == PERIPH_BUTTON_RELEASED)
    {
        uint32_t now = xTaskGetTickCount() * portTICK_PERIOD_MS;
        int current_btn = (int)msg.data;

        if (now - last_tap_time < 300 && current_btn == last_btn_id) {
            tap_count++;
        } else {
            tap_count = 1;
        }

        last_tap_time = now;
        last_btn_id = current_btn;
    }

    return EVENT::NONE;
}
