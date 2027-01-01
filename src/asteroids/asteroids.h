#pragma once

#include <stdint.h>

inline void asteroids_set_output_function(int pin, int function)
{
    *(volatile uint32_t*)(0x8000060 + 4 * pin) = function;
}

void asteroids_init_video();
void asteroids_deinit_video();
void asteroids_set_video_buffer(const void* ptr);
void asteroids_console_init();
void asteroids_start_sound(const void* ptr, const void* end);
