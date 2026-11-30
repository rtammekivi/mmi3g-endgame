/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_hdrCred {
    struct wbxml_in type;
    struct wbxml_in format;
    struct wbxml_in data;
};

struct smlc_hdrMem {
    char pad00[0x0c];
    struct wbxml_in maxObj;
};

struct smlc_hdrMeta {
    char pad00[4];
    struct smlc_hdrMem *mem;
    char pad08[0x1c - 0x08];
    struct wbxml_in maxMsg;
};

struct smlc_syncHdr {
    struct wbxml_arena a;
    char pad16[0x1c - sizeof(struct wbxml_arena)];
    struct wbxml_in msgId;
    struct smlc_hdrCred *cred;
    struct smlc_hdrMeta *meta;
    char pad2c[0x34 - 0x2c];
    struct wbxml_in sessId;
    struct wbxml_in user;
    struct wbxml_in srcUri;
    char pad4c[0x54 - 0x4c];
    struct wbxml_in tgtUri;
    struct wbxml_in verDTD;
    struct wbxml_in verProto;
};

extern struct smlc_syncHdr smlc_syncHdr __asm__("d_083d4d7c");
extern const char smlc_verDTD[] __asm__("s_082e5f18");
extern const char smlc_verDM[] __asm__("s_082e5f1c");
extern const char smlc_verSyncML[] __asm__("s_082e5f24");

unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
void wbxml_StrSetUInt(struct wbxml_in *s, unsigned int v) __asm__("FUN_080da144");

struct smlc_syncHdr *smlc_BuildSyncHdr(void) __asm__("FUN_080d893c");

struct smlc_syncHdr *smlc_BuildSyncHdr(void)
{
    struct smlc_syncHdr *h = &smlc_syncHdr;
    unsigned short size;

    if (h->a.flags & 4)
        return 0;
    size = 112;
    if (smlc.mode & 1)
        size += 24;
    if (smlc.cb->maxObj != 0 && smlc.msgId == 1)
        size += 32;
    if (wbxml_ArenaGrow(&h->a, size) == 0)
        return 0;
    h->a.kind = 16;
    h->a.flags = 3;
    if ((smlc.mode & 0x11) == 1) {
        h->cred = wbxml_ArenaAlloc(&h->a, 24);
        if (smlc.cred->user != 0) {
            h->cred->format.data = smlc.cred->user;
            h->cred->format.len = bt_os_strlen(h->cred->format.data) + 1;
        }
        h->cred->type.data = smlc.cred->type;
        h->cred->type.len = bt_os_strlen(h->cred->type.data) + 1;
        h->cred->data.data = smlc.cred->nonce;
        h->cred->data.len = smlc.cred->noncelen;
        h->user.data = smlc.cred->data;
        h->user.len = bt_os_strlen(smlc.cred->data) + 1;
    }
    h->msgId.data = wbxml_ArenaAlloc(&h->a, 6);
    wbxml_StrSetUInt(&h->msgId, smlc.msgId);
    smlc.msgId++;
    h->sessId.data = wbxml_ArenaAlloc(&h->a, 6);
    if (smlc.seq == 0) {
        h->sessId.len = bt_os_strlen(smlc.sessId) + 1;
        bt_memcpy(h->sessId.data, smlc.sessId, h->sessId.len);

    } else {
        wbxml_StrSetUInt(&h->sessId, smlc.seq);
    }
    h->srcUri.data = (char *)smlc.cb->name;
    h->srcUri.len = bt_os_strlen(h->srcUri.data) + 1;
    h->tgtUri.data = smlc.tgtUri;
    h->tgtUri.len = smlc.tgtUriLen;
    h->verDTD.data = (char *)smlc_verDTD;
    h->verDTD.len = bt_os_strlen(h->verDTD.data) + 1;
    h->meta = wbxml_ArenaAlloc(&h->a, 76);
    h->meta->maxMsg.data = wbxml_ArenaAlloc(&h->a, 6);
    wbxml_StrSetUInt(&h->meta->maxMsg, smlc.cb->maxSize);
    if (smlc.cb->maxObj != 0 && smlc.msgId == 2) {
        h->meta->mem = wbxml_ArenaAlloc(&h->a, 20);
        h->meta->mem->maxObj.data = wbxml_ArenaAlloc(&h->a, 11);
        wbxml_StrSetUInt(&h->meta->mem->maxObj, smlc.cb->maxObj);
    }
    if (smlc.cb->mode == 4)
        h->verProto.data = (char *)smlc_verDM;
    else
        h->verProto.data = (char *)smlc_verSyncML;
    h->verProto.len = bt_os_strlen(h->verProto.data) + 1;
    h->a.flags |= 4;
    return h;
}
