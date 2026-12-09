/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_itemSub {
    struct smlc_itemSub *next;
    unsigned char flags;
    char pad05[3];
    char *src;
    char *tgt;
    char *format;
    char *type;
    char *mark;
    int size;
    unsigned short ref;
};

struct smlc_itemSrc {
    struct dl link;
    unsigned char cmd;
    char pad09[3];
    void *data;
    struct smlc_itemSub sub;
    char cmdId[8];
    char *target;
};

struct smlc_itemLoc {
    char pad00[8];
    struct wbxml_in s;
};

struct smlc_itemMeta {
    char pad00[0x0c];
    struct wbxml_in type;
    struct wbxml_in mark;
    char pad1c[0x3c - 0x1c];
    struct wbxml_in format;
    char pad44[0x4c - 0x44];
};

struct smlc_itemOut {
    void *next;
    unsigned char flags;
    char pad05[0x0c - 0x05];
    int size;
    unsigned short __attribute__((may_alias)) ref;
    char pad12[0x1c - 0x12];
    struct smlc_itemMeta *meta;
    struct smlc_itemLoc *src;
    struct smlc_itemLoc *tgt;
};

struct smlc_itemPkt {
    struct wbxml_arena a;
    char pad16[0x1c - sizeof(struct wbxml_arena)];
    struct wbxml_in cmdId;
    char pad24[0x28 - 0x24];
    union {
        struct {
            void *list;
            struct wbxml_in data;
            struct smlc_itemMeta *meta;
        } put;
        struct {
            struct wbxml_in data;
            void *list;
            struct smlc_itemMeta *meta;
            struct wbxml_in loc;
        } res;
        struct {
            void *list;
        } del;
        struct {
            struct wbxml_in num;
            void *list;
        } alert;
    } u;
};

struct smlc_putView {
    char pad00[0x28];
    void *list;
    struct wbxml_in data;
    void *meta;
};

extern struct smlc_itemMeta smlc_devInfMeta __asm__("d_083b7075+3263");
extern const char s_devInfType[] __asm__("s_082e5f34");

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");

struct smlc_itemPkt *smlc_ItemCreate(struct smlc_itemSrc *n) __asm__("FUN_080d8f44");

struct smlc_itemPkt *smlc_ItemCreate(struct smlc_itemSrc *n)
{
    unsigned short size = 0;
    struct smlc_itemPkt *pkt = 0;
    void **list = 0;
    struct smlc_itemSub *s;
    struct smlc_itemOut *it;
    void *data;

    for (s = &n->sub; s != 0; s = s->next) {
        size += 52;
        if (n->sub.src != 0)
            size += 16;
        if (n->sub.tgt != 0)
            size += 16;
        if (n->sub.type != 0 || n->sub.format != 0 || n->sub.mark != 0)
            size += 76;
    }
    switch (n->cmd) {
    case 0x23:
        pkt = (struct smlc_itemPkt *)wbxml_PktAlloc(84, size);
        break;
    case 0x1c:
    case 0x21:
    case 0x2b:
        pkt = (struct smlc_itemPkt *)wbxml_PktAlloc(56, size);
        break;
    case 0x19:
        pkt = (struct smlc_itemPkt *)wbxml_PktAlloc(60, size + 4);
        break;
    }
    if (pkt == 0)
        return 0;
    switch (n->cmd) {
    case 0x1c:
        pkt->a.kind = 0x1c;
        list = &pkt->u.put.list;
        smlc_devInfMeta.format.data = (char *)s_devInfType;
        smlc_devInfMeta.format.len = 36;
        data = n->data;
        ((struct smlc_putView *)pkt)->meta = &smlc_devInfMeta;
        if (data != 0) {
            pkt->u.put.data.data = (char *)data;

            pkt->u.put.data.len = bt_os_strlen(pkt->u.put.data.data) + 1;
        }
        break;
    case 0x21:
        pkt->a.kind = 0x21;
        list = &pkt->u.put.list;
        smlc_devInfMeta.format.data = (char *)s_devInfType;
        smlc_devInfMeta.format.len = 36;
        data = n->data;
        ((struct smlc_putView *)pkt)->meta = &smlc_devInfMeta;
        if (data != 0) {
            pkt->u.put.data.data = (char *)data;

            pkt->u.put.data.len = bt_os_strlen(pkt->u.put.data.data) + 1;
        }
        break;
    case 0x23:
        pkt->a.kind = 0x23;
        list = &pkt->u.res.list;
        pkt->u.res.data.data = n->target;
        pkt->u.res.data.len = bt_os_strlen(pkt->u.res.data.data) + 1;
        smlc_devInfMeta.format.data = (char *)s_devInfType;
        smlc_devInfMeta.format.len = 36;
        pkt->u.res.meta = &smlc_devInfMeta;
        pkt->u.res.loc.data = (char *)smlc.locUri;
        pkt->u.res.loc.len = smlc.locUriLen;
        break;
    case 0x2b:
        pkt->a.kind = 0x2b;
        list = &pkt->u.del.list;
        break;
    case 0x19:
        pkt->a.kind = 0x19;
        pkt->u.alert.num.data = wbxml_ArenaAlloc(&pkt->a, 4);
        wbxml_StrSetUInt(&pkt->u.alert.num, 1226);
        pkt->u.alert.num.len--;
        list = &pkt->u.alert.list;
        break;
    }
    pkt->cmdId.data = n->cmdId;
    wbxml_StrSetUInt(&pkt->cmdId, smlc.cmdId);
    smlc.cmdId++;
    for (s = &n->sub; s != 0; s = s->next) {
        it = wbxml_ArenaAllocLink(&pkt->a, 52, list);
        if (s->src != 0) {
            it->src = wbxml_ArenaAlloc(&pkt->a, 16);
            it->src->s.data = s->src;
            it->src->s.len = bt_os_strlen(it->src->s.data) + 1;
        }
        if (s->tgt != 0) {
            it->tgt = wbxml_ArenaAlloc(&pkt->a, 16);
            it->tgt->s.data = s->tgt;
            it->tgt->s.len = bt_os_strlen(it->tgt->s.data) + 1;
        }
        if (s->type != 0 || s->format != 0 || s->mark != 0) {
            it->meta = wbxml_ArenaAlloc(&pkt->a, 76);
            if (s->type != 0) {
                it->meta->type.data = s->type;
                it->meta->type.len = bt_os_strlen(it->meta->type.data) + 1;
            }
            if (s->format != 0) {
                it->meta->format.data = s->format;
                it->meta->format.len = bt_os_strlen(it->meta->format.data) + 1;
            }
            if (s->mark != 0) {
                it->meta->mark.data = s->mark;
                it->meta->mark.len = bt_os_strlen(it->meta->mark.data) + 1;
            }
        }
        it->flags = s->flags;
        it->size = s->size;
        it->ref = s->ref;
    }
    pkt->a.flags = 15;
    return pkt;
}
