#include "i_video.h"

#include "imp_tables.h"
#include "i_input.h"
#include "tt_doom_imp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int usegamma = 0;

byte* I_VideoBuffer = NULL;

int usemouse = 0;
float mouse_acceleration = 2.0;
int mouse_threshold = 10;

boolean screenvisible = false;
boolean screensaver_mode = false;

static uint8_t s_colors[256];
static uint32_t* s_doom_screen_buffer = NULL;

void I_InitGraphics()
{
    I_VideoBuffer = (byte*)malloc(SCREENWIDTH * SCREENHEIGHT); // For DOOM to draw on

    s_doom_screen_buffer = imp_allocate_screen_buffer();
    screenvisible = true;

    I_InitInput();
}

void I_GraphicsCheckCommandLine()
{
}

void I_ShutdownGraphics()
{
    imp_set_active_screen_buffer(NULL);

    // TODO - Free screen buffer

    free(I_VideoBuffer);
}

void I_SetPalette(uint8_t* palette)
{
    const uint32_t* palette32 = (const uint32_t*)palette;
    uint32_t* colors32 = (uint32_t*)s_colors;

    #pragma GCC unroll 64
    for (int i = 0; i != 64; ++i)
    {
	uint32_t a = palette32[i * 3];      // rrrrrrrr bbbbbbbb gggggggg rrrrrrrr
	uint32_t b = palette32[i * 3 + 1];  // gggggggg rrrrrrrr bbbbbbbb gggggggg
	uint32_t c = palette32[i * 3 + 2];  // bbbbbbbb gggggggg rrrrrrrr bbbbbbbb

	// Divide each channel by two and add 16 (32 divided by two)
	a = ((a >> 1) & 0x7F7F7F7Fu) + 0x10101010u;
	b = ((b >> 1) & 0x7F7F7F7Fu) + 0x10101010u;
	c = ((c >> 1) & 0x7F7F7F7Fu) + 0x10101010u;

	// Isolate msb
	uint32_t a_msb = a & 0x80808080u;
	uint32_t b_msb = b & 0x80808080u;
	uint32_t c_msb = c & 0x80808080u;

	// Clamp to 127 if > 127
	a = (a & 0x7F7F7F7Fu) | (a_msb - (a_msb >> 7));
	b = (b & 0x7F7F7F7Fu) | (b_msb - (b_msb >> 7));
	c = (c & 0x7F7F7F7Fu) | (c_msb - (c_msb >> 7));

	// Convert to RGB222
	colors32[i] =
	    ((a & 0x00000060u) >> 1)  |  // -------- -------- -------- -rr----- -> -------- -------- -------- --rr----
	    ((a & 0x00006000u) >> 11) |  // -------- -------- -gg----- -------- -> -------- -------- -------- ----gg--
	    ((a & 0x00600000u) >> 21) |  // -------- -bb----- -------- -------- -> -------- -------- -------- ------bb
	    ((a & 0x60000000u) >> 17) |  // -rr----- -------- -------- -------- -> -------- -------- --rr---- --------
	    ((b & 0x00000060u) << 5)  |  // -------- -------- -------- -gg----- -> -------- -------- ----gg-- --------
	    ((b & 0x00006000u) >> 5)  |  // -------- -------- -bb----- -------- -> -------- -------- ------bb --------
	    ((b & 0x00600000u) >> 1)  |  // -------- -rr----- -------- -------- -> -------- --rr---- -------- --------
	    ((b & 0x60000000u) >> 11) |  // -gg----- -------- -------- -------- -> -------- ----gg-- -------- --------
	    ((c & 0x00000060u) << 11) |  // -------- -------- -------- -bb----- -> -------- ------bb -------- --------
	    ((c & 0x00006000u) << 15) |  // -------- -------- -rr----- -------- -> --rr---- -------- -------- --------
	    ((c & 0x00600000u) << 5)  |  // -------- -gg----- -------- -------- -> ----gg-- -------- -------- --------
	    ((c & 0x60000000u) >> 5);    // -bb----- -------- -------- -------- -> ------bb -------- -------- --------
    }
}

void I_FinishUpdate()
{
    const uint8_t* colors = s_colors;
    const uint8_t* chrominance_table = g_chrominance_table;
    const uint8_t (*chrominance_division_table)[8] = g_chrominance_division_table;
    const uint16_t *summable_table = g_summable_table;
    const uint8_t (*summable_division_table)[16] = g_summable_division_table;
    const uint8_t (*color_distance_table)[64] = g_color_distance_table;

    const byte* src = I_VideoBuffer;
    const byte* end = I_VideoBuffer + SCREENWIDTH * SCREENHEIGHT;
    uint32_t* dst = s_doom_screen_buffer;

    while (src != end)
    {
	uint8_t pixels[8];

	uint32_t c1 = 0;
	uint32_t c2 = 0;
	uint32_t chunk = 0;
	int slow = 0;
	for (int i = 0; i != 8; ++i)
	{
	    uint8_t c = colors[src[i]];
	    pixels[i] = c;
	    if (c == 0 || slow)
	    {
		continue;
	    }
	    else if (c == c1)
	    {
		chunk |= 1 << (i * 2);
	    }
	    else if (c == c2)
	    {
		chunk |= 2 << (i * 2);
	    }
	    else if (c1 == 0)
	    {
		c1 = c;
		chunk |= 1 << (i * 2);
	    }
	    else if (c2 == 0)
	    {
		c2 = c;
		chunk |= 2 << (i * 2);
	    }
	    else
	    {
		slow = 1;
	    }
	}
	src += 8;

	if (slow)
	{
	    uint8_t chrominances[8];
	    uint16_t total_chrominance = 0;
	    uint8_t chrominance_count = 0;

	    for (int i = 0; i != 8; ++i)
	    {
		uint8_t c = pixels[i];
		if (c == 0)
		{
		    chrominances[i] = 0;
		}
		else
		{
		    uint8_t chrominance = chrominance_table[c];
		    chrominances[i] = chrominance;
		    total_chrominance += chrominance;
		    chrominance_count++;
		}
	    }

	    uint8_t avg_chrominance = chrominance_count == 0 ? 0 : chrominance_division_table[total_chrominance][chrominance_count - 1];

	    uint16_t summable_color1 = 0;
	    uint16_t summable_color2 = 0;
	    uint16_t summable_color3 = 0;
	    uint8_t count1 = 0;
	    uint8_t count2 = 0;
	    uint8_t count3 = 0;
	    for (int dx = 0; dx != 8; ++dx)
	    {
		uint_fast8_t c = pixels[dx];
		if (c == 0)
		{
		    continue;
		}
		uint16_t summable_color = summable_table[c];
		if (chrominances[dx] < avg_chrominance)
		{
		    summable_color1 += summable_color;
		    count1++;
		}
		else
		{
		    summable_color2 += summable_color;
		    count2++;
		}
		summable_color3 += summable_color;
		count3 += 2;
	    }

	    uint8_t colors[4];
	    colors[0] = 0;
	    colors[1] = count1 == 0 ? 0 : summable_division_table[summable_color1][count1 - 1];
	    colors[2] = count2 == 0 ? 0 : summable_division_table[summable_color2][count2 - 1];
	    colors[3] = count3 == 0 ? 0 : summable_division_table[summable_color3][count3 - 1];

	    chunk = ((uint32_t)colors[2] << 24) | ((uint32_t)colors[1] << 16);
	    for (int dx = 0; dx != 8; ++dx)
	    {
		uint8_t p = pixels[dx];
		uint32_t c = 4;

		for (int i = 0; i != 4; ++i)
		{
		    if (colors[i] == p)
		    {
			c = i;
			break;
		    }
		}

		if (c == 4)
		{
		    c = 0;
		    uint8_t best_error = color_distance_table[0][p];
		    for (int i = 1; i != 4; ++i)
		    {
			uint8_t error = color_distance_table[colors[i]][p];
			if (error < best_error)
			{
			    c = i;
			    best_error = error;
			}
		    }
		}

		chunk |= c << (dx * 2);
	    }
	}
	else
	{
	    chunk |= (c2 << 24) | (c1 << 16);
	}

	*dst++ = chunk;
    }
    
    imp_set_active_screen_buffer(s_doom_screen_buffer);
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
