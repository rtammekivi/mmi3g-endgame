/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

struct obcli_ev {
    unsigned char code;
    unsigned char f1[7];
    struct obcli_sdp *s;
};

struct obcli_res {
    unsigned char code;
    int f4;
    int f8;
    int fc;
};

int obcli_sdpResult(struct obcli *c, struct obcli_sdp *s) __asm__("FUN_08225dac");
int bt_chAccept(void *link, unsigned char srv, void *ch, unsigned char n) __asm__("FUN_081f3ca8");
void obcli_close(struct obcli *c) __asm__("FUN_082263e8");
int obcli_send(struct obcli *c, unsigned char f) __asm__("FUN_08225d88");
void obcli_event(struct obcli_ev *ev) __asm__("FUN_08225e38");

void obcli_event(struct obcli_ev *ev)
{
    struct obcli_sdp *s = ev->s;
    struct obcli *c = (struct obcli *)((char *)s - 0x94);
    struct obcli_res r;
    int ret;

    r.code = 4;
    r.f4 = 0;
    switch (ev->code) {
    case 0x32:
        ret = obcli_sdpResult(c, s);
        if (ret == 0) {
            if (bt_chAccept(c->f8, c->chan, c->fc, 1) != 2) {
                obcli_close(c);
                c->ucb(c, &r);
            }
            c->f290 &= ~1;
            break;
        }
        if (ret == 24 && obcli_send(c, 1) == 2)
            break;
        obcli_close(c);
        c->ucb(c, &r);
        break;
    case 0x33:
    case 0x34:
        obcli_close(c);
        c->ucb(c, &r);
        break;
    }
}
