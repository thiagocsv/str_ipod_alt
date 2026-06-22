#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"

#include "include/AppConfig.hpp"
#include "include/tasks.hpp"
#include "include/ui/UIManager.hpp"
#include "include/ui/Screen.hpp"
#include "include/AudioEngine.hpp"
#include "include/Input.hpp"
#include "include/Searcher.hpp"
#include "include/LcdDriver.hpp"

namespace EVENT
{
    const EventBits_t NAV_UP        = (1 << 0);
    const EventBits_t NAV_DOWN      = (1 << 1);
    const EventBits_t ENTER         = (1 << 2);
    const EventBits_t BACK          = (1 << 3);
    const EventBits_t PLAY_PAUSE    = (1 << 4);
    const EventBits_t NEXT          = (1 << 5);
    const EventBits_t PREV          = (1 << 6);
    const EventBits_t SONG_END      = (1 << 7);
    const EventBits_t VOL_UP        = (1 << 8);
    const EventBits_t VOL_DOWN      = (1 << 9);
    const EventBits_t STOP          = (1 << 10);
}

//pinos para LCD
namespace PIN_LCD
{
    const uint8_t en = 00;
    const uint8_t rs = 00;
    const uint8_t d[8] = {00, 00, 00, 00, 00, 00, 00, 00};
}

//ṕinos para encoder
namespace PIN_ENC
{
    const uint8_t CLK = 00;
    const uint8_t SW = 00;
    const uint8_t DT = 00;
}

//pinos de comunicação com o DAC
namespace PIN_I2S
{
    const uint8_t BCK = 00;
    const uint8_t WS = 00;
    const uint8_t IO = 00;
}

namespace PIN_SD
{
    const uint8_t MISO = 00;
    const uint8_t MOSI = 00;
    const uint8_t CLK = 00;
    const uint8_t CS = 00;
}


    /* determinação do do event group e seus bits */

// Definição das opções do menu principal do iPod
namespace OPT {
    const int max_main = 5; // A quantidade total de itens abaixo
    const char* const main_list[] = {
        "Musica",
        "Artistas",
        "Albuns",
        "Playlists",
        "Definicoes"
    };
}
    /* determinações do hardware */

namespace CONF
{
    const char* MOUNT_POINT = "/sdcard";
    const char* MUSIC_PATH = "/sdcard/music";
    const uint8_t LCD_COL = 15;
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
    /* objetos globais */

class AudioEngine;
class InputManager;
class LcdDriver;
class Searcher;
class UIManager;
class ViewMain;
class ViewList;
class ViewPlaying;

extern AudioEngine player;
extern InputManager input;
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
