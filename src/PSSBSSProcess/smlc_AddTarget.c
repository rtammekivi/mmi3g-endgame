/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

struct smlc_target {
    struct dl link;
    const char *uri;
    char pad0c[0x10 - 0x0c];
    const char *name;
    char pad14[0x1c - 0x14];
    unsigned char type;
    char pad1d[0x24 - 0x1d];
    const char *db;
    char pad28[0x3c - 0x28];
    unsigned short maxObj;
    char pad3e[0x60 - 0x3e];
    char last[12];
    char next[12];
    char anchor[12];
    unsigned short n84;
    unsigned short n86;
    unsigned int n88;
    unsigned int n8c;
};

extern struct dl smlc_targets __asm__("d_083d4b80");

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

int smlc_AddTarget(struct smlc_target *t) __asm__("FUN_080c4214");

int smlc_AddTarget(struct smlc_target *t)
{
    int r;

    if (smlc.state > 3 && smlc.ev.type != 9)
        return 1;
    if (t->uri == 0 || t->name == 0 || t->db == 0)
        return 18;
    if (t->type > 6)
        return 18;
    if (smlc.cb->mode == 4)
        return 1;
    r = dl_contains(&smlc_targets, &t->link);
    if (r != 0)
        return 1;
    smlc.flags &= ~8;
    if (smlc.ev.type == 9)
        t->maxObj = 200;
    t->n8c = r;
    t->n86 = r;
    t->n84 = r;
    t->n88 = r;
    bt_memset(t->next, 0, 12);
    bt_memset(t->last, 0, 12);
    bt_memset(t->anchor, 0, 12);
    dl_insertTail(&smlc_targets, &t->link);
    return 2;
}
