/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_pair {
    struct wbxml_in a;
    struct wbxml_in b;
};

struct smlc_chItem {
    char pad00[0x20];
    struct smlc_pair *src;
    struct smlc_pair *tgt;
};

struct smlc_chalEl {
    struct wbxml_arena a;
    char pad16[0x18 - sizeof(struct wbxml_arena)];
    unsigned char flags;
    char pad19[0x1c - 0x19];
    struct wbxml_in cmdId;
    char pad24[0x28 - 0x24];
    struct wbxml_in data;
    struct smlc_chItem *item;
};

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");

struct smlc_chalEl *smlc_BuildChal(unsigned short code) __asm__("FUN_080d8b74");

struct smlc_chalEl *smlc_BuildChal(unsigned short code)
{
    struct smlc_chalEl *el;
    unsigned short size;
    unsigned short n;

    size = 200;
    if (code == 1225 || code == 223)
        size += (bt_os_strlen(smlc.authNonce) + 4) & ~3;
    el = (struct smlc_chalEl *)wbxml_PktAlloc(60, size);
    if (el == 0)
        return 0;
    el->a.kind = 25;
    el->a.flags = 15;
    el->item = wbxml_ArenaAlloc(&el->a, 52);
    el->item->src = wbxml_ArenaAlloc(&el->a, 16);
    el->item->tgt = wbxml_ArenaAlloc(&el->a, 16);
    switch (code) {
    case 222:
        el->item->src->b.data = (char *)smlc.cb->name;
        el->item->src->b.len = bt_os_strlen(el->item->src->b.data) + 1;
        el->item->tgt->b.data = (char *)smlc.cb->uri;
        el->item->tgt->b.len = bt_os_strlen(el->item->tgt->b.data) + 1;
        el->flags |= 1;
        break;
    case 223:
    case 1225:
        __asm__ volatile ("" : : "r" (size));
        n = bt_os_strlen(smlc.authNonce) + 1;
        if (smlc.flags & 0x2000) {
            el->item->src->b.data = wbxml_ArenaAlloc(&el->a, n);
            bt_memcpy(el->item->src->b.data, smlc.authNonce, n);
            el->item->src->b.len = n;
            el->item->tgt = 0;
        } else {
            el->item->tgt->b.data = wbxml_ArenaAlloc(&el->a, n);
            bt_memcpy(el->item->tgt->b.data, smlc.authNonce, n);
            el->item->tgt->b.len = n;
            el->item->src = 0;
        }
        el->flags |= 1;
        break;
    }
    el->cmdId.data = wbxml_ArenaAlloc(&el->a, 6);
    wbxml_StrSetUInt(&el->cmdId, smlc.cmdId);
    smlc.cmdId++;
    el->data.data = wbxml_ArenaAlloc(&el->a, 4);
    wbxml_StrSetUInt(&el->data, code);
    el->data.len--;
    return el;
}
