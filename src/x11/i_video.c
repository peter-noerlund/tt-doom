// Emacs style mode select   -*- C++ -*- 
//-----------------------------------------------------------------------------
//
// $Id:$
//
// Copyright (C) 1993-1996 by id Software, Inc.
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
// $Log:$
//
// DESCRIPTION:
//	DOOM graphics stuff for X11, UNIX.
//
//-----------------------------------------------------------------------------

#include "config.h"
#include "v_video.h"
#include "m_argv.h"
#include "d_event.h"
#include "d_main.h"
#include "i_video.h"
#include "i_system.h"
#include "z_zone.h"

#include "tables.h"
#include "doomkeys.h"

#include <ctype.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/types.h>
#include <X11/keysym.h>
#include <X11/Xatom.h>
#include <X11/XKBlib.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>


byte *I_VideoBuffer = NULL;
boolean screensaver_mode = 0;
boolean screenvisible = 1;
int usegamma = 0;

static uint32_t s_colors[256];
static uint32_t* s_screen_buffer = NULL;
static Display *s_display = NULL;
static Window s_window = 0;
static int s_screen = 0;
static GC s_Gc = 0;
static XImage *s_image = NULL;


#define SCALE_Y (768 / SCREENHEIGHT)
#define SCALE_X (1024 / SCREENWIDTH)


void I_InitGraphics (void)
{
    I_VideoBuffer = (byte*)malloc(SCREENWIDTH * SCREENHEIGHT);

    s_screen_buffer = (uint32_t*)calloc(1024 * 768, 4);

    s_display = XOpenDisplay(NULL);

    s_screen = DefaultScreen(s_display);

    int blackColor = BlackPixel(s_display, s_screen);
    int whiteColor = WhitePixel(s_display, s_screen);

    XSetWindowAttributes attr;
    memset(&attr, 0, sizeof(XSetWindowAttributes));
    attr.event_mask = ExposureMask | KeyPressMask;
    attr.background_pixel = BlackPixel(s_display, s_screen);

    int depth = DefaultDepth(s_display, s_screen);

    s_window = XCreateSimpleWindow(s_display, DefaultRootWindow(s_display), 0, 0, 1024, 768, 0, blackColor, blackColor);

    XSelectInput(s_display, s_window, StructureNotifyMask | KeyPressMask | KeyReleaseMask);

    XMapWindow(s_display, s_window);

    s_Gc = XCreateGC(s_display, s_window, 0, NULL);

    XSetForeground(s_display, s_Gc, whiteColor);

    XkbSetDetectableAutoRepeat(s_display, 1, 0);

    // Wait for the MapNotify event

    while(1)
    {
        XEvent e;
        XNextEvent(s_display, &e);
        if (e.type == MapNotify)
        {
            break;
        }
    }

    s_image = XCreateImage(s_display, DefaultVisual(s_display, s_screen), depth, ZPixmap, 0, (char *)s_screen_buffer, 1024, 768, 32, 0);
}

void I_ShutdownGraphics (void)
{
    free(I_VideoBuffer);
    free(s_screen_buffer);
}

void I_StartFrame (void)
{

}

void I_StartTic (void)
{
    if (s_display == NULL)
    {
	return;
    }

    while (XPending(s_display) > 0)
    {
	XEvent x_event;
	XNextEvent(s_display, &x_event);
	if (x_event.type == KeyPress || x_event.type == KeyRelease)
	{
	    event_t d_event;
	    d_event.type = x_event.type == KeyPress ? ev_keydown : ev_keyup;
	    d_event.data2 = 0;
	    d_event.data3 = 0;
	    d_event.data4 = 0;

	    KeySym sym = XkbKeycodeToKeysym(s_display, x_event.xkey.keycode, 0, 0);
	    int valid = 1;
	    switch (sym)
	    {
		case XK_Return:
		    d_event.data1 = KEY_ENTER;
		    break;

		case XK_Escape:
		    d_event.data1 = KEY_ESCAPE;
		    break;

		case XK_Left:
		    d_event.data1 = KEY_LEFTARROW;
		    break;

		case XK_Right:
		    d_event.data1 = KEY_RIGHTARROW;
		    break;

		case XK_Up:
		case XK_W:
		case XK_w:
		    d_event.data1 = KEY_UPARROW;
		    break;

		case XK_Down:
		case XK_S:
		case XK_s:
		    d_event.data1 = KEY_DOWNARROW;
		    break;

		case XK_A:
		case XK_a:
		    d_event.data1 = KEY_STRAFE_L;
		    break;

		case XK_D:
		case XK_d:
		    d_event.data1 = KEY_STRAFE_R;
		    break;

		case XK_Control_L:
		case XK_Control_R:
		    d_event.data1 = KEY_FIRE;
		    break;

		case XK_space:
		    d_event.data1 = KEY_USE;
		    break;

		case XK_Shift_L:
		case XK_Shift_R:
		    d_event.data1 = KEY_RSHIFT;
		    break;

		default:
		    valid = 0;
		    break;
	    }

	    if (valid)
	    {
		D_PostEvent(&d_event);
	    }
	}
    }
}

void I_UpdateNoBlit (void)
{
}

void I_FinishUpdate (void)
{
    const byte* src = I_VideoBuffer;
    uint32_t* dst = s_screen_buffer;

    for (int y = 0; y != SCREENHEIGHT; ++y)
    {
	for (int x = 0; x != SCREENWIDTH; ++x)
	{
	    uint32_t color = s_colors[*src++];
	    uint32_t* line_dst = dst;
	    for (int dy = 0; dy != SCALE_Y; ++dy)
	    {
		for (int dx = 0; dx != SCALE_X; ++dx)
		{
		    line_dst[dx] = color;
		}
		line_dst += 1024;
	    }
	    dst += SCALE_X;
	}

	dst += (SCALE_Y - 1) * 1024;
    }

    XPutImage(s_display, s_window, s_Gc, s_image, 0, 0, 0, 0, 1024, 768);
}

//
// I_ReadScreen
//
void I_ReadScreen (byte* scr)
{
    memcpy (scr, I_VideoBuffer, SCREENWIDTH * SCREENHEIGHT);
}

void I_SetPalette (byte* palette)
{
    for (int i = 0; i != 256; ++i )
    {
	s_colors[i] = 
	    ((uint32_t)palette[0] << 16) |
	    ((uint32_t)palette[1] << 8) |
	    ((uint32_t)palette[2]);
	palette += 3;
    }
}

// Given an RGB value, find the closest matching palette index.

int I_GetPaletteIndex (int r, int g, int b)
{
    (void)r;
    (void)g;
    (void)b;
    return 0;
}

void I_BeginRead (void)
{
}

void I_EndRead (void)
{
}

void I_SetWindowTitle (char *title)
{
}

void I_GraphicsCheckCommandLine (void)
{
}

void I_SetGrabMouseCallback (grabmouse_callback_t func)
{
    (void)func;
}

void I_EnableLoadingDisk(void)
{
}

void I_BindVideoVariables (void)
{
}

void I_DisplayFPSDots (boolean dots_on)
{
    (void)dots_on;
}

void I_CheckIsScreensaver (void)
{
}
