/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connBitrate(struct a2dp_conn *c, unsigned short *out) __asm__("FUN_082054c0");

int a2dp_adaptBitrate(struct a2dp_conn *c) __asm__("FUN_082055b8");

int a2dp_adaptBitrate(struct a2dp_conn *c)
{
    int ret = 0;
    unsigned int r;
    int fill;
    int n;
    unsigned short step[1];

    if (c == 0)
        ret = 11;
    else if (c->isSink == 1) {
        if (c->encoder->rate == 0) {
            n = a2dp_connBitrate(c, &c->encoder->rate);
            if (n == 0)
                c->encoder->rate = c->encoder->maxRate;
            c->encoder->baseRate = c->encoder->rate;
        } else {
            fill = c->encoder->n3 * 100 / c->encoder->f20;
            if (fill <= 24)
                r = c->encoder->rate + 2;
            else if (fill <= 74)
                r = c->encoder->rate;
            else
                r = c->encoder->rate - 2;
            step[0] = c->encoder->baseRate / 100;
            n = step[0];
            if (r < 7900)
                r = 7900;
            else if (r > 48100)
                r = 48100;
            else if (r < (unsigned short)(c->encoder->baseRate - n))
                r = c->encoder->baseRate - n;
            else if (r > (unsigned short)(c->encoder->baseRate + n))
                r = c->encoder->baseRate + n;
            c->encoder->rate = r;
        }
    } else if (c->isSink == 0) {
        if (c->decoder->rate == 0) {
            if (a2dp_connBitrate(c, &c->decoder->rate) == 0)
                c->decoder->rate = c->decoder->maxRate;
        }
    } else
        ret = 1;
    return ret;
}
