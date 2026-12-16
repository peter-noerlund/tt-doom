#include "i_sound.h"

#include "w_wad.h"
#include "imp_tables.h"
#include "i_impsound.h"

#include <stddef.h>
#include <string.h>

#define SOUND_DEVICE_ADDR 0x02000008

int snd_musicdevice = SNDDEVICE_PCSPEAKER;

static int s_sound_counter = 0;

void I_SoundCallback(void)
{
    if (s_sound_counter != 7)
    {
	++s_sound_counter;
	return;
    }

    s_sound_counter = 0;
}

void I_InitSound(boolean use_sfx_prefix)
{
    (void)use_sfx_prefix;
}

void I_ShutdownSound(void)
{
}

int I_GetSfxLumpNum(sfxinfo_t* sfxinfo)
{
    char buffer[9];
    snprintf(buffer, sizeof(buffer), "dp%s", sfxinfo->name);
    return W_GetNumForName(buffer);
}

void I_UpdateSound(void)
{
}

void I_UpdateSoundParams(int channel, int vol, int sep)
{
    (void)channel;
    (void)vol;
    (void)sep;
}

int I_StartSound(sfxinfo_t* sfxinfo, int channel, int vol, int sep)
{
    (void)sfxinfo;
    (void)channel;
    (void)vol;
    (void)sep;
    return 0;
}

void I_StopSound(int channel)
{
    (void)channel;
}

boolean I_SoundIsPlaying(int channel)
{
    (void)channel;
    return 0;
}

void I_PrecacheSounds(sfxinfo_t* sounds, int num_sounds)
{
    (void)sounds;
    (void)num_sounds;
}

void I_InitMusic(void)
{
}

void I_ShutdownMusic(void)
{
}

void I_SetMusicVolume(int volume)
{
    (void)volume;
}

void I_PauseSong(void)
{
}

void I_ResumeSong(void)
{
}

void* I_RegisterSong(void* data, int len)
{
    (void)data;
    (void)len;
    return NULL;
}

void I_UnRegisterSong(void* handle)
{
    (void)handle;
}

void I_PlaySong(void* handle, boolean looping)
{
    (void)handle;
    (void)looping;
}

void I_StopSong(void)
{
}

boolean I_MusicIsPlaying(void)
{
    return 0;
}

void I_BindSoundVariables(void)
{
}
