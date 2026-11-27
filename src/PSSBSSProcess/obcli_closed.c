/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void obcli_report(struct obcli *c, unsigned char id, int st, void *data, int len) __asm__("FUN_082263d4");
void obcli_closed(struct obcli *c) __asm__("FUN_082263e8");

void obcli_closed(struct obcli *c)
{
    unsigned short f;
    int id = 0;

    c->f292 = 0;
    f = c->f290;
    if (f & 8)
        id = 0x84;
    else if (f & 4)
        id = 0x85;
    else if (f & 0x10)
        id = 0x87;
    else if (f & 0x20)
        id = 0x86;
    else if (f & 0x40)
        id = 0x88;
    else if (f & 0x80)
        id = 0x89;
    if (id != 0)
        obcli_report(c, id, 0x11, 0, 0);
    c->f290 = 0;
    obcli_report(c, 0x83, 0, c->f8, 0xf0);
}
