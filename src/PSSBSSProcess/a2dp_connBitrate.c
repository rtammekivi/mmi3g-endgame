/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connBitrate(struct a2dp_conn *c, unsigned short *out) __asm__("FUN_082054c0");

int a2dp_connBitrate(struct a2dp_conn *c, unsigned short *out)
{
    int ret = 1;
    unsigned int best = 0;
    unsigned int min = 0xffff;
    int i;

    if (c == 0)
        ret = 0;
    else if (out == 0)
        ret = 0;
    else if (c->isSink == 1) {
        if (c->encoder == 0)
            ret = 0;
        else if (c->encoder->rates[0] == 0)
            ret = 0;
        else {
            for (i = 0; i <= 9; i++) {
                if (c->encoder->rates[i] > best && c->encoder->rates[i] <= c->encoder->maxRate)
                    best = c->encoder->rates[i];
                if (c->encoder->rates[i] < min && c->encoder->rates[i] != 0)
                    min = c->encoder->rates[i];
            }
            if (best == 0)
                *out = min;
            else
                *out = best;
        }
    } else if (c->isSink == 0) {
        if (c->decoder == 0)
            ret = 0;
        else if (c->decoder->rates[0] == 0)
            ret = 0;
        else {
            for (i = 0; i <= 9; i++) {
                if (c->decoder->rates[i] > best && c->decoder->rates[i] <= c->decoder->maxRate)
                    best = c->decoder->rates[i];
                if (c->decoder->rates[i] < min && c->decoder->rates[i] != 0)
                    min = c->decoder->rates[i];
            }
            if (best == 0)
                *out = min;
            else
                *out = best;
        }
    } else
        ret = 0;
    return ret;
}
