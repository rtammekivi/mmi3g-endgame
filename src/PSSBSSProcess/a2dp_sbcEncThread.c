/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"
#include "btpool.h"

struct a2dp_buf *a2dp_q1Get(struct a2dp_conn *c, int wait) __asm__("FUN_08206edc");
struct a2dp_buf *a2dp_q5Get(struct a2dp_conn *c, int wait) __asm__("FUN_08207120");
struct a2dp_buf *a2dp_q2Get(struct a2dp_conn *c, int wait) __asm__("FUN_082081c8");
void a2dp_q0Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08206de4");
void a2dp_q4Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08207030");
void a2dp_q3Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082080c8");
unsigned short bt_linkMtu(unsigned short h) __asm__("FUN_082279c0");
unsigned short sbc_frameLen(void *s) __asm__("FUN_0821546c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int sbc_encode(struct sbc_enc *s, struct sbc_buf *pcm, unsigned short *frames, unsigned char *out, unsigned short *len,
               unsigned short cap) __asm__("FUN_0821893c");
int btp_write(struct a2dp_conn *c, struct btp_pkt *p, void *h) __asm__("FUN_082145e8");

int a2dp_sbcEncThread(struct a2dp_conn *c) __asm__("FUN_082084f8");

int a2dp_sbcEncThread(struct a2dp_conn *c)
{
    unsigned short frames;
    struct btp_pkt pkt;
    struct sbc_buf pcm;
    int wait;
    struct a2dp_buf *in;
    struct sbc_enc *s;
    int full;
    unsigned char *src;
    unsigned short srcLen;
    unsigned short need;
    struct a2dp_buf *(*get)(struct a2dp_conn *c, int wait);
    void (*put)(struct a2dp_conn *c, struct a2dp_buf *buf);
    unsigned char *dst;
    unsigned short n;
    unsigned short size;
    struct a2dp_buf *out;

    wait = 1;
    in = 0;
    src = 0;
    srcLen = 0;
    dst = 0;
    need = 0;
    full = 0;
    s = &c->decoder->sbc;
    if (c->decoder->rate == c->decoder->maxRate) {
        get = a2dp_q1Get;
        put = a2dp_q0Put;
        wait = 0;
    } else {
        get = a2dp_q5Get;
        put = a2dp_q4Put;
    }
    n = (unsigned short)(bt_linkMtu(c->media.mtu) / sbc_frameLen(s)) > 15 ? 15
        : bt_linkMtu(c->media.mtu) / sbc_frameLen(s);
    if (n == 0)
        n = 1;
    size = s->channels * s->subbands * s->blocks * n * 2;
    pcm.len = size;
    pcm.data = internStarRec_PAL_calloc(size, 1);
    if (pcm.data == 0) {
        avdtp_respond(c, 1);
        return 0;
    }
    while (c->decoder->running == 1) {
        while (full == 0 && c->decoder->running == 1) {
            if (src == 0) {
                in = get(c, wait);
                while (in == 0 && c->decoder->running == 1) {
                    StarRec_PAL_msleep(20);
                    in = get(c, wait);
                }
                if (in != 0 && c->decoder->running == 1) {
                    src = in->data;
                    srcLen = in->len;
                }
            }
            if (src != 0) {
                if (dst == 0) {
                    dst = pcm.data;
                    need = pcm.len;
                }
                if (need == srcLen) {
                    StarRec_PAL_memcpy(dst, src, need);
                    dst = 0;
                    src = 0;
                    need = 0;
                    srcLen = 0;
                    full = 1;
                    put(c, in);
                } else if (need > srcLen) {
                    StarRec_PAL_memcpy(dst, src, srcLen);
                    dst += srcLen;
                    src = 0;
                    need -= srcLen;
                    srcLen = 0;
                    full = 0;
                    put(c, in);
                } else if (need < srcLen) {
                    StarRec_PAL_memcpy(dst, src, need);
                    dst = 0;
                    src += need;
                    srcLen -= need;
                    full = 1;
                    need = 0;
                }
            }
        }
        if (c->decoder->running == 1) {
            out = a2dp_q2Get(c, 1);
            if (out != 0) {
                pkt.len = sbc_frameLen(s);
                if (sbc_encode(&c->decoder->sbc, &pcm, &frames, out->data, &out->len, out->cap) == 0) {
                    pkt.data = out->data;
                    pkt.total = out->len;
                    btp_write(c, &pkt, &c->decoder->sbc);
                }
                a2dp_q3Put(c, out);
            }
        }
        full = 0;
        dst = 0;
    }
    return 0;
}
