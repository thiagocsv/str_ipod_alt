#pragma once
#include "include/ui/View.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"

class View;

class UIManager
{
public:
    void changeView(View *nextView);

    void process(EventBits_t bits);

private:
    View *currentView = nullptr;
};
