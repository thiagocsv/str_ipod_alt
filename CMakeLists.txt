cmake_minimum_required(VERSION 3.16)

set(EXTRA_COMPONENT_DIRS $ENV{ADF_PATH}/components)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(ipod_esp32)
