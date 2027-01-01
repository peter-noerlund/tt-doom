#include "i_sound.h"

#include "asteroids.h"
#include "asteroids_tables.h"
#include "w_wad.h"
#include "z_zone.h"


#include <stddef.h>
#include <stdio.h>
#include <string.h>

int snd_musicdevice = SNDDEVICE_PCSPEAKER;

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
    (void)channel;
    (void)vol;
    (void)sep;

    if (I_SoundIsPlaying(channel))
    {
	return -1;
    }

    int lumpnum = sfxinfo->lumpnum;
    const byte* data = W_CacheLumpNum(lumpnum, PU_STATIC);
    unsigned int lumplen = W_LumpLength(lumpnum);

    if (lumplen < 4 || data[0] != 0 || data[1] != 0)
    {
	return -1;
    }

    unsigned int sample_count = (unsigned int)data[2] | ((unsigned int)data[3] << 8);
    if (lumplen < 4 + sample_count)
    {
	return -1;
    }

    const uint8_t* audio_ptr = (const uint8_t*)data + 4;
    const uint8_t* audio_end = audio_ptr + sample_count;

    asteroids_start_sound(audio_ptr, audio_end);
    return channel;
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
    return false;
}

void I_BindSoundVariables(void)
{
}
