/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

int sbc_cfgValid(struct sbc *s) __asm__("FUN_08215408");
unsigned short sbc_frameLen(struct sbc *s) __asm__("FUN_0821546c");

unsigned short sbc_frameLen(struct sbc *s)
{
    unsigned short len = 0;
    unsigned int bits = 0;
    unsigned int join = 0;

    if (s->mode == 0)
        s->channels = 1;
    else
        s->channels = 2;
    if (!sbc_cfgValid(s))
        goto out;
    switch (s->mode) {
    case 0:
    case 1:
        bits = s->blocks * s->channels * s->bitpool;
        break;
    case 3:
        join = 1;
    case 2:
        bits = join * s->subbands + s->blocks * s->bitpool;
        break;
    }
    len = 4 + (unsigned int)(s->subbands * s->channels) / 2 + bits / 8;
    if (bits % 8)
        len++;
out:
    return len;
}
