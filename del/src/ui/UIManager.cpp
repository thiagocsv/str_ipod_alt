#include "include/ui/UIManager.hpp"

void UIManager::changeView(View *nextView)
{
    if(nextView != nullptr)
    {
        currentView = nextView;
        currentView->onEnter();
    }
}

void UIManager::process(EventBits_t bits)
{
    if(currentView != nullptr)
    {
        if(bits)
            currentView->handleInput(bits);

        currentView->render();
    }
}
