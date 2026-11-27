/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_stNode {
    struct smlc_stNode *next;
    char pad04[0x2a - 0x04];
    unsigned short status;
};

struct smlc_stCmd {
    char pad00[0x14];
    unsigned char type;
    char pad15[0x28 - 0x15];
    struct smlc_stNode *items;
    char pad2c[0x30 - 0x2c];
    struct smlc_stNode *sync;
};

void *smlc_ItemStatus(void *cmd, unsigned short status) __asm__("FUN_080d92d0");
int smlc_ItemSend(void *item, int flush) __asm__("FUN_080d94b4");

int smlc_SendItemStatus(struct smlc_stCmd *c) __asm__("FUN_080d9660");

int smlc_SendItemStatus(struct smlc_stCmd *c)
{
    struct smlc_stNode *list = 0;
    struct smlc_stNode *n;
    int r;

    switch (c->type) {
    case 25:
        list = c->sync;
        break;
    case 22:
    case 23:
    case 24:
        list = c->items;
        break;
    case 28:
    case 42:
        list = c->items;
        break;
    }
    if (smlc.trace == 99) {
        for (n = list; n != 0; n = n->next)
            ;
        smlc.trace++;
    }
    for (n = list; n != 0; n = n->next) {
        if (n->status != 0) {
            smlc.status = smlc_ItemStatus(c, n->status);
            if (smlc.status == 0)
                return 12;
            r = smlc_ItemSend(smlc.status, 0);
            if (r == 0 || r == 2)
                smlc.status = 0;
            if (r != 0)
                return r;
        }
    }
    for (n = list; n != 0; n = n->next)
        ;
    return 0;
}
