/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_mapSrc {
    char pad00[0x34];
    struct wbxml_in tgt;
    char pad3c[0x44 - 0x3c];
    struct wbxml_in src;
};

struct smlc_mapItem {
    struct wbxml_arena a;
    char pad16[0x1c - sizeof(struct wbxml_arena)];
    struct wbxml_in cmdId;
    char pad24[0x38 - 0x24];
    struct wbxml_in src;
    char pad40[0x48 - 0x40];
    struct wbxml_in tgt;
};

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");

struct smlc_mapItem *smlc_NewMapItem(struct smlc_mapSrc *it) __asm__("FUN_080c5bf4");

struct smlc_mapItem *smlc_NewMapItem(struct smlc_mapSrc *it)
{
    struct smlc_mapItem *m;

    m = (struct smlc_mapItem *)wbxml_PktAlloc(80, ((it->tgt.len + 3) & ~3) + ((it->src.len + 3) & ~3) + 8);
    if (m == 0)
        return 0;
    m->a.kind = 45;
    m->a.flags = 15;
    m->cmdId.data = wbxml_ArenaAlloc(&m->a, 6);
    wbxml_StrSetUInt(&m->cmdId, smlc.cmdId);
    smlc.cmdId++;
    m->src.data = wbxml_ArenaAlloc(&m->a, it->src.len);
    bt_memcpy(m->src.data, it->src.data, it->src.len);
    m->src.len = it->src.len;
    m->tgt.data = wbxml_ArenaAlloc(&m->a, it->tgt.len);
    bt_memcpy(m->tgt.data, it->tgt.data, it->tgt.len);
    m->tgt.len = it->tgt.len;
    return m;
}
