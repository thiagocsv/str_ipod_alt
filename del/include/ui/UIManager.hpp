#pragma once
#include "include/ui/View.hpp"

class UIManager
{
public:
    class View;

    void changeView(View *nextView);

    void process(EventBits_t bits);

private:
    View *currentView = nullptr;
};
