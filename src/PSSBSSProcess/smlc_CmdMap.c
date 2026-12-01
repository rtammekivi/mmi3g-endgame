/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct smlc_str {
    char *pad;
    char *data;
    unsigned short len;
};

struct smlc_mapItem {
    char pad00[0x34];
    struct wbxml_in tgt;
    char pad3c[0x44 - 0x3c];
    struct wbxml_in src;
};

struct smlc_mapArena {
    struct wbxml_arena a;
    char pad18[0x50 - sizeof(struct wbxml_arena)];
    struct smlc_str *src;
    struct smlc_str *tgt;
};

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

static __inline__ unsigned short smlc_StrSize(struct wbxml_in *s)
{
    return ((s->len + 3) & ~3) + 12;
}

int smlc_CmdMap(struct smlc_mapArena *m, struct smlc_mapItem *it) __asm__("FUN_080c5f5c");

int smlc_CmdMap(struct smlc_mapArena *m, struct smlc_mapItem *it)
{
    unsigned short s = smlc_StrSize(&it->src);
    if (wbxml_ArenaGrow(&m->a, ((it->tgt.len + 3) & ~3) + s + 12) == 0)
        return 0;
    m->tgt = wbxml_ArenaAlloc(&m->a, 12);
    m->tgt->data = wbxml_ArenaAlloc(&m->a, it->src.len);
    m->tgt->len = it->src.len;
    bt_memcpy(m->tgt->data, it->src.data, it->src.len);
    m->src = wbxml_ArenaAlloc(&m->a, 12);
    m->src->data = wbxml_ArenaAlloc(&m->a, it->tgt.len);
    m->src->len = it->tgt.len;
    bt_memcpy(m->src->data, it->tgt.data, it->tgt.len);
    return 1;
}
