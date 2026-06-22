#include "include/tasks.hpp"
#include "include/UIManager.hpp"

void taskInitInterfaces()
{
    display.init();
    player.init();

    xCreateTaskPinnedToCore(taskRouting, "router", 2048, nullptr, 4, nullptr, 0);
    xCreateTaskPinnedToCore(taskAudio, "audio", 8192, nullptr, 5, nullptr, 1);
    xCreateTaskPinnedToCore(taskUI, "ui", 4096, nullptr, 3, nullptr, 0);

    vTaskDelete(nullptr);
}

extern InputManager inputManager;

void taskRouting()
{
    audio_event_iface_msg_t msg;

    while(1)
    {
        if(audio_event_iface_listen(inputManager.evt_queue, &msg, portMAX_DELAY) == ESP_OK)
        {
            EVENT cmd_event = inputManager.processEvent(msg);

            switch(cmd_event)
            {
                case EVENT::PLAY_PAUSE:
                case EVENT::NEXT:
                case EVENT::PREV:
                case EVENT::STOP:
                    xEventGroupSetBits(audioEvents, cmd_event);
                    break;

                case EVENT::NAV_UP:
                case EVENT::NAV_DOWN:
                case EVENT::BACK:
                case EVENT::ENTER:
                    xEventGroupSetBits(uiEvents, cmd_event);
                    break;

                default:
                    break;
            }
        }
    }
}

void taskAudio(void *params)
{
    while(1)
    {
        EventBits_t bits = xEventGroupWaitBits
        (
            audioEvents,
            EVENT::ENTER | EVENT::BACK | EVENT::NAV_UP | EVENT::NAV_DOWN | EVENT::VOL_UP | EVENT::VOL_DOWN | EVENT::PREV | EVENT::NEXT | EVENT::STOP | EVENT::SONG_END,
            pdTRUE,
            pdFALSE,
            portMAX_DELAY
        );

        if(bits)
        {
            if(bits & EVENT::PLAY_PAUSE)
            {
                playerState.is_paused = !playerState.is_paused;

                if(playerState.is_paused)
                    player.pause();
                else
                    player.resume();
            }
            else if((bits & EVENT::NEXT) || (bits & EVENT::SONG_END))
            {
                playerState.current_song_pos++;

                if(playerState.current_song_pos >= playerState.album_first_track + playerState.album_total_tracks)
                    playerState.current_song_pos = playerState.album_first_track;

                TrackFilter next_track;
                Searcher::getTrack(playerState.current_song_pos, next_track);

                player.play(Searcher::filePath(next_track));
                playerState.is_paused = false;
            }
            else if(bits & EVENT::PREV)
            {
                if(playerState.current_song_pos > playerState.album_first_track)
                    playerState.current_song_pos--;
                else
                    playerState.current_song_pos = (playerState.album_first_track + playerState.album_total_tracks) - 1;

                TrackFilter prev_track;
                Searcher::getTrack(playerState.current_song_pos, prev_track);

                player.play(Searcher::filePath(prev_track));
                playerState.is_paused = false;
            }
            else if(bits & EVENT::STOP)
            {
                player.stop();
                playerState.is_paused = true;
            }
        }
    }
}

extern UIManager uiManager;
extern ViewMain viewMain;

void taskUI(void *params)
{
    display.clear();
    display.write("iPod on ESP32", 0, 0, 16);
    display.write("Starting...", 0, 1, 16);
    vTaskDelay(pdMS_TO_TICKS(1500));

    uiManager.changeView(&viewMain);

    while(1)
    {
        EventBits_t bits = xEventGroupWaitBits
        (
            uiEvents,
            EVENT::ENTER | EVENT::BACK | EVENT::NAV_UP | EVENT::NAV_DOWN | EVENT::VOL_UP | EVENT::VOL_DOWN,
            pdTRUE,
            pdFALSE,
            pdMS_TO_TICKS(100) 
        );
        
        uiManager.process(bits);
    }
}
