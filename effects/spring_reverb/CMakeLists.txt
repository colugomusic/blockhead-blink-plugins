cmake_minimum_required(VERSION 3.30)
project(blockhead-blink-plugins-effect-spring_reverb VERSION 0.5.1)

find_package(blink-plugin REQUIRED CONFIG)

list(APPEND SRC
  ./src/dsp.hpp
  ./src/model.h
  ./src/plugin.cpp
)

list(APPEND RES ./res/icon.png)
blink_plugin_add_effect("spring_reverb" "${SRC}" "${RES}")
target_include_directories(effect_spring_reverb PRIVATE ../..)
