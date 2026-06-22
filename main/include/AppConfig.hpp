#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

#include "tasks.hpp"

// #include "include/AppConfig.hpp" // Removido: inclusão circular - debug
// Removidas inclusões desnecessárias aqui para evitar dependências circulares

typedef uint32_t EventBits_t;

namespace EVENT
{
    enum Type : EventBits_t {
        NONE            = 0,
        NAV_UP          = (1 << 0),
        NAV_DOWN        = (1 << 1),
        ENTER           = (1 << 2),
        BACK            = (1 << 3),
        PLAY_PAUSE      = (1 << 4),
        NEXT            = (1 << 5),
        PREV            = (1 << 6),
        SONG_END        = (1 << 7),
        VOL_UP          = (1 << 8),
        VOL_DOWN        = (1 << 9),
        STOP            = (1 << 10)
    };
}

#include "ui/View.hpp"

#include "ui/UIManager.hpp"
#include "ui/Screen.hpp"
#include "AudioEngine.hpp"
#include "Input.hpp"
#include "Searcher.hpp"
#include "LcdDriver.hpp"

// pinos para LCD
namespace PIN_LCD
{
    const uint8_t en = 22; // Ajustado pino - debug
    const uint8_t rs = 21; // Ajustado pino - debug
    const uint8_t d[8] = {19, 18, 5, 17, 16, 4, 0, 2}; // Ajustado pinos - debug
}

// pinos para encoder
namespace PIN_ENC
{
    const uint8_t CLK = 32; // Ajustado pino - debug
    const uint8_t SW = 33;  // Ajustado pino - debug
    const uint8_t DT = 35;  // Ajustado pino - debug
}

// pinos de comunicação com o DAC
namespace PIN_I2S
{
    const uint8_t BCK = 26; // Ajustado pino - debug
    const uint8_t WS = 25;  // Ajustado pino - debug
    const uint8_t IO = 27;  // Ajustado pino - debug
}

namespace PIN_SD
{
    const uint8_t MISO = 12; // Ajustado pino - debug
    const uint8_t MOSI = 13; // Ajustado pino - debug
    const uint8_t CLK = 14;  // Ajustado pino - debug
    const uint8_t CS = 15;   // Ajustado pino - debug
}

// Definição das opções do menu principal do iPod
namespace OPT {
    const int max_main = 5;
    const char* const main_list[] = {
        "Musica",
        "Artistas",
        "Albuns",
        "Playlists",
        "Definicoes"
    };
}

namespace CONF
{
    inline const char* MOUNT_POINT = "/sdcard";
    inline const char* MUSIC_PATH = "/sdcard/music";
    const uint8_t LCD_COL = 16; // Ajustado colunas - debug
    const uint8_t LCD_ROW = 2;
    const uint8_t DEB = 50;
}

struct PlaybackState 
{
    uint32_t current_song_pos = 0;
    uint32_t album_first_track = 0;
    uint32_t album_total_tracks = 0;
    bool is_paused = false;
};

// Declarações forward para evitar inclusões circulares
class AudioEngine;
class InputManager;
class LcdDriver;
class Searcher;
class UIManager;
class ViewMain;
class ViewList;
class ViewPlaying;

extern InputManager inputManager; // Nome padronizado - debug
extern LcdDriver display;
extern Searcher finder;
extern QueueHandle_t commandQueue;
extern EventGroupHandle_t uiEvents;
extern EventGroupHandle_t audioEvents;
extern SemaphoreHandle_t sdMutex;
extern PlaybackState playerState;
extern UIManager uiManager;
extern ViewMain viewMain;
extern ViewList viewList;
extern ViewPlaying viewPlay;

bool SDInit(); // Protótipo adicionado - debug
