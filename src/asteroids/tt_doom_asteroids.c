#include "d_main.h"
#include "m_argv.h"

#include "i_sound.h"

#include "asteroids.h"

#include <stdint.h>
#include <stdio.h>

uint8_t song[1024];

int main()
{
    asteroids_init_video();
    asteroids_console_init();

#ifdef TT_BENCHMARK
    char* argv[4] = {"tt-doom-asteroids", "-timedemo", TT_BENCHMARK_DEMO, NULL};
    myargc = 3;
    myargv = argv;
#else // TT_BENCHMARK
    myargc = 0;
    myargv = NULL;
#endif // TT_BENCHMARK

    D_DoomMain();

    return 0;
}
