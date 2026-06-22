#include "include/AudioEngine.hpp"
#include "include/AppConfig.hpp"
#include "fatfs_stream.h"
#include "i2s_stream.h"
#include "esp_log.h"

// Para ESP-IDF v5.x, o ADF gerencia a compatibilidade, mas os tipos de GPIO mudaram - debug
void AudioEngine::init()
{
    audio_pipeline_cfg_t pipeline_config = DEFAULT_AUDIO_PIPELINE_CONFIG();
    pipeline = audio_pipeline_init(&pipeline_config);
    mp3_decoder_cfg_t mp3_config = DEFAULT_MP3_DECODER_CONFIG();
    mp3_config.id3_parse_enable = true;
    mp3decoder = mp3_decoder_init(&mp3_config);
    // Configuração I2S compatível com ADF em ESP-IDF v5.x - debug
    i2s_stream_cfg_t i2s_config = I2S_STREAM_CFG_DEFAULT();
    i2s_config.type = AUDIO_STREAM_WRITER;

    // Na v5.x, o ADF usa estruturas internas que mapeiam para o novo driver - debug
    i2s_config.std_cfg.gpio_cfg.bclk = (gpio_num_t)PIN_I2S::BCK;
    i2s_config.std_cfg.gpio_cfg.ws   = (gpio_num_t)PIN_I2S::WS;
    i2s_config.std_cfg.gpio_cfg.dout = (gpio_num_t)PIN_I2S::IO;
    i2s_config.std_cfg.clk_cfg.sample_rate_hz = 44100;
    i2s_config.std_cfg.slot_cfg.slot_mode = I2S_SLOT_MODE_STEREO;
    i2s_config.std_cfg.slot_cfg.slot_mask = I2S_STD_SLOT_BOTH;
    i2sout = i2s_stream_init(&i2s_config);
    fatfs_stream_cfg_t fatfs_cfg = FATFS_STREAM_CFG_DEFAULT();
    fatfs_cfg.type = AUDIO_STREAM_READER;
    sdreader = fatfs_stream_init(&fatfs_cfg);
    audio_pipeline_register(pipeline, sdreader, "file");
    audio_pipeline_register(pipeline, mp3decoder, "mp3");
    audio_pipeline_register(pipeline, i2sout, "i2s");
    const char *link_tag[3] = {"file", "mp3", "i2s"};
    audio_pipeline_link(pipeline, &link_tag[0], 3);
    audio_event_iface_cfg_t evt_cfg = AUDIO_EVENT_IFACE_DEFAULT_CFG();
    evt = audio_event_iface_init(&evt_cfg);
    audio_pipeline_set_listener(pipeline, evt);
}

void AudioEngine::play(const std::string& path)
{
    if(playing) stop();
    audio_element_set_uri(sdreader, path.c_str());
    audio_pipeline_reset_ringbuffer(pipeline);
    audio_pipeline_reset_elements(pipeline);
    audio_pipeline_change_state(pipeline, AEL_STATE_INIT);
    audio_pipeline_run(pipeline);
    playing = true;
    paused = false;
}

void AudioEngine::pause()
{
    if(playing && !paused)
    {
        audio_pipeline_pause(pipeline);
        paused = true;
    }
}

void AudioEngine::resume()
{
    if(playing && paused)
    {
        audio_pipeline_resume(pipeline);
        paused = false;
    }
}

void AudioEngine::stop()
{
    if(!playing) return;
    audio_pipeline_stop(pipeline);
    audio_pipeline_wait_for_stop(pipeline);
    audio_pipeline_terminate(pipeline);
    playing = false;
}

std::string AudioEngine::getTitle()
{
    if(!mp3decoder) return "Unknown";
    const esp_id3_info_t *id3 = mp3_decoder_get_id3_info(mp3decoder);
    if (id3 && id3->title.data)
        //return std::string((char*)id3->title.data, id3->title.len);
        return std::string((char*)id3->title.data);

    return "Unknown";
}

void AudioEngine::addTrack(const char* path)
{
    playlist.push_back(path);
}

void AudioEngine::next()
{
    if(playlist.empty()) return;
    index = (index + 1) % playlist.size();
    play(playlist[index]);
}

void AudioEngine::prev()
{
    index = (index - 1 + playlist.size()) % playlist.size();
}

int AudioEngine::getElapsed()
{
    if(!playing || !mp3decoder) return 0;
    audio_element_info_t info = {};
    audio_element_getinfo(mp3decoder, &info);
    if(info.sample_rates > 0 && info.channels > 0)
        return (int)(info.byte_pos / (info.sample_rates * info.channels * 2));
    return 0;
}

int AudioEngine::getTotal()
{
        audio_element_info_t info = {};

        audio_element_getinfo(mp3decoder, &info);

        if (info.sample_rates == 0 || info.channels == 0)
            return 0;

        return (int)(info.total_bytes / (info.sample_rates * info.channels * 2));
}
