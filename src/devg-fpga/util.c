#include <stdarg.h>
#include <stdio.h>
#include "fpga.h"

#define FORMAT_RGB565 0x10000003
#define FORMAT_RGB888 0x18000004

unsigned color_real_to_packed(unsigned format, float red, float green, float blue, float alpha)
{
    unsigned r, g, b, color;

    switch (format) {
    case FORMAT_ARGB1555:
        r = (unsigned)(red * 31.0f) << 10;
        g = (unsigned)(green * 31.0f) << 5;
        b = blue * 31.0f;
        color = r | g | b;
        if ((int)alpha == 1)
            color |= 0x8000;
        return color;
    case FORMAT_RGB565:
        return (unsigned)(red * 31.0f) << 11 | (unsigned)(green * 63.0f) << 5 | (unsigned)(blue * 31.0f);
    case FORMAT_RGB888:
        return (unsigned)(red * 255.0f) << 16 | (unsigned)(green * 255.0f) << 8 | (unsigned)(blue * 255.0f);
    case FORMAT_ARGB8888:
        return (unsigned)(alpha * 255.0f) << 24 | (unsigned)(red * 255.0f) << 16 | (unsigned)(green * 255.0f) << 8
            | (unsigned)(blue * 255.0f);
    default:
        return 0;
    }
}

int clamp(int value, int min, int max)
{
    if (value < min)
        return min;
    if (value > max)
        return max;
    return value;
}

void matmul(float *out, const float *a, const float *b)
{
    int i;

    for (i = 0; i < 4; i++) {
        float a0 = a[0];
        float a1 = a[4];
        float a2 = a[8];
        float a3 = a[12];

        out[0] = b[0] * a0 + b[1] * a1 + b[2] * a2 + b[3] * a3;
        out[4] = b[4] * a0 + b[5] * a1 + b[6] * a2 + b[7] * a3;
        out[8] = b[8] * a0 + b[9] * a1 + b[10] * a2 + b[11] * a3;
        out[12] = b[12] * a0 + b[13] * a1 + b[14] * a2 + b[15] * a3;
        a++;
        out++;
    }
}

void fpga_printf(fpga_t *fpga, int level, const char *format, ...)
{
    static char buffer[256];
    va_list args;

    if (fpga->verbose < level)
        return;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    disp_printf(fpga->adapter, "devg-fpga: %s", buffer);
    va_end(args);
}
