/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_buf *a2dp_q1Get(struct a2dp_conn *c, int wait) __asm__("FUN_08206edc");
struct a2dp_buf *a2dp_q2Get(struct a2dp_conn *c, int wait) __asm__("FUN_082081c8");
void a2dp_q0Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08206de4");
void a2dp_q2Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082072e8");
void a2dp_q3Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_082080c8");
void a2dp_connData(struct a2dp_conn *c, void *arg) __asm__("FUN_08203680");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int sbc_decode(struct sbc *s, unsigned char *in, unsigned short len, unsigned short *used, struct sbc_buf *out,
               unsigned short mtu) __asm__("FUN_08215c2c");
unsigned short sbc_frameLen(void *s) __asm__("FUN_0821546c");

int a2dp_sbcDecThread(struct a2dp_conn *c) __asm__("FUN_08208330");

int a2dp_sbcDecThread(struct a2dp_conn *c)
{
    unsigned short used;
    char msg[256];
    struct sbc_buf sb;
    struct a2dp_buf *in;
    struct a2dp_buf *out;
    unsigned short left;
    int r;
    unsigned char *p;
    unsigned short len;
    unsigned int kbit;

    out = a2dp_q2Get(c, 1);
    while (c->encoder->running != 0) {
        in = a2dp_q1Get(c, 1);
        if (in == 0)
            continue;
        used = 0;
        left = in->len;
        p = in->data;
        while (left != 0 && c->encoder->running != 0) {
            if (out != 0) {
                sb.data = out->data;
                sb.len = out->len;
                r = sbc_decode(&c->encoder->sbc, p, left, &used, &sb, c->encoder->f1c);
                if (c->encoder->sbc.bitpool != c->encoder->fc0c) {
                    len = sbc_frameLen(&c->encoder->sbc);
                    c->encoder->fc0c = c->encoder->sbc.bitpool;
                    kbit = len * c->encoder->maxRate * 8 / c->encoder->sbc.subbands / c->encoder->sbc.blocks
                           / 1024u;
                    StarRec_PAL_sprintf(msg, "Current SBC bitpool value: %i (--> %i kBit / sec.)", c->encoder->fc0c,
                                        kbit);
                    a2dp_connData(c, msg);
                }
                out->len = sb.len;
                left -= used;
                p += used;
                if (r != 0)
                    continue;
                a2dp_q3Put(c, out);
            }
            out = a2dp_q2Get(c, 1);
        }
        a2dp_q0Put(c, in);
    }
    if (out != 0)
        a2dp_q2Put(c, out);
    return 0;
}
