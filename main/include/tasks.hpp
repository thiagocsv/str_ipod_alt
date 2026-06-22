#pragma once

#include "include/AppConfig.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "audio_event_iface.h"
#include "include/LcdDriver.hpp"
#include "include/Searcher.hpp"

enum class UIState
{
    MAIN,
    LIST,
    PLAYING
};

void taskInitInterfaces();
void taskRouting(void *params);
void taskUI(void *params);
void taskAudio(void *params);
