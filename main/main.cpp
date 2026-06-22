#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "include/AppConfig.hpp"
#include "include/tasks.hpp"
#include "include/ui/UIManager.hpp"
#include "include/ui/Screen.hpp"
#include "include/AudioEngine.hpp"
#include "include/Input.hpp"
#include "include/Searcher.hpp"
#include "include/LcdDriver.hpp"

PlaybackState playerState;

UIManager uiManager;
ViewMain viewMain;
ViewList viewList;
ViewPlaying viewPlay;

AudioEngine player;
InputManager inputManager;
Searcher finder;
LcdDriver::PINS lcd_pins =
{
    PIN_LCD::rs, 
    PIN_LCD::en, 
    {PIN_LCD::d[0], PIN_LCD::d[1], PIN_LCD::d[2], PIN_LCD::d[3], 
     PIN_LCD::d[4], PIN_LCD::d[5], PIN_LCD::d[6], PIN_LCD::d[7]}
};
LcdDriver display(lcd_pins);

EventGroupHandle_t uiEvents = NULL;
EventGroupHandle_t audioEvents = NULL;
QueueHandle_t commandQueue = NULL;
SemaphoreHandle_t sdMutex = NULL;

extern "C" void app_main()
{
    if(!SDInit())
        return;

    uiEvents = xEventGroupCreate();
    audioEvents = xEventGroupCreate();

    commandQueue = xQueueCreate(10, sizeof(uint32_t));
    sdMutex = xSemaphoreCreateMutex();

    taskInitInterfaces();

    vTaskDelete(NULL);
}
