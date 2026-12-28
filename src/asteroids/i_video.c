#include "i_video.h"

#include "asteroids.h"
#include "i_input.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int usegamma = 0;

byte* I_VideoBuffer = NULL;

int usemouse = 0;
float mouse_acceleration = 2.0;
int mouse_threshold = 10;

boolean screenvisible = true;
boolean screensaver_mode = false;

static uint32_t* s_screen_buffer = NULL;
static uint8_t s_colors[256];

void I_InitGraphics()
{
    I_VideoBuffer = (byte*)malloc(SCREENWIDTH * SCREENHEIGHT);
    s_screen_buffer = (uint32_t*)malloc(SCREENWIDTH * SCREENHEIGHT / 4);
    
    asteroids_init_video(s_screen_buffer);

    I_InitInput();
}

void I_GraphicsCheckCommandLine()
{
}

void I_ShutdownGraphics()
{
    asteroids_deinit_video();

    free(I_VideoBuffer);
    free(s_screen_buffer);
}

void I_SetPalette(uint8_t* palette)
{
    uint8_t* colors = s_colors;

    for (int i = 0; i != 256; ++i)
    {
	uint32_t r = palette[i * 3];
	uint32_t g = palette[i * 3 + 1];
	uint32_t b = palette[i * 3 + 2];
	uint32_t c = (r + r + r + r / 2 + g * 8 + g * 4 - g / 2 + b) / 16 + 32;
	if (c > 255)
	{
	    c = 255;
	}
	c /= 64;

	colors[i] = c;
    }
}

void I_FinishUpdate()
{
    const byte* src = I_VideoBuffer;
    const uint8_t* colors = s_colors;
    uint32_t* dst = s_screen_buffer;
    for (int y = 0; y != SCREENHEIGHT; ++y)
    {
	for (int x = 0; x < SCREENWIDTH; x += 16)
	{
	    uint32_t val = 0;

	    #pragma GCC unroll 16
	    for (int dx = 0; dx != 16; ++dx)
	    {
		val |= (uint32_t)colors[src[dx]] << (dx * 2);
	    }

	    *dst++ = val;
	    src += 16;
	}
    }

    puts("I_FinishUpdate()");
}

int I_GetPaletteIndex(int r, int g, int b)
{
    (void)r;
    (void)g;
    (void)b;
    // Only used for mouse
    return 0;
}

void I_UpdateNoBlit()
{
}

void I_ReadScreen(byte* scr)
{
    memcpy(scr, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT);
}

void I_BeginRead()
{
}

void I_SetWindowTitle(char* title)
{
    (void)title;
}

void I_CheckIsScreensaver()
{
}

void I_SetGrabMouseCallback(grabmouse_callback_t func)
{
    (void)func;
}

void I_InitWindowTitle()
{
}

void I_InitWindowIcon()
{
}

void I_StartFrame()
{
    puts("I_StartFrame()");
}

void I_StartTic()
{
    I_GetEvent();
}

void I_EnableLoadingDisk()
{
}

void I_EndRead()
{
}

void I_BindVideoVariables()
{
}

void I_DisplayFPSDots(boolean dots_on)
{
    (void)dots_on;
}
