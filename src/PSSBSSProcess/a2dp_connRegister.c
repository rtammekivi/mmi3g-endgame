/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_ep {
    char seid;
    int len;
    void *data;
    int f12;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int avdtp_register(struct a2dp_conn *c, struct a2dp_connBuf *buf, void (*cb)(void)) __asm__("FUN_08213c64");
void a2dp_avdtpEvent(void) __asm__("FUN_08208ce0");
int btaudio_encodeHex(const void *data, int len, char **out) __asm__("FUN_0820522c");

int a2dp_connRegister(struct a2dp_conn *c, int type, struct a2dp_ep *ep) __asm__("FUN_082052d8");

int a2dp_connRegister(struct a2dp_conn *c, int type, struct a2dp_ep *ep)
{
    char *hex;
    int r = 1;
    int ret = 0;

    if (c == 0)
        ret = 11;
    else if (c->state == 1)
        ret = 2;
    else if ((c->buf = internStarRec_PAL_calloc(1, sizeof *c->buf)) != 0 &&
             (c->buf->data = internStarRec_PAL_calloc(ep->len, 1), c->buf->data != 0)) {
        StarRec_PAL_memcpy(c->buf->data, ep->data, ep->len);
        c->buf->type = ep->seid;
        c->buf->len = ep->len;
        c->f184 = ep->f12;
        if (type == 1)
            c->isSink = 0;
        else if (type == 0)
            c->isSink = r;
        else
            ret = 11;
        if (ret == 0) {
            r = avdtp_register(c, c->buf, a2dp_avdtpEvent);
            if (r == 0) {
                c->state = 1;
                btaudio_encodeHex(c->buf->data, c->buf->len, &hex);
                internStarRec_PAL_free(hex);
                hex = 0;
            } else {
                c->state = 0;
                ret = 1;
            }
        }
    } else
        ret = 13;
    return ret;
}
