/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void obcli_chEvent(unsigned char *ch, unsigned char *ev) __asm__("FUN_0822631c");
void obcli_closed(struct obcli *c) __asm__("FUN_082263e8");

void obcli_chEvent(unsigned char *ch, unsigned char *ev)
{
    struct obcli *c = (struct obcli *)(ch - 0xc);

    switch (ev[0]) {
    case 3:
    case 5:
        c->ucb(c, ev);
        return;
    case 4:
        obcli_tab.f18 = 0;
        obcli_closed(c);
        c->ucb(c, ev);
        return;
        break;
    case 6:
        c->f3b4 = 0x14;
        c->f298 = *(int *)&ev[0xc];
        c->f12e = 0;
        c->ucb(c, ev);
        return;
    case 2:
        obcli_tab.f18 = 1;
        c->f3b4 = 0x15;
        break;
    }
    c->ucb(c, ev);
}
