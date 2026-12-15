/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-strict-aliasing */
#include "gdm.h"

typedef struct {
    unsigned short *buf;
} gdmstr_t;

gdmstr_t *GdmRes_Alloc(void *res, unsigned int n) __asm__("FUN_080a8014");

int GDM_IntToString(struct Gdm *g, gdmstr_t **out, int value) __asm__("FUN_0804f354");

int GDM_IntToString(struct Gdm *g, gdmstr_t **out, int value)
{
    int len = 0;
    int sign;
    int v, t;
    int i;
    gdmstr_t *p;

    if (g == 0 || out == 0)
        return 7;
    sign = 1;
    if (value < 0) {
        sign = -1;
        len = 1;
    }
    v = value * sign;
    t = v;
    do {
        t /= 10;
        len++;
    } while (t != 0);
    p = GdmRes_Alloc(g->f0, len);
    if (p == 0)
        return 1;
    i = len - 1;
    t = v;
    do {
        p->buf[i] = (unsigned char)(t % 10) + '0';
        i--;
        t /= 10;
    } while (t != 0);
    if (sign == -1)
        p->buf[0] = '-';
    *out = p;
    return 0;
}
