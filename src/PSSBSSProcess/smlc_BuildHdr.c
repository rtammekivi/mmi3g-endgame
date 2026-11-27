/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_memInfo {
    int shared;
    struct wbxml_in freeMem;
    struct wbxml_in freeId;
};

struct smlc_meta {
    char pad00[4];
    struct smlc_memInfo *mem;
};

struct smlc_hdrEl {
    struct wbxml_arena a;
    char pad16[0x1c - sizeof(struct wbxml_arena)];
    struct wbxml_in msgId;
    char pad24[0x28 - 0x24];
    struct smlc_meta *meta;
    char pad2c[0x34 - 0x2c];
    struct wbxml_in verDTD;
    char pad3c[0x44 - 0x3c];
    struct wbxml_in verProto;
};

extern struct smlc_hdrEl smlc_hdr __asm__("d_083d4d7c");
extern char smlc_hdrMsgId[] __asm__("d_083d4de8");

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");

struct smlc_hdrEl *smlc_BuildHdr(unsigned char flags) __asm__("FUN_080c5720");

struct smlc_hdrEl *smlc_BuildHdr(unsigned char flags)
{
    struct smlc_hdrEl *h = &smlc_hdr;
    struct smlc_meta *meta;
    struct smlc_memInfo *mem;

    if (h->a.flags & 4)
        return 0;
    if (smlc.cfg->noMeta == 0 && smlc.cfg->maxMsg != 0) {
        if (wbxml_ArenaGrow(&h->a, 120) == 0)
            return 0;
    }
    h->a.kind = 21;
    h->a.flags = flags;
    if (flags & 1) {
        h->msgId.data = smlc_hdrMsgId;
        wbxml_StrSetUInt(&h->msgId, smlc.cmdId);
        smlc.cmdId++;
        h->verDTD.data = (char *)smlc.cfg->verDTD;
        h->verDTD.len = bt_os_strlen(h->verDTD.data) + 1;
        if (smlc.cfg->verProto != 0) {
            h->verProto.data = (char *)smlc.cfg->verProto;
            h->verProto.len = bt_os_strlen(h->verProto.data) + 1;
        }
        if (smlc.cfg->noMeta == 0 && smlc.cfg->maxMsg != 0) {
            meta = wbxml_ArenaAlloc(&h->a, 76);
            h->meta = meta;
            meta->mem = wbxml_ArenaAlloc(&h->a, 20);
            mem = h->meta->mem;
            mem->freeMem.data = wbxml_ArenaAlloc(&h->a, 11);
            wbxml_StrSetUInt(&h->meta->mem->freeMem, smlc.cfg->maxMsgSize);
            mem = h->meta->mem;
            mem->freeId.data = wbxml_ArenaAlloc(&h->a, 11);
            wbxml_StrSetUInt(&h->meta->mem->freeId, smlc.cfg->maxObjSize);
            if (smlc.cfg->sharedMem != 0)
                h->meta->mem->shared = 1;
        }
    }
    h->a.flags |= 4;
    return h;
}
