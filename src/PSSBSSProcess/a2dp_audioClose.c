/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int btp_status(struct a2dp_conn *c) __asm__("FUN_08214368");
int StarRec_PAL_AudioOut_Stop(void *h) __asm__("FUN_08046898");
int StarRec_PAL_AudioOut_Close(void **h) __asm__("FUN_08046d30");
int StarRec_PAL_AudioIn_Stop(void *h) __asm__("FUN_08047f3c");
int StarRec_PAL_AudioIn_Close(void **h) __asm__("FUN_08046aac");
int MediaRm_RingFlush(void *r) __asm__("FUN_0822fac8");
int MediaRm_RingClose(void **pr) __asm__("FUN_0822fb54");
int MediaRm_PcmStop(void *p) __asm__("FUN_0822fe9c");
int MediaRm_PcmClose(void **pp) __asm__("FUN_0822ffc8");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
int StarRec_SRC_Write_close(void **h) __asm__("FUN_080489d8");
void a2dp_connData(struct a2dp_conn *c, void *arg) __asm__("FUN_08203680");
int a2dp_bufFlush(struct a2dp_conn *c) __asm__("FUN_0820753c");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

#define A2DP_TRACE(c) while (0)

static inline unsigned char a2dp_audioOutClose(struct a2dp_conn *c)
{
    unsigned char ret;

    if (c->encoder->running == 1) {
        c->encoder->running = 0;
        if (StarRec_PAL_AudioOut_Stop(c->encoder->audioOut) != 0)
            ret = 1;
        if (StarRec_PAL_AudioOut_Close(&c->encoder->audioOut) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadWait(c->encoder->thread0, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->encoder->thread0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadWait(c->encoder->thread1, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->encoder->thread1) != 0)
            ret = 1;
        if (c->encoder->resample != 0) {
            if (c->encoder->src[0] != 0)
                StarRec_SRC_Write_close(&c->encoder->src[0]);
            if (c->encoder->src[1] != 0)
                StarRec_SRC_Write_close(&c->encoder->src[1]);
        }
        c->encoder->running = 0;
        c->encoder->f40 = 0;
        a2dp_connData(c, "Audio output device closed");
        c->encoder->f3c = 0;
        c->encoder->fc0c = 0;
        c->encoder->rate = 0;
        c->encoder->resample = 1;
        a2dp_bufFlush(c);
        c->encoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    } else {
        c->encoder->running = 0;
        c->encoder->f3c = 0;
        c->encoder->f40 = 0;
        c->encoder->fc0c = 0;
        c->encoder->rate = 0;
        c->encoder->resample = 1;
        a2dp_bufFlush(c);
        c->encoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    }
    return ret;
}

static inline unsigned char a2dp_ringOutClose(struct a2dp_conn *c)
{
    unsigned char ret;

    if (c->encoder->running == 1) {
        c->encoder->running = 0;
        if (MediaRm_RingFlush(c->encoder->ring) != 0)
            ret = 1;
        if (MediaRm_RingClose(&c->encoder->ring) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadWait(c->encoder->thread0, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->encoder->thread0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadWait(c->encoder->thread1, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->encoder->thread1) != 0)
            ret = 1;
        if (c->encoder->resample != 0) {
            if (c->encoder->src[0] != 0)
                StarRec_SRC_Write_close(&c->encoder->src[0]);
            if (c->encoder->src[1] != 0)
                StarRec_SRC_Write_close(&c->encoder->src[1]);
        }
        c->encoder->running = 0;
        c->encoder->f40 = 0;
        a2dp_connData(c, "Audio output device closed");
        c->encoder->f3c = 0;
        c->encoder->fc0c = 0;
        c->encoder->rate = 0;
        c->encoder->resample = 1;
        a2dp_bufFlush(c);
        c->encoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    } else {
        c->encoder->running = 0;
        c->encoder->f3c = 0;
        c->encoder->f40 = 0;
        c->encoder->fc0c = 0;
        c->encoder->rate = 0;
        c->encoder->resample = 1;
        a2dp_bufFlush(c);
        c->encoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    }
    return ret;
}

static inline unsigned char a2dp_streamOutClose(struct a2dp_conn *c)
{
    unsigned char ret;

    if (c->encoder->running == 1) {
        c->encoder->running = 0;
        if (MediaRm_RingFlush(c->encoder->ring) != 0)
            ret = 1;
        if (MediaRm_RingClose(&c->encoder->ring) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadWait(c->encoder->thread2, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->encoder->thread2) != 0)
            ret = 1;
        c->encoder->running = 0;
        c->encoder->f40 = 0;
        a2dp_connData(c, "Media stream output device closed");
        c->encoder->f3c = 0;
        c->encoder->fc0c = 0;
        c->encoder->rate = 0;
        c->encoder->resample = 1;
        a2dp_bufFlush(c);
        c->encoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    } else {
        c->encoder->running = 0;
        c->encoder->f3c = 0;
        c->encoder->f40 = 0;
        c->encoder->fc0c = 0;
        c->encoder->rate = 0;
        c->encoder->resample = 1;
        a2dp_bufFlush(c);
        c->encoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    }
    return ret;
}

static inline unsigned char a2dp_audioInClose(struct a2dp_conn *c)
{
    unsigned char ret;

    if (c->decoder->running == 1) {
        c->decoder->running = 0;
        if (StarRec_PAL_AudioIn_Stop(c->decoder->audioIn) != 0)
            ret = 1;
        if (StarRec_PAL_AudioIn_Close(&c->decoder->audioIn) != 0)
            ret = 1;
        if (c->decoder->thread1 != 0) {
            if (StarRec_PAL_ThreadWait(c->decoder->thread1, 0) != 0)
                ret = 1;
            if (StarRec_PAL_ThreadDeInit(&c->decoder->thread1) != 0)
                ret = 1;
        }
        if (StarRec_PAL_ThreadWait(c->decoder->thread0, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->decoder->thread0) != 0)
            ret = 1;
        if (c->decoder->resample != 0) {
            if (c->decoder->src[0] != 0)
                StarRec_SRC_Write_close(&c->decoder->src[0]);
            if (c->decoder->src[1] != 0)
                StarRec_SRC_Write_close(&c->decoder->src[1]);
        }
        c->decoder->running = 0;
        c->decoder->f40 = 0;
        a2dp_connData(c, "Audio input device closed");
        c->decoder->f3c = 0;
        c->decoder->f850 = 0;
        c->decoder->rate = 0;
        c->decoder->resample = 1;
        a2dp_bufFlush(c);
        c->decoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    } else {
        c->decoder->running = 0;
        c->decoder->f3c = 0;
        c->decoder->f40 = 0;
        c->decoder->f850 = 0;
        c->decoder->rate = 0;
        c->decoder->resample = 1;
        a2dp_bufFlush(c);
        c->decoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    }
    return ret;
}

static inline unsigned char a2dp_pcmInClose(struct a2dp_conn *c)
{
    unsigned char ret;

    if (c->decoder->running == 1) {
        c->decoder->running = 0;
        if (MediaRm_PcmStop(c->decoder->pcm) != 0)
            ret = 1;
        if (MediaRm_PcmClose(&c->decoder->pcm) != 0)
            ret = 1;
        if (c->decoder->thread1 != 0) {
            if (StarRec_PAL_ThreadWait(c->decoder->thread1, 0) != 0)
                ret = 1;
            if (StarRec_PAL_ThreadDeInit(&c->decoder->thread1) != 0)
                ret = 1;
        }
        if (StarRec_PAL_ThreadWait(c->decoder->thread0, 0) != 0)
            ret = 1;
        if (StarRec_PAL_ThreadDeInit(&c->decoder->thread0) != 0)
            ret = 1;
        if (c->decoder->resample != 0) {
            if (c->decoder->src[0] != 0)
                StarRec_SRC_Write_close(&c->decoder->src[0]);
            if (c->decoder->src[1] != 0)
                StarRec_SRC_Write_close(&c->decoder->src[1]);
        }
        c->decoder->running = 0;
        c->decoder->f40 = 0;
        a2dp_connData(c, "Audio input device closed");
        c->decoder->f3c = 0;
        c->decoder->f850 = 0;
        c->decoder->rate = 0;
        c->decoder->resample = 1;
        a2dp_bufFlush(c);
        c->decoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    } else {
        c->decoder->running = 0;
        c->decoder->f3c = 0;
        c->decoder->f40 = 0;
        c->decoder->f850 = 0;
        c->decoder->rate = 0;
        c->decoder->resample = 1;
        a2dp_bufFlush(c);
        c->decoder = 0;
        StarRec_PAL_memset(c->name, 0, 0x100);
        ret = 0;
    }
    return ret;
}

int a2dp_audioClose(struct a2dp_conn *c) __asm__("FUN_082075b8");

int a2dp_audioClose(struct a2dp_conn *c)
{
    int ret = 0;

    if (c == 0)
        ret = 11;
    else if (btp_status(c) == 3)
        ret = 9;
    else if (c->isSink == 1) {
        if (c->encoder != 0) {
            if (c->encoder->outMode == 0) {
                if (c->f184 == 1) {
                    A2DP_TRACE(c);
                    ret = a2dp_audioOutClose(c);
                } else
                    ret = 1;
            } else if (c->encoder->outMode == 1) {
                if (c->f184 == 1) {
                    A2DP_TRACE(c);
                    ret = a2dp_ringOutClose(c);
                } else {
                    A2DP_TRACE(c);
                    ret = a2dp_streamOutClose(c);
                }
            }
        }
    } else if (c->isSink == 0) {
        if (c->decoder != 0) {
            if (c->decoder->outMode == 0) {
                if (c->f184 == 1) {
                    A2DP_TRACE(c);
                    ret = a2dp_audioInClose(c);
                } else
                    ret = 1;
            } else if (c->decoder->outMode == 1) {
                if (c->f184 == 1) {
                    A2DP_TRACE(c);
                    ret = a2dp_pcmInClose(c);
                }
            }
        }
    } else
        ret = 1;
    return ret;
}
