/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

struct avctp_svc {
    unsigned char f0[0x2a];
    unsigned short state;
    unsigned short attr;
    unsigned char f2e;
    unsigned char f2f;
    int type;
    unsigned short len;
    unsigned char f36[2];
    unsigned char *val;
};

int sdp_parse(struct avctp_svc *s) __asm__("FUN_081f7f48");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");

int avctp_sdpResult(struct avctp_svc *s, struct avctp *c) __asm__("FUN_08222974");

int avctp_sdpResult(struct avctp_svc *s, struct avctp *c)
{
    int r = 1;
    int done = 0;

    if (s->state == 1) {
        r = sdp_parse(s);
        if (r == 0)
            s->state = 4;
    }
    if (s->state == 4) {
        s->attr = 0x17;
        r = sdp_parse(s);
        if (r == 0) {
            done = 1;
            s->state = 0x311;
        }
    }
    if (s->state == 0x311) {
        s->attr = 0;
        r = sdp_parse(s);
        if (r == 0) {
            if (s->type == 2 && s->len == 2)
                c->features = bt_getBE16(s->val);
            else if (s->type == 1 && s->len == 1)
                c->features = *s->val;
        }
    }
    if (r == 24) {
        s->f2e = 2;
        return r;
    }
    s->state = 1;
    s->f2e = 0;
    if (done)
        return 0;
    return r;
}
