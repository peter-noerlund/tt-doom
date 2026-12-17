#pragma once

#include <stdint.h>

void imp_play_audio(const uint8_t* ptr, const uint8_t* end);
void imp_stop_audio(void);
int imp_playing(void);
