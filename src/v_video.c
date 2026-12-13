//
// Copyright(C) 1993-1996 Id Software, Inc.
// Copyright(C) 1993-2008 Raven Software
// Copyright(C) 2005-2014 Simon Howard
//
// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU General Public License
// as published by the Free Software Foundation; either version 2
// of the License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// DESCRIPTION:
//	Gamma correction LUT stuff.
//	Functions to draw patches (by post) directly to screen.
//	Functions to blit a block to the screen.
//

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "i_system.h"

#include "doomtype.h"

#include "deh_str.h"
#include "i_swap.h"
#include "i_video.h"
#include "m_bbox.h"
#include "m_misc.h"
#include "r_main.h"
#include "v_video.h"
#include "w_wad.h"
#include "z_zone.h"

#include "config.h"
#ifdef HAVE_LIBPNG
#include <png.h>
#endif

// TODO: There are separate RANGECHECK defines for different games, but this
// is common code. Fix this.
#define RANGECHECK

// The screen buffer that the v_video.c code draws to.

static byte *dest_screen = NULL;

int dirtybox[4]; 

//
// V_MarkRect 
// 
void V_MarkRect(int x, int y, int width, int height) 
{ 
    // If we are temporarily using an alternate screen, do not 
    // affect the update box.

    if (dest_screen == I_VideoBuffer)
    {
        M_AddToBox (dirtybox, x, y); 
        M_AddToBox (dirtybox, x + width-1, y + height-1); 
    }
} 
 

//
// V_CopyRect 
// Copy unscaled buffer into scaled buffer
// 
void V_CopyRect(int srcx, int srcy, byte *source,
                int width, int height,
                int destx, int desty)
{
    destx = g_vga_to_screen_x_int[destx];
    desty = g_vga_to_screen_y_int[desty];

    const byte* src = source + srcy * SCREENWIDTH_VGA + srcx;
    byte* dest = dest_screen + desty * SCREENWIDTH + destx;

    fixed_t f_x = (fixed_t)srcx << FRACBITS;
    fixed_t f_y = (fixed_t)srcy << FRACBITS;
    fixed_t f_width = (fixed_t)width << FRACBITS;
    fixed_t f_height = (fixed_t)height << FRACBITS;

    while (f_y < f_height)
    {
	const byte* pixel_src = &src[(f_y >> FRACBITS) * SCREENWIDTH_VGA];
	byte* pixel_dest = dest;
	for (fixed_t x = f_x; x < f_width; x += FRAC_INV_SCALE_X)
	{
	    *pixel_dest++ = pixel_src[x >> FRACBITS];
	}

	f_y += FRAC_INV_SCALE_Y;
	
	dest += SCREENWIDTH;
    }

    //V_MarkRect(destx, desty, width, height); 
}

//
// V_DrawPatch
// Masks a column based masked pic to the screen. 
//

void V_DrawPatch(int x, int y, patch_t *patch)
{
    y -= SHORT(patch->topoffset);
    x -= SHORT(patch->leftoffset);

#ifdef RANGECHECK
    if (x < 0
     || x + SHORT(patch->width) > SCREENWIDTH_VGA
     || y < 0
     || y + SHORT(patch->height) > SCREENHEIGHT_VGA)
    {
        I_Error("Bad V_DrawPatch x=%i y=%i patch.width=%i patch.height=%i topoffset=%i leftoffset=%i", x, y, patch->width, patch->height, patch->topoffset, patch->leftoffset);
    }
#endif

    V_MarkRect(x, y, SHORT(patch->width), SHORT(patch->height));

    fixed_t width = (fixed_t)patch->width << FRACBITS;

    int screen_x = g_vga_to_screen_x[x] >> FRACBITS;
    byte* dest = dest_screen + screen_x;

    for (fixed_t col = 0; col < width; col += FRAC_INV_SCALE_X)
    {
	const column_t* column = (const column_t*)((const byte*)patch + LONG(patch->columnofs[col >> FRACBITS]));

	while (column->topdelta != 0xFF)
	{
	    const byte* src = (const byte*)column + 3;
	    int screen_y = g_vga_to_screen_y_int[y + (int)column->topdelta];
	    byte* column_dest = dest + screen_y * SCREENWIDTH;
	    fixed_t max_column_y = (fixed_t)column->length << FRACBITS;

	    for (fixed_t column_y = 0; column_y < max_column_y; column_y += FRAC_INV_SCALE_Y)
	    {
		*column_dest = src[column_y >> FRACBITS];
		column_dest += SCREENWIDTH;

		screen_y++;
	    }

	    column = (const column_t*)((const byte*)column + 4 + column->length);
	}

	dest++;
	screen_x++;
    }
}

void V_DrawPatchVGA(int x, int y, const patch_t* patch)
{
    x -= patch->leftoffset;
    y -= patch->topoffset;

    int width = patch->width;

    byte* dest_top = dest_screen + y * SCREENWIDTH_VGA + x;
    for (int col = 0; col != width; col++)
    {
	const column_t* column = (const column_t*)((const byte*)patch + patch->columnofs[col]);

	while (column->topdelta != 0xFF)
	{
	    const byte* src = (const byte*)column + 3;
	    byte* dest = dest_top + column->topdelta * SCREENWIDTH_VGA;
	    int count = column->length;

	    while (count--)
	    {
		*dest = *src++;
		dest += SCREENWIDTH_VGA;
	    }

	    column = (const column_t*)((const byte*)column + column->length + 4);
	}

	dest_top++;
    }
}

//
// V_DrawPatchFlipped
// Masks a column based masked pic to the screen.
// Flips horizontally, e.g. to mirror face.
//

void V_DrawPatchFlipped(int x, int y, patch_t *patch)
{
    // TODO

    int count;
    int col; 
    column_t *column; 
    byte *desttop;
    byte *dest;
    byte *source; 
    int w; 
 
    y -= SHORT(patch->topoffset); 
    x -= SHORT(patch->leftoffset); 

#ifdef RANGECHECK 
    if (x < 0
     || x + SHORT(patch->width) > SCREENWIDTH
     || y < 0
     || y + SHORT(patch->height) > SCREENHEIGHT)
    {
        I_Error("Bad V_DrawPatchFlipped");
    }
#endif

    V_MarkRect (x, y, SHORT(patch->width), SHORT(patch->height));

    col = 0;
    desttop = dest_screen + y * SCREENWIDTH + x;

    w = SHORT(patch->width);

    for ( ; col<w ; x++, col++, desttop++)
    {
        column = (column_t *)((byte *)patch + LONG(patch->columnofs[w-1-col]));

        // step through the posts in a column
        while (column->topdelta != 0xff )
        {
            source = (byte *)column + 3;
            dest = desttop + column->topdelta*SCREENWIDTH;
            count = column->length;

            while (count--)
            {
                *dest = *source++;
                dest += SCREENWIDTH;
            }
            column = (column_t *)((byte *)column + column->length + 4);
        }
    }
}



//
// V_DrawPatchDirect
// Draws directly to the screen on the pc. 
//

void V_DrawPatchDirect(int x, int y, patch_t *patch)
{
    V_DrawPatch(x, y, patch); 
} 

//
// V_DrawBlock
// Draw a linear block of pixels into the view buffer.
//

void V_DrawBlock(int x, int y, int width, int height, byte *src) 
{ 
    byte *dest; 
 
#ifdef RANGECHECK 
    if (x < 0
     || x + width >SCREENWIDTH
     || y < 0
     || y + height > SCREENHEIGHT)
    {
	I_Error ("Bad V_DrawBlock");
    }
#endif 
 
    V_MarkRect (x, y, width, height); 
 
    dest = dest_screen + y * SCREENWIDTH + x; 

    while (height--) 
    { 
	memcpy (dest, src, width); 
	src += width; 
	dest += SCREENWIDTH; 
    } 
} 

//
// V_Init
// 
void V_Init (void) 
{ 
    // no-op!
    // There used to be separate screens that could be drawn to; these are
    // now handled in the upper layers.
}

// Set the buffer that the code draws to.

void V_UseBuffer(byte *buffer)
{
    dest_screen = buffer;
}

// Restore screen buffer to the i_video screen buffer.

void V_RestoreBuffer(void)
{
    dest_screen = I_VideoBuffer;
}

void V_ScreenShot(char *format)
{
}


