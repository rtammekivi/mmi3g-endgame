/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct smlc_str {
    char *pad;
    char *data;
    unsigned short len;
};

struct smlc_alertItem {
    char pad00[0x44];
    struct wbxml_in src;
    char pad4c[0x54 - 0x4c];
    struct wbxml_in tgt;
};

struct smlc_alertArena {
    struct wbxml_arena a;
    char pad18[0x30 - sizeof(struct wbxml_arena)];
    const char *code;
    unsigned short n;
    char pad36[0x50 - 0x36];
    struct smlc_str *src;
    struct smlc_str *tgt;
};

extern const char smlc_alertCode[] __asm__("s_082e5f30");

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

static __inline__ unsigned short smlc_StrSize(struct wbxml_in *s)
{
    return ((s->len + 3) & ~3) + 12;
}

int smlc_CmdAlert(struct smlc_alertArena *m, struct smlc_alertItem *it) __asm__("FUN_080d8e74");

int smlc_CmdAlert(struct smlc_alertArena *m, struct smlc_alertItem *it)
{
    { unsigned short tsz = smlc_StrSize(&it->tgt); if (wbxml_ArenaGrow(&m->a, ((it->src.len + 3) & ~3) + tsz + 12) == 0) return 0; }
    m->tgt = wbxml_ArenaAlloc(&m->a, 12);
    m->tgt->data = wbxml_ArenaAlloc(&m->a, it->tgt.len);
    m->tgt->len = it->tgt.len;
    bt_memcpy(m->tgt->data, it->tgt.data, it->tgt.len);
    m->src = wbxml_ArenaAlloc(&m->a, 12);
    m->src->data = wbxml_ArenaAlloc(&m->a, it->src.len);
    m->src->len = it->src.len;
    bt_memcpy(m->src->data, it->src.data, it->src.len);
    m->code = smlc_alertCode;
    m->n = 2;
    return 1;
}
