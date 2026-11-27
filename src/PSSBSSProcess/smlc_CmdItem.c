/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct smlc_str {
    char *pad;
    char *data;
    unsigned short len;
};

struct smlc_loc {
    char pad00[8];
    struct wbxml_in s;
};

struct smlc_cmdItem {
    struct smlc_cmdItem *next;
    char pad04[0x20 - 0x04];
    struct smlc_loc *src;
    struct smlc_loc *tgt;
    char pad28[0x2a - 0x28];
    unsigned short status;
};

struct smlc_itemArena {
    struct wbxml_arena a;
    char pad18[0x50 - sizeof(struct wbxml_arena)];
    void *src;
    void *tgt;
};

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

int smlc_CmdItem(struct smlc_itemArena *m, struct smlc_cmdItem *list, unsigned short status) __asm__("FUN_080d8d2c");

int smlc_CmdItem(struct smlc_itemArena *m, struct smlc_cmdItem *list, unsigned short status)
{
    unsigned short size = 0;
    int all = 1;
    int first = 1;
    struct smlc_cmdItem *n;
    struct smlc_str *s;

    for (n = list; n != 0; n = n->next) {
        if (n->status != status || (first != 0 && n->next == 0))
            all = 0;
        first = 0;
    }
    for (n = list; n != 0; n = n->next) {
        if (all == 0) {
            if (n->src != 0)
                size += ((n->src->s.len + 3) & ~3) + 12;
            if (n->tgt != 0)
                size += ((n->tgt->s.len + 3) & ~3) + 12;
        }
    }
    if (wbxml_ArenaGrow(&m->a, size) == 0)
        return 0;
    for (n = list; n != 0; n = n->next) {
        if (n->status == status) {
            n->status = 0;
            if (all != 1) {
                if (n->src != 0) {
                    s = wbxml_ArenaAllocLink(&m->a, 12, &m->src);
                    s->data = wbxml_ArenaAlloc(&m->a, n->src->s.len);
                    s->len = n->src->s.len;
                    bt_memcpy(s->data, n->src->s.data, n->src->s.len);
                }
                if (n->tgt != 0) {
                    s = wbxml_ArenaAllocLink(&m->a, 12, &m->tgt);
                    s->data = wbxml_ArenaAlloc(&m->a, n->tgt->s.len);
                    s->len = n->tgt->s.len;
                    bt_memcpy(s->data, n->tgt->s.data, n->tgt->s.len);
                }
            }
        }
    }
    return 1;
}
