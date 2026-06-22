#pragma once
#include <stdint.h>

class View
{
public:
    virtual ~View() = default;

    virtual void onEnter()
    {
        redraw = true;
    }

    virtual void handleInput(uint32_t bits) = 0;

    virtual void render() = 0;

protected:
    bool redraw = true;
};
