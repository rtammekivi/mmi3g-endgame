/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbusphonet.h"

void *memcpy(void *dst, const void *src, unsigned int n);

int FbusPhonet_TextDone(struct FbusPhonet *p) __asm__("FUN_080c36f0");

int FbusPhonet_TextDone(struct FbusPhonet *p)
{
    struct FbusPhonetEvent ev;
    int i;

    if (p->hasText == 1) {
        p->textLen = p->rxtextLen;
        memcpy(p->text, p->rxtext, p->rxtextLen);
    } else {
        p->textLen = 0;
        p->text[0] = 0;
    }
    for (i = p->entries; i <= 4; i++)
        p->entry[i].num[0] = 0;
    if (p->hasText == 0 && p->entries == 0)
        return 0;
    ev.type = 3;
    ev.u.data = p->text;
    FbusPhonet_Notify(p, &ev);
    return 0;
}
