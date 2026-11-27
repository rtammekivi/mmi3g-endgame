/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_scoBuf {
    char pad0[8];
    unsigned short len;
    char padA[2];
    void *data;
};

struct bt_scoMsg {
    int st;
    unsigned short handle;
    char pad6[2];
    struct bt_scoBuf *buf;
};

struct bt_sco *bt_scoByHandle(int h) __asm__("FUN_081f1f08");

void bt_scoDataEvent(unsigned char ev, struct bt_scoMsg *m) __asm__("FUN_081f233c");

void bt_scoDataEvent(unsigned char ev, struct bt_scoMsg *m)
{
    struct bt_sco *s;

    switch (ev) {
    case 2:
        if (m->buf->len <= 4)
            return;
        s = bt_scoByHandle(m->handle);
        bt_glob.scoLnk = s->lnk;
        bt_glob.scoHandle = m->handle;
        bt_glob.scoP = s;
        bt_glob.scoParmP = m->buf->data;
        bt_glob.scoF44 = m->buf->len;
        bt_glob.f30 = 18;
        ((struct bt_reg *)s->lnk->reg)->cb(&bt_glob.f30);
        break;
    case 3:
        s = bt_scoByHandle(m->handle);
        if (s->lnk->reg == 0)
            return;
        bt_glob.dLnk = s->lnk;
        bt_glob.dSco = s;
        bt_glob.dBuf = m->buf;
        bt_glob.f30 = 19;
        bt_glob.f31 = m->st;
        ((struct bt_reg *)s->lnk->reg)->cb(&bt_glob.f30);
        break;
    case 5:
        s = bt_scoByHandle(m->handle);
        if (s->rxq.next == &s->rxq)
            m->buf = 0;
        else
            m->buf = (struct bt_scoBuf *)dl_removeHead(&s->rxq);
        break;
    }
}
