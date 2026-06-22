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
        
        uint8_t next_mode = 0;
        if(selected == 0) next_mode = 0; // SONGS
        else if(selected == 1) next_mode = 1; // ARTISTS
        else if(selected == 2) next_mode = 2; // ALBUMS
        else if(selected == 3) next_mode = 3; // GENRES

        viewList.setMode(next_mode);
        uiManager.changeView(&viewList);
    }
}

void ViewMain::render()
{
    if(redraw)
    {
        display.clear();
        display.write(">", 0, arrow_pos, CONF::LCD_COL);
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

    max_items = Searcher::getTotal(current_mode);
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
        // Lógica de subir um nível
        if(current_mode == 0) { // De SONGS para ALBUMS
            current_mode = 2;
            this->onEnter();
        } 
        else if(current_mode == 2) { // De ALBUMS para ARTISTS
            current_mode = 1;
            this->onEnter();
        } 
        else { // volta pro Menu Principal
            uiManager.changeView(&viewMain);
        }
    }
    if(bits & EVENT::ENTER)
    {
        uint32_t selected_index = arrow_pos ? row[1] : row[0];

        if (current_mode == 1) // ARTISTS
        {
            ArtistFilter artist;
            Searcher::getArtist(selected_index, artist);
            artist_first_album = artist.first_album;
            
            current_mode = 2; // Muda pra Álbuns
            this->onEnter();
        }
        else if (current_mode == 2) // ALBUMS
        {
            uint32_t abs_album = artist_first_album + selected_index;
            AlbumFilter album;
            Searcher::getAlbum(abs_album, album);
            album_first_track = album.first_track;
            
            current_mode = 0; // Muda pra Músicas
            this->onEnter();
        }
        else if (current_mode == 0) // SONGS
        {
            uint32_t abs_song = album_first_track + selected_index;
            
            playerState.current_song_pos = abs_song;
            playerState.album_first_track = album_first_track;
            playerState.album_total_tracks = max_items;

            TrackFilter track;
            Searcher::getTrack(abs_song, track);
            player.play(Searcher::filePath(track));

            uiManager.changeView(&viewPlay);
        }
    }
}

void ViewList::render()
{
    if(redraw)
    {
        display.clear();
        display.write(">", 0, arrow_pos, CONF::LCD_COL);

        if (current_mode == 1) // ARTISTS
        {
            ArtistFilter a0, a1;
            if(Searcher::getArtist(row[0], a0)) display.write(a0.name, 1, 0, CONF::LCD_COL);
            if(row[1] < max_items && Searcher::getArtist(row[1], a1)) display.write(a1.name, 1, 1, CONF::LCD_COL);
        }
        else if (current_mode == 2) // ALBUMS
        {
            uint32_t pos0 = artist_first_album + row[0];
            uint32_t pos1 = artist_first_album + row[1];
            AlbumFilter al0, al1;
            
            if(Searcher::getAlbum(pos0, al0)) display.write(al0.name, 1, 0, CONF::LCD_COL);
            if(row[1] < max_items && Searcher::getAlbum(pos1, al1)) display.write(al1.name, 1, 1, CONF::LCD_COL);
        }
        else if (current_mode == 0) // SONGS
        {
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
    if(bits & EVENT::BACK)
    {
        uiManager.changeView(&viewList);
    }
}

void ViewPlaying::render()
{
    static uint8_t tick_count = 0;
    tick_count++;

    if(redraw || tick_count >= 10)
    {
        display.clear();

        TrackFilter current_track;
        Searcher::getTrack(playerState.current_song_pos, current_track);
        std::string status_icon = playerState.is_paused ? "|| " : ">  ";
        display.write(status_icon + std::string(current_track.name), 0, 0, CONF::LCD_COL);

        int elap_sec = player.getElapsed();
        int tot_sec  = player.getTotal();

        int elap_m = elap_sec / 60;
        int elap_s = elap_sec % 60;
        int tot_m  = tot_sec / 60;
        int tot_s  = tot_sec % 60;

        char time_str[16];
        std::snprintf(time_str, sizeof(time_str), "%02d:%02d/%02d:%02d", elap_m, elap_s, tot_m, tot_s);
        
        display.write(std::string(time_str), 5, 1, CONF::LCD_COL);

        redraw = false;
        tick_count = 0;
    }
}
