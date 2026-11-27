/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_adaptBitrate(struct a2dp_conn *c) __asm__("FUN_082055b8");
int a2dp_pcmSplit(struct a2dp_buf *src, struct a2dp_buf *left, struct a2dp_buf *right) __asm__("FUN_08203724");
int a2dp_pcmJoin(struct a2dp_buf *left, struct a2dp_buf *right, struct a2dp_buf *dst) __asm__("FUN_082037ba");
int a2dp_bufCopy(struct a2dp_buf *src, struct a2dp_buf *dst) __asm__("FUN_082036b0");
int StarRec_SRC_Write_setParam(void *h, int id, unsigned int val) __asm__("FUN_08048364");
int StarRec_SRC_Write_getParam(void *h, int id, unsigned int *val) __asm__("FUN_080470e8");
int StarRec_SRC_Write_process(void *h, short *src, unsigned int n, unsigned int *out) __asm__("FUN_08047954");
int StarRec_SRC_Write_getData(void *h, short *dst, unsigned int n, unsigned int *got) __asm__("FUN_08048594");

int a2dp_resample(struct a2dp_conn *c, struct a2dp_buf *in, struct a2dp_buf *out) __asm__("FUN_082056fc");

int a2dp_resample(struct a2dp_conn *c, struct a2dp_buf *in, struct a2dp_buf *out)
{
    int ret = 0;
    struct a2dp_decoder *d = 0;
    unsigned int max;
    unsigned int got0 = 0;
    unsigned int cnt0 = 0;
    short *in0;
    short *out0;
    short *in1 = 0;
    short *out1 = 0;
    unsigned int n0;
    unsigned int chunk0;
    unsigned int n1 = 0;
    unsigned int got1 = 0;
    unsigned int cnt1 = 0;
    unsigned int chunk1 = 0;
    int err = 0;
    int type;
    struct a2dp_encoder *e;

    if (c == 0)
        goto done;
    type = c->isSink;
    if (type == 1) {
        e = c->encoder;
        if (e->resample != 0 && e->rate != e->maxRate) {
            ret = a2dp_adaptBitrate(c);
            if (e->channels > 1)
                ret = a2dp_pcmSplit(in, &e->inL, &e->inR);
            StarRec_SRC_Write_setParam(e->src[0], 3, e->rate);
            in0 = e->inL.data;
            out0 = e->outL.data;
            n0 = e->inL.len >> 1;
            StarRec_SRC_Write_getParam(e->src[0], 7, &max);
            chunk0 = max;
            e->outL.len = err;
            if (e->channels > 1) {
                StarRec_SRC_Write_setParam(e->src[1], 3, e->rate);
                in1 = e->inR.data;
                out1 = e->outR.data;
                n1 = e->inR.len >> 1;
                StarRec_SRC_Write_getParam(e->src[1], 7, &max);
                chunk1 = max;
                e->outR.len = err;
            }
            while (n0 != 0) {
                if (n0 < chunk0)
                    chunk0 = n0;
                err = StarRec_SRC_Write_process(e->src[0], in0, chunk0, &cnt0);
                if (err == 0) {
                    err = StarRec_SRC_Write_getData(e->src[0], out0, cnt0, &got0);
                    if (err == 0) {
                        in0 += chunk0;
                        n0 -= chunk0;
                        out0 += got0;
                        e->outL.len += got0 * 2;
                    }
                }
            }
            if (e->channels > 1) {
                while (n1 != 0) {
                    if (n1 < chunk1)
                        chunk1 = n1;
                    err = StarRec_SRC_Write_process(e->src[1], in1, chunk1, &cnt1);
                    if (err == 0) {
                        err = StarRec_SRC_Write_getData(e->src[1], out1, cnt1, &got1);
                        if (err == 0) {
                            in1 += chunk1;
                            n1 -= chunk1;
                            out1 += got1;
                            e->outR.len += got1 * 2;
                        }
                    }
                }
            }
            if (err == 0) {
                a2dp_pcmJoin(&e->outL, &e->outR, out);
                goto done;
            }
        }
        ret = a2dp_bufCopy(in, out);
    } else if (type == 0) {
        d = c->decoder;
        if (d->resample != 0 && d->rate != d->maxRate) {
            if (d->channels > 1)
                ret = a2dp_pcmSplit(in, &d->inL, &d->inR);
            StarRec_SRC_Write_setParam(d->src[0], 3, d->maxRate);
            in0 = d->inL.data;
            out0 = d->outL.data;
            n0 = d->inL.len >> 1;
            StarRec_SRC_Write_getParam(d->src[0], 7, &max);
            chunk0 = max;
            d->outL.len = err;
            if (d->channels > 1) {
                StarRec_SRC_Write_setParam(d->src[1], 3, d->maxRate);
                in1 = d->inR.data;
                out1 = d->outR.data;
                n1 = d->inR.len >> 1;
                StarRec_SRC_Write_getParam(d->src[1], 7, &max);
                chunk1 = max;
                d->outR.len = err;
            }
            while (n0 != 0) {
                if (n0 < chunk0)
                    chunk0 = n0;
                err = StarRec_SRC_Write_process(d->src[0], in0, chunk0, &cnt0);
                if (err == 0) {
                    err = StarRec_SRC_Write_getData(d->src[0], out0, cnt0, &got0);
                    if (err == 0) {
                        in0 += chunk0;
                        n0 -= chunk0;
                        out0 += got0;
                        d->outL.len += got0 * 2;
                    }
                }
            }
            if (d->channels > 1) {
                while (n1 != 0) {
                    if (n1 < chunk1)
                        chunk1 = n1;
                    err = StarRec_SRC_Write_process(d->src[1], in1, chunk1, &cnt1);
                    if (err == 0) {
                        err = StarRec_SRC_Write_getData(d->src[1], out1, cnt1, &got1);
                        if (err == 0) {
                            in1 += chunk1;
                            n1 -= chunk1;
                            out1 += got1;
                            d->outR.len += got1 * 2;
                        }
                    }
                }
            }
            if (err == 0) {
                a2dp_pcmJoin(&d->outL, &d->outR, out);
                goto done;
            }
        }
        ret = a2dp_bufCopy(in, out);
    } else
        ret = 1;
done:
    return ret;
}
