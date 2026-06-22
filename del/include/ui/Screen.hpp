#pragma once
#include "include/ui/View.hpp"
#include "include/Searcher.hpp"

class ViewMain : public View
{
public:
    void handleInput(uint32_t bits) override;
    void render() override;

private:
    uint8_t row[2] = {0, 1};
    bool arrow_pos = false;
    uint8_t max_rows = 4;
    std::string options[4] = {"Songs", "Artists", "Albums", "Genres"};
};

class ViewList : public View
{
public:
    void handleInput(uint32_t bits) override;
    void render() override;
    void setMode(uint8_t mode) {current_mode = mode;}
    void onEnter() override;

private:
    uint8_t row[2] = {0, 1};
    bool arrow_pos = false;

    uint32_t artist_first_album = 0;
    uint32_t album_first_track = 0;
    uint32_t max_items = 0;

    uint8_t current_mode = 0;
};

class ViewPlaying : public View
{
public:
    void handleInput(uint32_t bits) override;
    void render() override;
};
