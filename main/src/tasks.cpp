#include "include/tasks.hpp"
#include "include/ui/UIManager.hpp"
#include "include/ui/Screen.hpp" // Adicionado para views - debug
#include "AppConfig.hpp"
#include "AudioEngine.hpp"

extern AudioEngine player;
extern PlaybackState playerState;

void taskInitInterfaces()
{
    display.init();
    player.init();
    inputManager.init(); // Adicionado inicialização do input - debug

    xTaskCreatePinnedToCore(taskRouting, "router", 2048, nullptr, 4, nullptr, 0); // xTaskCreate - debug
    xTaskCreatePinnedToCore(taskAudio, "audio", 8192, nullptr, 5, nullptr, 1);   // xTaskCreate - debug
    xTaskCreatePinnedToCore(taskUI, "ui", 4096, nullptr, 3, nullptr, 0);         // xTaskCreate - debug

    vTaskDelete(nullptr);
}

void taskRouting(void *params)
{
    audio_event_iface_msg_t msg;

    while(1)
    {
        if(audio_event_iface_listen(inputManager.evt_queue, &msg, portMAX_DELAY) == ESP_OK)
        {
            //uint32_t cmd_event = inputManager.processEvent(msg); // EVENT::Type - debug
            EVENT::Type cmd_event = static_cast<EVENT::Type>(inputManager.processEvent(msg));

            switch(cmd_event)
            {
                case EVENT::PLAY_PAUSE:
                case EVENT::NEXT:
                case EVENT::PREV:
                case EVENT::STOP:
                    xEventGroupSetBits(audioEvents, (EventBits_t)cmd_event); // Cast - debug
                    break;

                case EVENT::NAV_UP:
                case EVENT::NAV_DOWN:
                case EVENT::BACK:
                case EVENT::ENTER:
                    xEventGroupSetBits(uiEvents, (EventBits_t)cmd_event); // Cast - debug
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
            EVENT::PLAY_PAUSE | EVENT::NEXT | EVENT::PREV | EVENT::STOP | EVENT::SONG_END, // Simplificado bits - debug
            pdTRUE,
            pdFALSE,
            portMAX_DELAY
        );

        if(bits)
        {
            if(bits & EVENT::PLAY_PAUSE)
            {
                playerState.is_paused = !playerState.is_paused;
                if(playerState.is_paused) player.pause();
                else player.resume();
            }
            else if((bits & EVENT::NEXT) || (bits & EVENT::SONG_END))
            {
                playerState.current_song_pos++;
                if(playerState.current_song_pos >= playerState.album_first_track + playerState.album_total_tracks)
                    playerState.current_song_pos = playerState.album_first_track;

                TrackFilter next_track;
                if(Searcher::getTrack(playerState.current_song_pos, next_track)) {
                    player.play(Searcher::filePath(next_track));
                    playerState.is_paused = false;
                }
            }
            else if(bits & EVENT::PREV)
            {
                if(playerState.current_song_pos > playerState.album_first_track)
                    playerState.current_song_pos--;
                else
                    playerState.current_song_pos = (playerState.album_first_track + playerState.album_total_tracks) - 1;

                TrackFilter prev_track;
                if(Searcher::getTrack(playerState.current_song_pos, prev_track)) {
                    player.play(Searcher::filePath(prev_track));
                    playerState.is_paused = false;
                }
            }
            else if(bits & EVENT::STOP)
            {
                player.stop();
                playerState.is_paused = true;
            }
        }
    }
}

void taskUI(void *params)
{
    display.clear();
    display.write("iPod on ESP32", 0, 0, 0); // Ajustado offset - debug
    display.write("Starting...", 0, 1, 0);   // Ajustado offset - debug
    vTaskDelay(pdMS_TO_TICKS(1500));

    uiManager.changeView(&viewMain);

    while(1)
    {
        EventBits_t bits = xEventGroupWaitBits
        (
            uiEvents,
            0xFFF, // Espera qualquer bit - debug
            pdTRUE,
            pdFALSE,
            pdMS_TO_TICKS(100) 
        );
        
        uiManager.process(bits);
    }
}
