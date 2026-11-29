/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_MutexInit(void **m) __asm__("FUN_08048380");
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int StarRec_PAL_MutexDeInit(void **m) __asm__("FUN_08046924");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");

extern int a2dp_srcCount __asm__("d_083b7075+11");
extern struct a2dp_encoder *a2dp_srcs __asm__("d_083b7075+15");

static void a2dp_srcSetup(struct a2dp_encoder *d)
{
    unsigned short j;
    int ok = 1;
    if (ok == 0) { d->f40 = 1; return; }

    d->pool4 = internStarRec_PAL_calloc(d->f20, sizeof(struct a2dp_buf));
    d->pool2 = internStarRec_PAL_calloc(d->f20, sizeof(struct a2dp_buf));
    d->pool0 = internStarRec_PAL_calloc(d->f18, sizeof(struct a2dp_buf));

    d->q2.lock = 0;
    d->q3.lock = 0;
    d->q0.lock = 0;
    d->q1.lock = 0;
    d->q4.lock = 0;
    d->q5.lock = 0;
    d->q0.semA = 0;
    d->q0.semB = 0;
    d->q1.semA = 0;
    d->q1.semB = 0;
    d->q2.semA = 0;
    d->q2.semB = 0;
    d->q3.semA = 0;
    d->q3.semB = 0;
    d->q4.semA = 0;
    d->q4.semB = 0;
    d->q5.semA = 0;
    d->q5.semB = 0;
    d->audioOut = 0;
    d->ring = 0;
    d->thread0 = 0;
    d->thread1 = 0;
    d->thread2 = 0;
    d->fc0c = 0;
    d->rate = 0;
    d->n1 = 0;
    d->n0 = 0;
    d->n3 = 0;
    d->n2 = 0;
    d->n5 = 0;
    d->n4 = 0;
    d->channels = 0;
    d->running = 0;
    d->maxRate = 0;
    d->baseRate = 0;
    d->resample = 0;
    d->f40 = 0;

    if (StarRec_PAL_MutexInit(&d->q0.lock) != 0) {
        d->q0.lock = 0;
        return;
    }
    if (StarRec_PAL_MutexInit(&d->q1.lock) != 0) {
        d->q1.lock = 0;
        return;
    }
    if (StarRec_PAL_MutexInit(&d->q2.lock) != 0) {
        d->q2.lock = 0;
        return;
    }
    if (StarRec_PAL_MutexInit(&d->q3.lock) != 0) {
        d->q3.lock = 0;
        return;
    }
    if (StarRec_PAL_MutexInit(&d->q4.lock) != 0) {
        d->q4.lock = 0;
        return;
    }
    if (StarRec_PAL_MutexInit(&d->q5.lock) != 0) {
        d->q5.lock = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q0.semA, 0) != 0) {
        d->q0.semA = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q0.semB, d->f18) != 0) {
        d->q0.semB = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q1.semA, d->f18) != 0) {
        d->q1.semA = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q1.semB, 0) != 0) {
        d->q1.semB = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q2.semA, 0) != 0) {
        d->q2.semA = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q2.semB, d->f20) != 0) {
        d->q2.semB = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q3.semA, d->f20) != 0) {
        d->q3.semA = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q3.semB, 0) != 0) {
        d->q3.semB = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q4.semA, 0) != 0) {
        d->q4.semA = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q4.semB, d->f20) != 0) {
        d->q4.semB = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q5.semA, d->f20) != 0) {
        d->q5.semA = 0;
        return;
    }
    if (StarRec_PAL_SemaInit(&d->q5.semB, 0) != 0) {
        d->q5.semB = 0;
        return;
    }

    if (ok == 0) {
        if (d->q0.lock == 0) StarRec_PAL_MutexDeInit(&d->q0.lock);
        if (d->q1.lock == 0) StarRec_PAL_MutexDeInit(&d->q1.lock);
        if (d->q2.lock == 0) StarRec_PAL_MutexDeInit(&d->q2.lock);
        if (d->q3.lock == 0) StarRec_PAL_MutexDeInit(&d->q3.lock);
        if (d->q4.lock == 0) StarRec_PAL_MutexDeInit(&d->q4.lock);
        if (d->q5.lock == 0) StarRec_PAL_MutexDeInit(&d->q5.lock);
        if (d->q0.semA == 0) StarRec_PAL_SemaDeInit(&d->q0.semA);
        if (d->q0.semB == 0) StarRec_PAL_SemaDeInit(&d->q0.semB);
        if (d->q1.semA == 0) StarRec_PAL_SemaDeInit(&d->q1.semA);
        if (d->q1.semB == 0) StarRec_PAL_SemaDeInit(&d->q1.semB);
        if (d->q2.semA == 0) StarRec_PAL_SemaDeInit(&d->q2.semA);
        if (d->q2.semB == 0) StarRec_PAL_SemaDeInit(&d->q2.semB);
        if (d->q3.semA == 0) StarRec_PAL_SemaDeInit(&d->q3.semA);
        if (d->q3.semB == 0) StarRec_PAL_SemaDeInit(&d->q3.semB);
        if (d->q4.semA == 0) StarRec_PAL_SemaDeInit(&d->q4.semA);
        if (d->q4.semB == 0) StarRec_PAL_SemaDeInit(&d->q4.semB);
        if (d->q5.semA == 0) StarRec_PAL_SemaDeInit(&d->q5.semA);
        if (d->q5.semB == 0) StarRec_PAL_SemaDeInit(&d->q5.semB);
    } else {
        d->q5.list.next = d->q5.list.prev = &d->q5.list;
        d->q4.list.next = d->q4.list.prev = &d->q4.list;
        for (j = 0; j < d->f20; j++) {
            d->pool4[j].index = j;
            d->pool4[j].len = 0;
            d->pool4[j].cap = d->f1c * 2;
            d->pool4[j].data = internStarRec_PAL_malloc(d->pool4[j].cap);
            if (d->pool4[j].data == 0)
                d->pool4[j].cap = 0;
            dl_insertTail(&d->q4.list, &d->pool4[j].node);
        }
        d->q3.list.next = d->q3.list.prev = &d->q3.list;
        d->q2.list.next = d->q2.list.prev = &d->q2.list;
        for (j = 0; j < d->f20; j++) {
            d->pool2[j].index = j;
            d->pool2[j].len = 0;
            d->pool2[j].cap = d->f1c;
            d->pool2[j].data = internStarRec_PAL_malloc(d->pool2[j].cap);
            if (d->pool2[j].data == 0)
                d->pool2[j].cap = 0;
            dl_insertTail(&d->q2.list, &d->pool2[j].node);
        }
        d->q0.list.next = d->q0.list.prev = &d->q0.list;
        d->q1.list.next = d->q1.list.prev = &d->q1.list;
        for (j = 0; j < d->f18; j++) {
            d->pool0[j].index = j;
            d->pool0[j].len = 0;
            d->pool0[j].cap = d->f14;
            d->pool0[j].data = internStarRec_PAL_malloc(d->pool0[j].cap);
            if (d->pool0[j].data == 0)
                d->pool0[j].cap = 0;
            dl_insertTail(&d->q0.list, &d->pool0[j].node);
        }
    }
}

int a2dp_srcInit(struct a2dp_audioCfg *cfg, int count) __asm__("FUN_082047a8");

int a2dp_srcInit(struct a2dp_audioCfg *cfg, int count)
{
    struct a2dp_encoder *d;
    int i;
    unsigned int k;
    void *p;

    a2dp_srcCount = count;
    if (cfg == 0 || a2dp_srcs != 0)
        return 0;
    d = a2dp_srcs = internStarRec_PAL_calloc(count, sizeof *d);
    for (i = 0; i < a2dp_srcCount; d++, cfg++, i++) {
        d->name = internStarRec_PAL_calloc(1, 0x101);
        StarRec_PAL_strcpy((char *)d->name, cfg->name);
        d->f04 = cfg->f04;
        d->f08 = cfg->f08;
        d->f0c = (int)internStarRec_PAL_calloc(1, 0x101);
        StarRec_PAL_strcpy((char *)d->f0c, cfg->f0c);
        d->f10 = cfg->f10;
        d->f14 = cfg->f14;
        d->f18 = cfg->f18;
        d->f1c = cfg->f1c;
        d->f20 = cfg->f20;
        if (cfg->outMode == 1)
            d->outMode = 1;
        else
            d->outMode = 0;
        for (k = 0; k < 10; k++)
            d->rates[k] = cfg->rates[k];

        d->inL.index = 0;
        d->inL.cap = d->f1c;
        d->inL.len = 0;
        p = internStarRec_PAL_malloc(d->inL.cap);
        d->inL.data = p;
        if (d->inL.data == 0)
            d->inL.cap = 0;
        d->inR.index = 0;
        d->inR.cap = d->f1c;
        d->inR.len = 0;
        p = internStarRec_PAL_malloc(d->inR.cap);
        d->inR.data = p;
        if (d->inR.data == 0)
            d->inR.cap = 0;
        d->outL.index = 0;
        d->outL.cap = d->f1c;
        d->outL.len = 0;
        p = internStarRec_PAL_malloc(d->outL.cap);
        d->outL.data = p;
        if (d->outL.data == 0)
            d->outL.cap = 0;
        d->outR.index = 0;
        d->outR.cap = d->f1c;
        d->outR.len = 0;
        p = internStarRec_PAL_malloc(d->outR.cap);
        d->outR.data = p;
        if (d->outR.data == 0)
            d->outR.cap = 0;

        a2dp_srcSetup(d);
    }
    return 0;
}
