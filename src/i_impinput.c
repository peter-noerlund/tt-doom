#include "i_input.h"

#include "d_event.h"
#include "doomkeys.h"

#include <stdint.h>

typedef enum snes_button_e
{
    SNES_B	    = 0x001,
    SNES_Y	    = 0x002,
    SNES_SELECT	    = 0x004,
    SNES_START	    = 0x008,
    SNES_UP	    = 0x010,
    SNES_DOWN	    = 0x020,
    SNES_LEFT	    = 0x040,
    SNES_RIGHT	    = 0x080,
    SNES_A	    = 0x100,
    SNES_X	    = 0x200,
    SNES_L	    = 0x400,
    SNES_R	    = 0x800
} snes_button_t;

#define NEXT_WEAPON 0x100

struct snes_mapping_s
{
    snes_button_t snes_button;
    char doom_key;
};

static const struct snes_mapping_s mapping[] = {
    {SNES_UP, KEY_UPARROW},
    {SNES_DOWN, KEY_DOWNARROW},
    {SNES_LEFT, KEY_LEFTARROW},
    {SNES_RIGHT, KEY_RIGHTARROW},
    {SNES_SELECT, KEY_ENTER},
    {SNES_A, KEY_USE},
    {SNES_B, KEY_RSHIFT},
    {SNES_X, KEY_NEXT_WEAPON},
    {SNES_Y, KEY_FIRE},
    {SNES_L, KEY_STRAFE_L},
    {SNES_R, KEY_STRAFE_R},
    {SNES_START, KEY_ESCAPE}
};

static uint32_t s_input_state;

void I_InitInput(void)
{
    volatile const uint32_t* input_device = (volatile const uint32_t*)0x02000004;
    s_input_state = *input_device;
}

void I_GetEvent(void)
{
    volatile const uint32_t* input_device = (volatile const uint32_t*)0x02000004;
    uint32_t input_state = *input_device;
    uint32_t old_input_state = s_input_state;

    if ((input_state & (SNES_UP | SNES_DOWN)) == (SNES_UP | SNES_DOWN))
    {
	input_state = 0;
    }

    if (input_state != old_input_state)
    {
	uint32_t mask = input_state ^ old_input_state;
	for (int i = 0; i != sizeof(mapping) / sizeof(mapping[0]); ++i)
	{
	    if ((mask & mapping[i].snes_button) != 0)
	    {
		event_t event;
		event.data1 = mapping[i].doom_key;
		event.data2 = 0;
		event.data3 = 0;
		event.data4 = 0;

		if ((old_input_state & mapping[i].snes_button) == 0)
		{
		    event.type = ev_keydown;
		}
		else
		{
		    event.type = ev_keyup;
		}

		D_PostEvent(&event);
	    }
	}
    }

    s_input_state = input_state;
}
