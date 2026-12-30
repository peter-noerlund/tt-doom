#include "asteroids.h"

#include "asteroids_font.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192

#define CHAR_WIDTH 4
#define LINE_HEIGHT 6

#define COLUMN_COUNT (SCREEN_WIDTH / CHAR_WIDTH)
#define ROW_COUNT (SCREEN_HEIGHT / LINE_HEIGHT)

#define SCREEN_WIDTH_BYTES (SCREEN_WIDTH / 4)

#define SCREEN_SIZE_BYTES (SCREEN_WIDTH_BYTES * SCREEN_HEIGHT)

#define LINE_SIZE_BYTES (SCREEN_WIDTH_BYTES * LINE_HEIGHT)

static uint8_t* s_console_screen_buffer = NULL;
static int s_console_column = 0;
static int s_console_row = 0;

void asteroids_console_init()
{
    s_console_screen_buffer = (uint8_t*)calloc(SCREEN_WIDTH_BYTES * SCREEN_HEIGHT, 1);
}

static void asteroids_console_scroll()
{
    memcpy(s_console_screen_buffer, s_console_screen_buffer + LINE_SIZE_BYTES, SCREEN_SIZE_BYTES - LINE_SIZE_BYTES);
    memset(s_console_screen_buffer + (SCREEN_SIZE_BYTES - LINE_SIZE_BYTES), 0, LINE_SIZE_BYTES);
}

static int asteroids_console_putc(char c, FILE* file)
{
    (void)file;

    if ((c & 0x80) != 0)
    {
	return 0;
    }

    if (c == '\n')
    {
	s_console_row++;
	s_console_column = 0;
	if (s_console_row == ROW_COUNT)
	{
	    asteroids_console_scroll();
	    s_console_row = ROW_COUNT - 1;
	}
	return 0;
    }

    if (s_console_column == COLUMN_COUNT)
    {
	s_console_column = 0;
	s_console_row++;
	if (s_console_row == ROW_COUNT)
	{
	    asteroids_console_scroll();
	    s_console_row = ROW_COUNT - 1;
	}
    }

    uint8_t* console = s_console_screen_buffer + s_console_row * LINE_SIZE_BYTES + s_console_column;
    const uint8_t* glyph = g_asteroids_font[(unsigned char)c & 0x7F];
    for (int row = 0; row != LINE_HEIGHT; ++row)
    {
	console[row * SCREEN_WIDTH_BYTES] = glyph[row];
    }
    s_console_column++;

    asteroids_set_video_buffer(s_console_screen_buffer);

    return 0;
}

static int asteroids_console_getc(FILE* file)
{
    (void)file;
    return 0;
}

static FILE asteroids_console_stdin = FDEV_SETUP_STREAM(NULL, asteroids_console_getc, NULL, _FDEV_SETUP_READ);
static FILE asteroids_console_stdout = FDEV_SETUP_STREAM(asteroids_console_putc, NULL, NULL, _FDEV_SETUP_WRITE);

FILE* const stdin = &asteroids_console_stdin;
FILE* const stdout = &asteroids_console_stdout;
FILE* const stderr = &asteroids_console_stdout;

