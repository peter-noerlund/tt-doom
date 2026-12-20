//
// Copyright(C) 1993-1996 Id Software, Inc.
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
//      Timer functions.
//

#include "i_timer.h"
#include "doomtype.h"

#include <stddef.h>
#include <stdint.h>
#include <sys/time.h>
#include <unistd.h>

static uint64_t basetime = 0;

static uint64_t get_time_ms(void)
{
    struct timeval t;
    gettimeofday(&t, NULL);

    return (uint64_t)t.tv_sec * 1000 + t.tv_usec / 1000;
}

int I_GetTime (void)
{
    uint64_t t = get_time_ms() - basetime;
    return (t * TICRATE) / 1000;
}


void I_Sleep(int count)
{
    useconds_t usec = (useconds_t)count * 1000000 / TICRATE;
    usleep(usec);
}

void I_WaitVBL(int count)
{
    (void)count;
}


void I_InitTimer(void)
{
    basetime = get_time_ms();
}

