/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_pkt {
    struct dl link;
    void *data;
    unsigned short len;
    unsigned char flags;
    char padf[31 - 15];
    unsigned char hdrLen;
    char pad20[44 - 32];
};

struct a2dp_buf *a2dp_q1Get(struct a2dp_conn *c, int wait) __asm__("FUN_08206edc");
struct a2dp_buf *a2dp_q2Get(struct a2dp_conn *c, int wait) __asm__("FUN_082081c8");
void a2dp_q0Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08206de4");
void a2dp_q2Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082072e8");
void a2dp_q3Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082080c8");
int a2dp_bufCopy(struct a2dp_buf *src, struct a2dp_buf *dst) __asm__("FUN_082036b0");
unsigned short rtp_pack(struct a2dp_rtp *h, unsigned char *b) __asm__("FUN_0821cab8");
int btp_send(struct a2dp_conn *c, struct a2dp_pkt *p) __asm__("FUN_0821444c");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");

int a2dp_sendThread(struct a2dp_conn *c) __asm__("FUN_0820885c");

int a2dp_sendThread(struct a2dp_conn *c)
{
    int prefill = 1;
    struct a2dp_buf *in;
    struct a2dp_buf *out;
    struct a2dp_pkt pkt;
    unsigned char hdr[16];

    in = 0;
    out = 0;
    while (c->decoder->running != 0) {
        if (prefill == 1) {
            if (c->decoder->n1 >= c->decoder->f18 / 2) {
                prefill = 0;
                continue;
            }
            StarRec_PAL_msleep(50);
        } else {
            if (in == 0)
                in = a2dp_q1Get(c, 1);
            if (out == 0)
                out = a2dp_q2Get(c, 1);
            if (out != 0 && in != 0) {
                if (a2dp_bufCopy(in, out) == 0) {
                    pkt.hdrLen = rtp_pack(&c->media.rtp, hdr) + 1;
                    pkt.data = out->data;
                    pkt.len = out->len;
                    pkt.flags = 1;
                    if (btp_send(c, &pkt) != 2) {
                        a2dp_q0Put(c, in);
                        a2dp_q2Put(c, out);
                    } else {
                        a2dp_q0Put(c, in);
                        a2dp_q3Put(c, out);
                        c->media.rtp.seq++;
                    }
                }
                in = 0;
                out = 0;
            } else
                StarRec_PAL_msleep(10);
        }
    }
    return 0;
}
