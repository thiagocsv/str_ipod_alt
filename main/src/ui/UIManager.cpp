#include "include/ui/UIManager.hpp"
#include <stdint.h>

void UIManager::changeView(View *nextView)
{
    if(nextView != nullptr)
    {
        currentView = nextView;
        currentView->onEnter();
    }
}

void UIManager::process(uint32_t bits)
{
    if(currentView != nullptr)
    {
        if(bits)
            currentView->handleInput(bits);

        currentView->render();
    }
}
