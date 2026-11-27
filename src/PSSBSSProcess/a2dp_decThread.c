/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_buf *a2dp_q1Get(struct a2dp_conn *c, int wait) __asm__("FUN_08206edc");
struct a2dp_buf *a2dp_q4Get(struct a2dp_conn *c, int wait) __asm__("FUN_08207958");
void a2dp_q0Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08206de4");
void a2dp_q5Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08207ab4");
int a2dp_resample(struct a2dp_conn *c, struct a2dp_buf *in, struct a2dp_buf *out) __asm__("FUN_082056fc");
void *StarRec_SRC_AddrOfMedFilterIIR2ParamSet(void) __asm__("FUN_08046f0c");
int StarRec_SRC_Write_open(void **h, struct a2dp_srcParams *p) __asm__("FUN_08046f28");
int StarRec_SRC_Write_close(void **h) __asm__("FUN_080489d8");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");

int a2dp_decThread(struct a2dp_conn *c) __asm__("FUN_08207efc");

int a2dp_decThread(struct a2dp_conn *c)
{
    int prefill = 1;
    struct a2dp_decoder *d = c->decoder;
    struct a2dp_buf *in;
    struct a2dp_buf *out;

    if (d->resample != 0) {
        d->srcParams[0].on = 1;
        d->srcParams[0].mode = 2;
        d->srcParams[0].filter = StarRec_SRC_AddrOfMedFilterIIR2ParamSet();
        d->srcParams[0].blockSize = 0x200;
        d->srcParams[0].maxSize = 0x400;
        d->srcParams[0].bufSize = 0x2000;
        d->srcParams[0].rateIn = d->rate;
        d->srcParams[0].rateOut = d->maxRate;
        if (StarRec_SRC_Write_open(&d->src[0], &d->srcParams[0]) != 0)
            return 0;
        if (d->channels > 1) {
            d->srcParams[1].on = 1;
            d->srcParams[1].mode = 2;
            d->srcParams[1].filter = StarRec_SRC_AddrOfMedFilterIIR2ParamSet();
            d->srcParams[1].blockSize = 0x200;
            d->srcParams[1].maxSize = 0x400;
            d->srcParams[1].rateIn = d->rate;
            d->srcParams[1].bufSize = 0x2000;
            d->srcParams[1].rateOut = d->maxRate;
            if (StarRec_SRC_Write_open(&d->src[1], &d->srcParams[1]) != 0) {
                StarRec_SRC_Write_close(&d->src[0]);
                return 0;
            }
        }
    }
    in = 0;
    out = 0;
    while (d->running != 0) {
        if (prefill == 1) {
            if (d->n1 >= d->f18 / 2) {
                prefill = 0;
                continue;
            }
            StarRec_PAL_msleep(50);
        } else {
            if (in == 0)
                in = a2dp_q1Get(c, 1);
            if (out == 0)
                out = a2dp_q4Get(c, 1);
            if (out != 0 && in != 0) {
                a2dp_resample(c, in, out);
                a2dp_q0Put(c, in);
                a2dp_q5Put(c, out);
                in = 0;
                out = 0;
            } else
                StarRec_PAL_msleep(10);
        }
    }
    if (d->resample != 0) {
        if (d->src[0] != 0)
            StarRec_SRC_Write_close(&d->src[0]);
        if (d->src[1] != 0)
            StarRec_SRC_Write_close(&d->src[1]);
    }
    return 0;
}
