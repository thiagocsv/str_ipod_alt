idf_component_register(
    SRCS "main.cpp"
         "src/tasks.cpp"
         "src/ui/Screen.cpp"
         "src/ui/UIManager.cpp"
         "src/AudioEngine.cpp"
         "src/Input.cpp"
         "src/Searcher.cpp"
         "src/SDCard.cpp"
         "src/LcdDriver.cpp"
         
    INCLUDE_DIRS "." "include" "include/ui"

    REQUIRES esp_peripherals
             audio_pipeline
             audio_sal
             sdmmc
             fatfs
             driver
             audio_stream
	     knob
)
