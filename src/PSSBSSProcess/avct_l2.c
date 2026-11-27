/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

int bt_l2Connect(struct avct_psm *p, unsigned short psm, void *a, int b, struct avct_sm *s) __asm__("FUN_08227bec");
int bt_l2Respond(unsigned short cid, unsigned char r, int a) __asm__("FUN_08227d8c");
int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
void avct_smEvent(struct avct_sm *s, struct avct_msg *m) __asm__("FUN_0821bd94");

void avct_smSetup(struct avct_sm *s, void (*cb)(struct avct_sm *s, struct avct_msg *m)) __asm__("FUN_0821b6dc");
int avct_smDisconnect(struct avct_sm *s) __asm__("FUN_0821b6f8");
int avct_smConnect(struct avct_sm *s, void *a) __asm__("FUN_0821b72c");
int avct_smOpen(struct avct_sm *s, void *a) __asm__("FUN_0821b76c");
void avct_chanInit(struct avct_chan *c) __asm__("FUN_0821b7bc");

void avct_smSetup(struct avct_sm *s, void (*cb)(struct avct_sm *s, struct avct_msg *m))
{
    s->p = 0;
    s->cb = cb;
    s->state = 0;
    s->f0 = 0;
}

int avct_smDisconnect(struct avct_sm *s)
{
    int ret;

    if (s->state == 0)
        return 0;
    ret = bt_l2Disconnect(s->f0);
    if (ret == 2)
        s->state = 3;
    return ret;
}

int avct_smConnect(struct avct_sm *s, void *a)
{
    int ret = bt_l2Connect(&avct.psm, 23, a, 0, s);

    if (ret == 2) {
        s->p = a;
        s->state = 1;
    }
    return ret;
}

int avct_smOpen(struct avct_sm *s, void *a)
{
    int ret;

    if (a != 0)
        ret = bt_l2Respond(s->f0, 0, 0);
    else
        ret = bt_l2Respond(s->f0, 4, 0);

    if (ret == 2)
        s->state = 2;
    return ret;
}

int avct_smBusy(struct avct_sm *s)
{
    if (s->state == 0)
        return 0;
    return 1;
}

void avct_chanInit(struct avct_chan *c)
{
    avct_smSetup(&c->sm, avct_smEvent);
}
