/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_buf *a2dp_q3Get(struct a2dp_conn *c, int wait) __asm__("FUN_082073e0");
struct a2dp_buf *a2dp_q4Get(struct a2dp_conn *c, int wait) __asm__("FUN_08207958");
void a2dp_q2Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082072e8");
void a2dp_q4Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08207030");
void a2dp_q5Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08207ab4");
void a2dp_q5Recycle(void *c, void *on) __asm__("FUN_0820726c");
void a2dp_q5RecycleWait(void *c, void *on) __asm__("FUN_082072ac");
int a2dp_rateAdjust(struct a2dp_conn *c) __asm__("FUN_082055b8");
int a2dp_resample(struct a2dp_conn *c, struct a2dp_buf *in, struct a2dp_buf *out) __asm__("FUN_082056fc");
int MediaRm_RingPush(void *r, void *data, unsigned int len, void (*cb)(void *arg, void *data), void *arg) __asm__("FUN_0822f8b4");
int StarRec_PAL_AudioOut_Write(void *h, void *data, unsigned int n, void (*cb)(void *arg, void *data), void *arg) __asm__("FUN_08048dc8");
void *StarRec_SRC_AddrOfMedFilterIIR2ParamSet(void) __asm__("FUN_08046f0c");
int StarRec_SRC_Write_open(void **h, struct a2dp_srcParams *p) __asm__("FUN_08046f28");
int StarRec_SRC_Write_close(void **h) __asm__("FUN_080489d8");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");

void a2dp_dbg_stack(void *ring, int kind, unsigned int n);

int a2dp_playThread(struct a2dp_conn *c) __asm__("FUN_08207ba4");

int a2dp_playThread(struct a2dp_conn *c)
{
    int prefill = 1;
    struct a2dp_encoder *e = c->encoder;
    struct a2dp_buf *in;
    struct a2dp_buf *out;
    int fail;
    unsigned int len;

    if (e->resample != 0) {
        a2dp_rateAdjust(c);
        e->srcParams[0].on = 1;
        e->srcParams[0].mode = 2;
        e->srcParams[0].filter = StarRec_SRC_AddrOfMedFilterIIR2ParamSet();
        e->srcParams[0].blockSize = 0x200;
        e->srcParams[0].maxSize = 0x400;
        e->srcParams[0].bufSize = 0x2000;
        e->srcParams[0].rateIn = e->maxRate;
        e->srcParams[0].rateOut = e->rate;
        if (StarRec_SRC_Write_open(&e->src[0], &e->srcParams[0]) != 0)
            return 0;
        if (e->channels > 1) {
            e->srcParams[1].on = 1;
            e->srcParams[1].mode = 2;
            e->srcParams[1].filter = StarRec_SRC_AddrOfMedFilterIIR2ParamSet();
            e->srcParams[1].blockSize = 0x200;
            e->srcParams[1].maxSize = 0x400;
            e->srcParams[1].bufSize = 0x2000;
            e->srcParams[1].rateIn = e->maxRate;
            e->srcParams[1].rateOut = e->rate;
            if (StarRec_SRC_Write_open(&e->src[1], &e->srcParams[1]) != 0) {
                StarRec_SRC_Write_close(&e->src[0]);
                return 0;
            }
        }
    }
    while (c->encoder->running != 0) {
        if (prefill == 1) {
            if (e->n3 >= e->f20 / 2) {
                prefill = 0;
                continue;
            }
            StarRec_PAL_msleep(50);
        } else {
            in = a2dp_q3Get(c, 1);
            out = a2dp_q4Get(c, 1);
            if (out != 0 && in != 0) {
                if (a2dp_resample(c, in, out) != 0) {
                    a2dp_q2Put(c, in);
                    a2dp_q4Put(c, out);
                    continue;
                }
                fail = 0;
                if (c->encoder->running == 1) {
                    if (c->encoder->outMode == 0) {
                        len = out->len >> 1;
                        if (StarRec_PAL_AudioOut_Write(c->encoder->audioOut, out->data, len, a2dp_q5RecycleWait, c) != 0)
                            fail = 1;
                    } else if (c->encoder->outMode == 1) {
                        len = out->len;
                        if (MediaRm_RingPush(c->encoder->ring, out->data, len, a2dp_q5Recycle, c) != 0) {
                            fail = 1;
                            a2dp_dbg_stack(c->encoder->ring, 6, 0);
                        } else
                            a2dp_dbg_stack(c->encoder->ring, 3, len);
                    } else
                        fail = 1;
                }
                if (fail == 0) {
                    a2dp_q2Put(c, in);
                    a2dp_q5Put(c, out);
                } else {
                    a2dp_q2Put(c, in);
                    a2dp_q4Put(c, out);
                }
            } else {
                if (in != 0)
                    a2dp_q2Put(c, in);
                if (out != 0)
                    a2dp_q4Put(c, out);
                a2dp_dbg_stack(c->encoder->ring, 7, 0);
                StarRec_PAL_msleep(10);
            }
        }
    }
    if (e->resample != 0) {
        if (e->src[0] != 0)
            StarRec_SRC_Write_close(&e->src[0]);
        if (e->src[1] != 0)
            StarRec_SRC_Write_close(&e->src[1]);
    }
    return 0;
}
