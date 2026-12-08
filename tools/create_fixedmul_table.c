#include <stdlib.h>
#include <stdio.h>

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        fputs("Usage: create-fixedmul-table S-FILE BITS\n", stderr);
        return EXIT_FAILURE;
    }

    const char* s_filename = argv[1];
    int bit_count = atoi(argv[2]);

    FILE* file = fopen(s_filename, "w+");

    for (int i = 0; i < (1 << bit_count); ++i)
    {
        fprintf(file, "\n.Lmask%X: # ", i);
        for (int j = bit_count - 1; j >= 0; --j)
        {
            fputc((i & (1 << j)) == 0 ? '0' : '1', file);
        }
        fputc('\n', file);

        if (i == 0)
        {
            fprintf(file,
                "    beqz a2, .Lsign\n"
                "    .shift_mcand %i\n"
                "    j .Lloop\n", bit_count);
            continue;
        }

        int bits_left = bit_count;
        int val = i;
        while (bits_left > 0)
        {
            const char* function;
            int extra_bits = 0;
            if (val & 1)
            {
                val >>= 1;
                bits_left -= 1;
                extra_bits = 1;
                function = ".add_and_shift_mcand";
            }
            else
            {
                function = ".shift_mcand";
            }

            int zero_count = (val == 0 ? bits_left : __builtin_ctz(val));
            fprintf(file, "    %s %i\n", function, zero_count + extra_bits);

            val >>= zero_count;
            bits_left -= zero_count;
        }

        fprintf(file, "    j .Lloop\n");
    }

    fputs("\n.Ltable:\n", file);

    for (int i = 0; i != (1 << bit_count); ++i)
    {
        fprintf(file, "    .word .Lmask%X\n", i);
    }

    fclose(file);

    return EXIT_SUCCESS;
}
