/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "sbc.h"

struct a2dp_codecInfo {
    unsigned char type;
    unsigned char *cfg;
};

void a2dp_sbcSetup(struct sbc *s, struct a2dp_codecInfo *info) __asm__("FUN_08204e3c");

void a2dp_sbcSetup(struct sbc *s, struct a2dp_codecInfo *info)
{
    if (info->cfg[0] & 0x10)
        s->freq = 3;
    else if (info->cfg[0] & 0x20)
        s->freq = 2;
    else if (info->cfg[0] & 0x40)
        s->freq = 1;
    else if (info->cfg[0] & 0x80)
        s->freq = 0;
    s->channels = 2;
    if (info->cfg[0] & 1)
        s->mode = 3;
    else if (info->cfg[0] & 2)
        s->mode = 2;
    else if (info->cfg[0] & 4)
        s->mode = 1;
    else if (info->cfg[0] & 8) {
        s->channels = 1;
        s->mode = 0;
    }
    if (info->cfg[1] & 0x10)
        s->blocks = 16;
    else if (info->cfg[1] & 0x20)
        s->blocks = 12;
    else if (info->cfg[1] & 0x40)
        s->blocks = 8;
    else if (info->cfg[1] & 0x80)
        s->blocks = 4;
    if (info->cfg[1] & 4)
        s->subbands = 8;
    else if (info->cfg[1] & 8)
        s->subbands = 4;
    if (info->cfg[1] & 1)
        s->alloc = 0;
    else if (info->cfg[1] & 2)
        s->alloc = 1;
    s->bitpool = (info->cfg[2] + info->cfg[3]) / 2;
}
