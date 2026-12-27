/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_stPair {
    struct wbxml_in a;
    struct wbxml_in b;
};

struct smlc_stMeta {
    char pad00[0x34];
    struct wbxml_in next;
    char pad3c[0x3c - 0x3c];
    struct wbxml_in last;
};

struct smlc_stItem {
    char pad00[4];
    unsigned char hasChal;
    char pad05[0xc - 5];
    struct smlc_stItem *chalData;
    unsigned short chalLen;
    char pad12[2];
    char pad14[0x1c - 0x14];
    struct smlc_stMeta *meta;
    struct smlc_stPair *ref;
};

struct smlc_statusEl {
    struct wbxml_arena a;
    char pad16[0x1c - sizeof(struct wbxml_arena)];
    struct wbxml_in cmdId;
    char pad24[0x28 - 0x24];
    struct smlc_stItem *item;
    char pad2c[0x30 - 0x2c];
    struct smlc_cfg *cfg;
};


unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");
unsigned short DB_RecordOp(void *rec) __asm__("FUN_080d73f8");

struct smlc_statusEl *smlc_BuildStatus(struct smlc_cmdRef *ref, unsigned char type) __asm__("FUN_080c5a44");

struct smlc_statusEl *smlc_BuildStatus(struct smlc_cmdRef *ref, unsigned char type)
{
    struct smlc_statusEl *el;

    if (smlc.itemStatus == 0) {
        if (type != 23) {
            smlc.cmdDone = 0;
            smlc.stRef = ref;
            smlc.stCfg = smlc.cfg;
            smlc.cmd = 0;
            if (smlc.auth != 0)
                smlc.stNonce = smlc.auth->nonce;
            smlc.itemStatus = DB_RecordOp(&smlc.cmd);
        } else
            smlc.itemStatus = 200;
    }
    if (smlc.itemStatus == 101) {
        smlc.flags |= 0x4000008;
        return 0;
    }
    if (smlc.itemStatus != 200) {
        ref->status = smlc.itemStatus;
        return 0;
    }
    el = (struct smlc_statusEl *)wbxml_PktAlloc(52, 164);
    if (el == 0) {
        smlc.itemStatus = 12;
        return 0;
    }
    el->a.kind = type;
    el->a.flags = 15;
    el->cmdId.data = wbxml_ArenaAlloc(&el->a, 6);
    wbxml_StrSetUInt(&el->cmdId, smlc.cmdId);
    ref->status = smlc.cmdId++;
    el->item = wbxml_ArenaAlloc(&el->a, 52);
    el->item->ref = wbxml_ArenaAlloc(&el->a, 16);
    el->item->ref->b.data = ref->id;
    el->item->ref->b.len = bt_os_strlen(el->item->ref->b.data) + 1;
    if (type != 23) {
        if (type != 53) {
            if (smlc.chalLen != 0) {
                el->item->hasChal = 1;
                el->item->chalData = (void *)smlc.chalData;
                el->item->chalLen = smlc.chalLen;
            }
            el->cfg = smlc.cfg;
        }
        el->item->meta = wbxml_ArenaAlloc(&el->a, 76);
        el->item->meta->last.data = (char *)smlc.cfg->alertData;
        el->item->meta->last.len = bt_os_strlen(el->item->meta->last.data) + 1;
        if (type != 53) {
            el->item->meta->next.data = wbxml_ArenaAlloc(&el->a, 11);
            wbxml_StrSetUInt(&el->item->meta->next, smlc.chalLen);
        }
    }
    return el;
}
