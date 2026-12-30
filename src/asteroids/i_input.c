#include "i_input.h"

#include "i_timer.h"
#include "d_event.h"
#include "doomkeys.h"

#include <stdio.h>
#include <stdint.h>

static volatile const uint16_t* s_ctrl_state_ptr = NULL;
static uint16_t s_ctrl_state = 0;

typedef enum snes_button_s
{
    SNES_R = 1 << 0,
    SNES_L = 1 << 1,
    SNES_X = 1 << 2,
    SNES_A = 1 << 3,
    SNES_RIGHT = 1 << 4,
    SNES_LEFT = 1 << 5,
    SNES_DOWN = 1 << 6,
    SNES_UP = 1 << 7,
    SNES_START = 1 << 8,
    SNES_SELECT = 1 << 9,
    SNES_Y = 1 << 10,
    SNES_B = 1 << 11
} snes_button_t;

struct snes_mapping_s
{
    snes_button_t snes_button;
    char doom_key;
};

static const struct snes_mapping_s s_mapping[] = {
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


void I_InitInput()
{
    volatile uint8_t* gamepad = (volatile uint8_t*)0x80000C0;
    gamepad[0] = 1;

}

void I_GetEvent()
{
    if (s_ctrl_state_ptr == NULL)
    {
	volatile const uint8_t* gamepad = (volatile const uint8_t*)0x80000C0;
	if (gamepad[0x2])
	{
	    s_ctrl_state_ptr = (volatile const uint16_t*)(gamepad + 4);
            s_ctrl_state = *s_ctrl_state_ptr;
	}
	else if (gamepad[0x3])
	{
	    s_ctrl_state_ptr = (volatile const uint16_t*)(gamepad + 6);
            s_ctrl_state = *s_ctrl_state_ptr;
	}
	else
	{
	    return;
	}
    }

    uint16_t ctrl_state = *s_ctrl_state_ptr;
    uint16_t old_ctrl_state = s_ctrl_state;
    if (ctrl_state == old_ctrl_state)
    {
	return;
    }

    event_t event;
    event.data2 = 0;
    event.data3 = 0;
    event.data4 = 0;

    uint16_t mask = ctrl_state ^ old_ctrl_state;
    for (int i = 0; i != sizeof(s_mapping) / sizeof(s_mapping[0]); ++i)
    {
	if ((mask & s_mapping[i].snes_button) != 0)
	{
	    event.data1 = s_mapping[i].doom_key;

	    if ((old_ctrl_state & s_mapping[i].snes_button) == 0)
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

    s_ctrl_state = ctrl_state;
}
