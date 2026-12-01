/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct smlc_loc {
    char pad00[8];
    struct wbxml_in uri;
};

struct smlc_mapSrc {
    char pad00[0x20];
    struct smlc_loc *tgt;
    struct smlc_loc *src;
    char pad28[4];
    char luid[1];
};

struct smlc_mapItem {
    char pad00[0x0c];
    char *luid;
    unsigned short luidLen;
    char pad12[0x1c - 0x12];
    char *uri;
    unsigned short uriLen;
};

struct smlc_mapArena {
    char pad00[0x28];
    void *items;
};

struct smlc_mapCtx {
    char pad00[0x10];
    struct smlc_mapArena *arena;
};

extern struct smlc_mapCtx smlc_map __asm__("d_083d4ccc");

unsigned int bt_strlen(const char *s) __asm__("FUN_081d5cac");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");

struct smlc_mapItem *smlc_AddMapItem(struct smlc_mapSrc *s) __asm__("FUN_080c5cd0");

struct smlc_mapItem *smlc_AddMapItem(struct smlc_mapSrc *s)
{
    register struct smlc_mapCtx *m __asm__ ("r11");
    struct wbxml_in *uri;
    struct smlc_mapItem *it;

    if (s->tgt != 0)
        uri = &s->tgt->uri;
    else
        uri = &s->src->uri;
    m = &smlc_map;
    { register int k __asm__ ("r13"); __asm__ ("" : "=r" (k)); __asm__ ("" : "+r" (uri) : "r" (k)); }
    if (wbxml_ArenaGrow((struct wbxml_arena *)m->arena, ((uri->len + 3) & ~3) + 44) == 0)
        return 0;
    it = wbxml_ArenaAllocLink((struct wbxml_arena *)m->arena, 36, &m->arena->items);
    it->luid = wbxml_ArenaAlloc((struct wbxml_arena *)m->arena, 8);
    it->luidLen = bt_strlen(s->luid) + 1;
    bt_memcpy(it->luid, s->luid, it->luidLen);
    it->uri = wbxml_ArenaAlloc((struct wbxml_arena *)m->arena, uri->len);
    it->uriLen = uri->len;
    bt_memcpy(it->uri, uri->data, it->uriLen);
    return it;
}
