/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

extern const u8 WideText_map[256][3][4] __asm__("d_081617e8");

int WideText_CompareMapped(const unsigned int *a, const unsigned int *b, int mode) __asm__("FUN_080d3198");

int WideText_CompareMapped(const unsigned int *a, const unsigned int *b, int mode)
{
    const unsigned int *p = a;
    u8 empty = 0;
    unsigned int code;
    unsigned int d;
    unsigned int c;
    const unsigned int *q = b;
    const u8 *t = &empty;
    const u8 *s = &empty;

    do {
        c = *s++;
        while (*a != 0 && c == 0) {
            c = code = *a++;
            s = &empty;
            if (code < 256) {
                s = WideText_map[code][mode];
                c = *s++;
            }
        }
        d = *t++;
        while (*b != 0 && d == 0) {
            d = code = *b++;
            t = &empty;
            if (code < 256) {
                t = WideText_map[code][mode];
                d = *t++;
            }
        }
    } while (c == d && c != 0);
    if (c > d)
        return 1;
    if (c < d)
        return -1;
    return WideText_Compare(p, q);
}
