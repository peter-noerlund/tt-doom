#include "d_main.h"
#include "font_imp.h"
#include "m_argv.h"

#include <stdint.h>
#include <stdio.h>

static void set_output_function(int pin, int function)
{
    *(volatile uint32_t*)(0x8000060 + 4 * pin) = function;
}

static void uart_init(void)
{
    set_output_function(5, 2);
    set_output_function(1, 1);
}

static int uart_putc(char c, FILE* file)
{
    (void)file;
    const volatile uint32_t* uart_tx_busy = (const volatile uint32_t*)0x8000084;
    while ((uart_tx_busy[0] & 0x1) != 0);

    *(volatile uint32_t*)0x8000080 = (uint32_t)c;

    return 0;
}

static FILE uart_stdout = FDEV_SETUP_STREAM(uart_putc, NULL, NULL, _FDEV_SETUP_WRITE);

FILE* const stdout = &uart_stdout;
FILE* const stderr = &uart_stdout;

int main()
{
    uart_init();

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
