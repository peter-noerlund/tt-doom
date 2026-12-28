#pragma once

#include <stdint.h>

inline void asteroids_set_output_function(int pin, int function)
{
    *(volatile uint32_t*)(0x8000060 + 4 * pin) = function;
}

void asteroids_init_video(const void* ptr);
void asteroids_deinit_video();
