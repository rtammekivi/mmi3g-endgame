/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_pair {
    struct wbxml_in a;
    struct wbxml_in b;
};

struct smlc_alMeta {
    struct smlc_pair *tgt;
    char pad04[0x24 - 0x04];
    struct wbxml_in next;
    char pad2c[0x3c - 0x2c];
    struct wbxml_in last;
};

struct smlc_alItem {
    char pad00[0x1c];
    struct smlc_alMeta *meta;
    struct smlc_pair *src;
    struct smlc_pair *tgt;
};

struct smlc_alertEl {
    struct wbxml_arena a;
    char pad16[0x1c - sizeof(struct wbxml_arena)];
    struct wbxml_in cmdId;
    char pad24[0x28 - 0x24];
    struct wbxml_in data;
    struct smlc_alItem *item;
};

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");

struct smlc_alertEl *smlc_BuildAlert(unsigned char type) __asm__("FUN_080c5870");

struct smlc_alertEl *smlc_BuildAlert(unsigned char type)
{
    struct smlc_alertEl *el;
    unsigned int code;

    el = (struct smlc_alertEl *)wbxml_PktAlloc(60, 200);
    if (el == 0)
        return 0;
    el->a.kind = 25;
    el->a.flags = 15;
    el->item = wbxml_ArenaAlloc(&el->a, 52);
    el->item->meta = wbxml_ArenaAlloc(&el->a, 76);
    el->item->meta->tgt = wbxml_ArenaAlloc(&el->a, 16);
    el->item->src = wbxml_ArenaAlloc(&el->a, 16);
    el->item->tgt = wbxml_ArenaAlloc(&el->a, 16);
    code = type + 200;
    if (smlc.cfg->srcName != 0) {
        el->item->meta->tgt->a.data = (char *)smlc.cfg->srcName;
        el->item->meta->tgt->a.len = bt_os_strlen(el->item->meta->tgt->a.data) + 1;
    } else if (type == 0)
        code = 201;
    if (smlc.cb->mode == 2 && smlc.state == 2) {
        if (type <= 1)
            code = 206;
        else
            code = 206 - 1 + type;
        el->item->meta->last.data = (char *)smlc.cfg->alertData;
        el->item->meta->last.len = bt_os_strlen(el->item->meta->last.data) + 1;
    }
    el->item->meta->tgt->b.data = (char *)smlc.cfg->srcUri;
    if (el->item->meta->tgt->b.data != 0)
        el->item->meta->tgt->b.len = bt_os_strlen(el->item->meta->tgt->b.data) + 1;
    el->item->src->b.data = (char *)smlc.cfg->verDTD;
    el->item->src->b.len = bt_os_strlen(el->item->src->b.data) + 1;
    if (smlc.cfg->verProto != 0) {
        el->item->tgt->b.data = (char *)smlc.cfg->verProto;
        el->item->tgt->b.len = bt_os_strlen(el->item->tgt->b.data) + 1;
    } else if ((smlc.opts & 1) && smlc.cb->mode == 2 && smlc.state == 2) {
        el->item->tgt->b.data = (char *)smlc.cfg->verDTD;
        el->item->tgt->b.len = bt_os_strlen(el->item->tgt->b.data) + 1;
    }
    el->item->meta->next.data = wbxml_ArenaAlloc(&el->a, 11);
    wbxml_StrSetUInt(&el->item->meta->next, smlc.cfg->alertNext);
    el->data.data = wbxml_ArenaAlloc(&el->a, 4);
    wbxml_StrSetUInt(&el->data, code);
    el->data.len--;
    el->cmdId.data = wbxml_ArenaAlloc(&el->a, 6);
    wbxml_StrSetUInt(&el->cmdId, smlc.cmdId);
    smlc.cfg->lastCmdId = smlc.cmdId;
    smlc.cmdId++;
    return el;
}
