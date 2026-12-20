#pragma once

#include <stdint.h>

uint32_t* imp_allocate_screen_buffer(void);
void imp_set_active_screen_buffer(uint32_t* screen_buffer);

void imp_play_audio(const uint8_t* ptr, const uint8_t* end);
void imp_stop_audio(void);
int imp_playing(void);
