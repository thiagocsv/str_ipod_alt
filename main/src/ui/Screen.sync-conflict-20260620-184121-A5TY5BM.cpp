#include "include/LcdDriver.hpp"
#include "include/Searcher.hpp"
#include "include/ui/Screen.hpp"
#include "include/ui/UIManager.hpp"
#include "include/AppConfig.hpp"
#include "include/AudioEngine.hpp"
#include <cstdio>

extern UIManager uiManager;
extern ViewMain viewMain;
extern ViewList viewList;
extern ViewPlaying viewPlay;
extern LcdDriver display;
extern AudioEngine player;
extern PlaybackState playerState;

void ViewMain::handleInput(uint32_t bits)
{
    if(bits & EVENT::NAV_DOWN)
    {
        if(arrow_pos && row[1] < OPT::max_main - 1) {
            row[0]++; row[1]++;
        }
        arrow_pos = true;
        redraw = true;
    }
    if(bits & EVENT::NAV_UP)
    {
        if(!arrow_pos && row[0] > 0) {
            row[0]--; row[1]--;
        }
        arrow_pos = false;
        redraw = true;
    }
    if(bits & EVENT::ENTER)
    {
        uint8_t selected = arrow_pos ? row[1] : row[0];
        uint8_t next_mode = selected; // Mapeamento direto
        viewList.setMode(next_mode);
        uiManager.changeView(&viewList);
    }
}

void ViewMain::render()
{
    if(redraw)
    {
        display.clear();
        display.write(">", 0, arrow_pos ? 1 : 0, CONF::LCD_COL);
        display.write(OPT::main_list[row[0]], 1, 0, CONF::LCD_COL);
        if(row[1] < OPT::max_main) {
            display.write(OPT::main_list[row[1]], 1, 1, CONF::LCD_COL);
        }
        redraw = false;
    }
}

void ViewList::onEnter()
{
    row[0] = 0;
    row[1] = 1;
    arrow_pos = false;
    redraw = true;

    if (current_mode == 1) { // Artistas
        max_items = Searcher::getTotal("artists");
    } else if (current_mode == 2) { // Álbuns
        max_items = Searcher::getTotal("albums");
        artist_first_album = 0;
    } else if (current_mode == 0) { // Músicas
        max_items = Searcher::getTotal("tracks");
        album_first_track = 0;
    }
}

void ViewList::handleInput(uint32_t bits)
{
    if(bits & EVENT::NAV_DOWN)
    {
        if(arrow_pos && row[1] < max_items - 1) {
            row[0]++; row[1]++;
        }
        arrow_pos = true;
        redraw = true;
    }
    if(bits & EVENT::NAV_UP)
    {
        if(!arrow_pos && row[0] > 0) {
            row[0]--; row[1]--;
        }
        arrow_pos = false;
        redraw = true;
    }
    if(bits & EVENT::BACK)
    {
        if(current_mode == 0) { current_mode = 2; this->onEnter(); } 
        else if(current_mode == 2) { current_mode = 1; this->onEnter(); } 
        else { uiManager.changeView(&viewMain); }
    }
    if(bits & EVENT::ENTER)
    {
        uint32_t selected_index = arrow_pos ? row[1] : row[0];
        if (current_mode == 1) {
            ArtistFilter artist;
            if(Searcher::getArtist(selected_index, artist)) {
                artist_first_album = artist.first_album;
                max_items = artist.total;
                current_mode = 2;
                row[0] = 0; row[1] = 1; arrow_pos = false; redraw = true;
            }
        }
        else if (current_mode == 2) {
            uint32_t abs_album = artist_first_album + selected_index;
            AlbumFilter album;
            if(Searcher::getAlbum(abs_album, album)) {
                album_first_track = album.first_track;
                max_items = album.total;
                current_mode = 0;
                row[0] = 0; row[1] = 1; arrow_pos = false; redraw = true;
            }
        }
        else if (current_mode == 0) {
            uint32_t abs_song = album_first_track + selected_index;
            playerState.current_song_pos = abs_song;
            playerState.album_first_track = album_first_track;
            playerState.album_total_tracks = max_items;
            TrackFilter track;
            if(Searcher::getTrack(abs_song, track)) {
                player.play(Searcher::filePath(track));
                uiManager.changeView(&viewPlay);
            }
        }
    }
}

void ViewList::render()
{
    if(redraw)
    {
        display.clear();
        display.write(">", 0, arrow_pos ? 1 : 0, CONF::LCD_COL);
        if (current_mode == 1) {
            ArtistFilter a0, a1;
            if(Searcher::getArtist(row[0], a0)) display.write(a0.name, 1, 0, CONF::LCD_COL);
            if(row[1] < max_items && Searcher::getArtist(row[1], a1)) display.write(a1.name, 1, 1, CONF::LCD_COL);
        }
        else if (current_mode == 2) {
            uint32_t pos0 = artist_first_album + row[0];
            uint32_t pos1 = artist_first_album + row[1];
            AlbumFilter al0, al1;
            if(Searcher::getAlbum(pos0, al0)) display.write(al0.name, 1, 0, CONF::LCD_COL);
            if(row[1] < max_items && Searcher::getAlbum(pos1, al1)) display.write(al1.name, 1, 1, CONF::LCD_COL);
        }
        else if (current_mode == 0) {
            uint32_t pos0 = album_first_track + row[0];
            uint32_t pos1 = album_first_track + row[1];
            TrackFilter t0, t1;
            if(Searcher::getTrack(pos0, t0)) display.write(t0.name, 1, 0, CONF::LCD_COL);
            if(row[1] < max_items && Searcher::getTrack(pos1, t1)) display.write(t1.name, 1, 1, CONF::LCD_COL);
        }
        redraw = false;
    }
}

void ViewPlaying::handleInput(uint32_t bits)
{
    if(bits & EVENT::BACK) uiManager.changeView(&viewList);
}

void ViewPlaying::render()
{
    static uint8_t tick_count = 0;
    if(redraw || ++tick_count >= 10)
    {
        display.clear();
        TrackFilter current_track;
        if(Searcher::getTrack(playerState.current_song_pos, current_track)) {
            std::string status_icon = playerState.is_paused ? "|| " : ">  ";
            display.write(status_icon + std::string(current_track.name), 0, 0, CONF::LCD_COL);
        }
        char time_str[128];
        std::snprintf(time_str, sizeof(time_str), "%02d:%02d/%02d:%02d", player.getElapsed()/60, player.getElapsed()%60, player.getTotal()/60, player.getTotal()%60);
        display.write(std::string(time_str), 5, 1, CONF::LCD_COL);
        redraw = false;
        tick_count = 0;
    }
}
