/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

unsigned char sppch_find(void *h, void *x) __asm__("FUN_081e8c18");

void sppch_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_081e8c68");

void sppch_linkEvent(struct obex_link *l, unsigned char ev, int arg)
{
    struct sppch_chan *c = (struct sppch_chan *)((char *)l - 0x1b8);
    unsigned char idx;
    unsigned char save;

    idx = sppch_find(l->acl->dev, (char *)l - 16);
    if (idx == 0xff)
        return;
    switch (ev) {
    case 5:
        if (arg) {
            c->f5 = 17;
            sppch.ch[idx].evt.idx = sppch_find(l->acl->dev, &l->f24);
            sppch.ch[idx].evt.type = 9;
            sppch.ch[idx].evt.fc = 1;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
        } else {
            c->f5 = 19;
            sppch.ch[idx].evt.idx = sppch_find(l->acl->dev, &l->f24);
            sppch.ch[idx].evt.type = 9;
            sppch.ch[idx].evt.f14.i = (int)l->acl->dev;
            sppch.ch[idx].evt.fc = arg;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
        }
        break;
    case 6:
        c->f1a0 = 0;
        c->f5 = 17;
        sppch.ch[idx].evt.idx = sppch_find(l->acl->dev, &l->f24);
        save = sppch.ch[idx].evt.type;
        sppch.ch[idx].evt.type = 10;
        sppch.ch[idx].f240(&sppch.ch[idx].evt);
        sppch.ch[idx].evt.type = save;
        break;
    }
}
