/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_buf *a2dp_q1Get(struct a2dp_conn *c, int wait) __asm__("FUN_08206edc");
struct a2dp_buf *a2dp_q4Get(struct a2dp_conn *c, int wait) __asm__("FUN_08207958");
void a2dp_q0Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08206de4");
void a2dp_q4Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08207030");
void a2dp_q5Put(struct a2dp_conn *c, struct a2dp_buf *buf) __asm__("FUN_08207ab4");
void a2dp_q5Recycle(void *c, void *on) __asm__("FUN_0820726c");
int a2dp_bufCopy(struct a2dp_buf *src, struct a2dp_buf *dst) __asm__("FUN_082036b0");
int MediaRm_RingPush(void *r, void *data, unsigned int len, void (*cb)(void *arg, void *data), void *arg) __asm__("FUN_0822f8b4");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");

int a2dp_encThread(struct a2dp_conn *c) __asm__("FUN_08207dfc");

int a2dp_encThread(struct a2dp_conn *c)
{
    int prefill = 1;
    struct a2dp_buf *in;
    struct a2dp_buf *out;

    in = 0;
    out = 0;
    while (c->encoder->running != 0) {
        if (prefill == 1) {
            if (c->encoder->n1 >= c->encoder->f18 / 2) {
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
                if (a2dp_bufCopy(in, out) == 0) {
                    a2dp_q0Put(c, in);
                    a2dp_q5Put(c, out);
                    MediaRm_RingPush(c->encoder->ring, out->data, out->len, a2dp_q5Recycle, c);
                } else {
                    a2dp_q0Put(c, in);
                    a2dp_q4Put(c, out);
                }
                in = 0;
                out = 0;
            } else
                StarRec_PAL_msleep(10);
        }
    }
    if (in != 0)
        a2dp_q0Put(c, in);
    if (out != 0)
        a2dp_q4Put(c, out);
    return 0;
}
