#include "i_video.h"

#include "i_input.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int usegamma = 0;

byte* I_VideoBuffer = NULL;

int usemouse = 0;
float mouse_acceleration = 2.0;
int mouse_threshold = 10;

boolean screenvisible = false;
boolean screensaver_mode = false;

static uint32_t* s_doom_screen_buffer = NULL;

void I_InitGraphics()
{
    // TODO
    I_VideoBuffer = (byte*)malloc(SCREENWIDTH * SCREENHEIGHT);

    I_InitInput();
}

void I_GraphicsCheckCommandLine()
{
}

void I_ShutdownGraphics()
{
    // TODO
    free(I_VideoBuffer);
}

void I_SetPalette(uint8_t* palette)
{
    // TODO
    (void)palette;
}

void I_FinishUpdate()
{
    // TODO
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
