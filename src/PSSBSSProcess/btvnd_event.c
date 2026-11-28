/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

extern struct btvnd_seq btvnd_seq2 __asm__("d_083b745c");
extern unsigned char btvnd_cmdData[] __asm__("d_083d3633");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
void btvnd_notify2(unsigned char ev, int status) __asm__("FUN_08212be0");
void btvnd_cmdDone(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_08212c00");
void btvnd_cmdDone1(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_08212de4");
void btvnd_cmdDone2(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_082130c0");
void btvnd_cmdDone3(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_082132c8");
void btvnd_cmdDone4(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_082135f4");
void btvnd_event(unsigned char ev, struct btvnd_cmd *c) __asm__("FUN_08213768");

static inline void btvnd_seqNext(struct btvnd_seq *s, unsigned char kind)
{
    s->cur++;
    s->step++;
    if (s->step <= s->cfg->nsteps) {
        bt_coreUp++;
        bt_memcpy(btvnd_cmdData, s->cur->data, s->cur->len);
        if (bt_coreQueue(s->cur->op, s->cur->len, btvnd_cmdData - 11, 1) != 2)
            btvnd_notify2(kind, 1);
    } else
        btvnd_notify2(kind, 0);
}

static inline void btvnd_seqEvent(unsigned char ev, struct btvnd_cmd *c)
{
    struct btvnd_seq *s;
    struct btvnd_step *st;
    unsigned char kind;
    int status;
    int r;

    status = c->status;
    switch (btvnd_state) {
    case 3:
        s = &btvnd_seq;
        kind = 1;
        break;
    case 4:
        s = &btvnd_seq2;
        kind = 2;
        break;
    default:
        return;
    }
    st = s->cur;
    if (st->ev != ev) {
        if (ev == 4 && st->done != 0)
            st->done(c, status);
        return;
    }
    if (st->check == 0) {
        if (status != 0)
            btvnd_notify2(kind, status);
        else
            btvnd_seqNext(s, kind);
    } else {
        r = st->check(c, status);
        if (r == 0)
            btvnd_seqNext(s, kind);
        else if (r == 1)
            btvnd_notify2(kind, 1);
    }
}

void btvnd_event(unsigned char ev, struct btvnd_cmd *c)
{
    switch (getRadioType()) {
    case 5:
        btvnd_cmdDone1(ev, c);
        break;
    case 1:
    case 13:
        btvnd_cmdDone2(ev, c);
        break;
    case 11:
        btvnd_cmdDone3(ev, c);
        break;
    case 9:
        btvnd_cmdDone4(ev, c);
        break;
    case 4:
        break;
    case 15:
        btvnd_seqEvent(ev, c);
        break;
    default:
        btvnd_cmdDone(ev, c);
        break;
    }
}
