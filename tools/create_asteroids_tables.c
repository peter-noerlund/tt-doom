#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void write_audio_table(FILE* file, const char* name)
{
    fprintf(file, "const uint16_t %s[128] = {\n", name);

    fputs("    0x0000, // disabled\n", file);

    double f = (double)TT_FREQUENCY * 1000000.0 / 64.0;

    double key = 33.0;
    for (int i = 1; i != 128; ++i)
    {
        double freq = pow(2.0, (key - 49) / 12.0) * 440.0;
        double sample_count = f / freq;
        double exp = floor(log2(sample_count) - 8);
        uint16_t period_f = 0;
        if (exp <= -1.0)
        {
            fprintf(file, "    0x0000%c // %.1f Hz (N/A)\n", i == 127 ? ' ' : ',', freq);
        }
        else
        {
            double mantissa = sample_count / pow(2.0, exp - 2.0) - 1024.0;

            period_f = ((int)exp << 10) | (int)mantissa;

            sample_count = pow(2.0, (double)((period_f >> 10) & 0x07) - 2.0) * (1024.0 + (double)(period_f & 0x3FF));
            freq = f / sample_count;

            fprintf(file, "    0x%04hX%c // %.1f Hz / %.0f samples\n", period_f, i == 127 ? ' ' : ',', freq, sample_count);
        }

        key += 0.5;
    }

    fputs("};\n", file);
}

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        fputs("Usage: create-asteroids-tables C-FILE H-FILE\n", stderr);
        return EXIT_FAILURE;
    }

    const char* c_filename = argv[1];
    const char* h_filename = argv[2];

    FILE* file = fopen(h_filename, "w+");
    if (file == NULL)
    {
        fprintf(stderr, "Error creating file %s: %s\n", h_filename, strerror(errno));
        return EXIT_FAILURE;
    }
    fputs(
        "#pragma once\n"
        "\n"
        "#include <stdint.h>\n"
        "\n"
        "extern const uint16_t g_audio_table[128]; // PWL synth periods for PC speaker sound\n",
        file);
    fclose(file);

    file = fopen(c_filename, "w+");
    if (file == NULL)
    {
        fprintf(stderr, "Error creating file %s: %s\n", c_filename, strerror(errno));
        return EXIT_FAILURE;
    }
    fputs(
        "#include <stdint.h>\n"
        "\n", file);

    write_audio_table(file, "g_audio_table");
    fclose(file);

    return EXIT_SUCCESS;
}
