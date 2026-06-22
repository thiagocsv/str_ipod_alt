#pragma once

#include "audio_pipeline.h"
#include "audio_element.h"
#include "audio_event_iface.h"
#include "mp3_decoder.h"
#include "i2s_stream.h"
#include <string>
#include <vector>

class AudioEngine
{
public:
    void init();
    void play(const std::string& path);
    void pause();
    void resume();
    void stop();

    void addTrack(const char* path);
    void next();
    void prev();

    std::string getTitle();
    int getElapsed();
    int getTotal();

private:
    audio_pipeline_handle_t pipeline = nullptr;
    audio_element_handle_t sdreader = nullptr;
    audio_element_handle_t i2sout = nullptr;
    audio_element_handle_t mp3decoder = nullptr;
    audio_event_iface_handle_t evt = nullptr;

    std::vector<std::string> playlist;
    int index = 0; // Alterado para int para facilitar lógica de prev - debug

    bool playing = false;
    bool paused = false;
};
