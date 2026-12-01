/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_hdrMeta {
    char pad00[0x1c];
    struct wbxml_in maxMsg;
};

struct smlc_hdr {
    char pad00[0x1c];
    struct wbxml_in src;
    void *cred;
    struct smlc_hdrMeta *meta;
    struct wbxml_in tgt;
    struct wbxml_in sessId;
    struct wbxml_in nonce;
    struct wbxml_in resp;
    struct wbxml_in x4c;
    struct wbxml_in srcName;
    struct wbxml_in verDTD;
    struct wbxml_in verProto;
};

extern const char s_ver10[] __asm__("s_082e5f78");
extern const char s_ver11[] __asm__("s_082e5f7c");

unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b) __asm__("FUN_080da1f4");
char *wbxml_StrDup(struct wbxml_in *s, const char *src) __asm__("FUN_080da20c");
int wbxml_StrToUInt(struct wbxml_in *s) __asm__("FUN_080da1ac");
void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
int DataAccess_SmlCheckArgs(void *id, void *user) __asm__("FUN_080d7358");
int sml_SetSession(void *s, void *x) __asm__("FUN_080d7908");

int smlc_SyncHdr(struct smlc_hdr *h) __asm__("FUN_080d9970");

int smlc_SyncHdr(struct smlc_hdr *h)
{
    int fresh = 1;
    int r;
    unsigned short m;

    if (smlc.trace == 0) {
        smlc.trace = 2;
        if (smlc.locUri != 0) {
            internStarRec_PAL_free(smlc.locUri);
            smlc.locUri = 0;
            fresh = 0;
        }
        if ((h->tgt.len != 0 || h->resp.data != 0) && smlc.tgtUri != 0) {
            internStarRec_PAL_free(smlc.tgtUri);
            smlc.tgtUri = 0;
        }
        if (wbxml_StrCmp(&h->verDTD, s_ver10) == 0)
            smlc.flags |= 0x8000;
        else if (wbxml_StrCmp(&h->verDTD, s_ver11) == 0)
            smlc.flags |= 0x10000;
        if (smlc.seq == 0)
            bt_memcpy(smlc.sessId, h->sessId.data, h->sessId.len);
        if (h->meta != 0 && h->meta->maxMsg.len != 0) {
            smlc.max = wbxml_StrToUInt(&h->meta->maxMsg);
            m = smlc.cb->maxMsg;
            if (m != 0 && m < smlc.max)
                smlc.max = m;
        }
        if (fresh) {
            if (smlc.cb->mode <= 3 && (smlc.flags & 0x4000) == 0) {
                if ((r = DataAccess_SmlCheckArgs(smlc.cb, h->resp.data)) != 0) {
                    smlc_StartTimer(510);
                    return r;
                }
                smlc.flags |= 0x4000;
            }
            if (smlc.devInf == 0) {
                smlc.hdrEv.locUri = h->src.data;
                smlc.hdrEv.sessId = h->sessId.data;
                smlc.hdrEv.respUri = h->resp.data;
                smlc.hdrEv.srcName = h->srcName.data;
                smlc.hdrEv.verDTD = h->verDTD.data;
                smlc.hdrEv.verProto = h->verProto.data;
                smlc_Notify(15, 200);
            }
        }
    }
    if (smlc.trace == 2) {
        if (wbxml_StrDup((struct wbxml_in *)&smlc.locUri, h->src.data) == 0)
            return 12;
        smlc.trace++;
    }
    if (smlc.trace == 3) {
        if (h->tgt.len != 0 && wbxml_StrDup((struct wbxml_in *)&smlc.tgtUri, h->tgt.data) == 0)
            return 12;
        smlc.trace++;
    }
    if (smlc.trace == 4) {
        if (smlc.tgtUri == 0 && wbxml_StrDup((struct wbxml_in *)&smlc.tgtUri, h->resp.data) == 0)
            return 12;
        smlc.trace++;
    }
    if (smlc.trace == 5) {
        smlc.trace++;
        if (h->cred != 0 && sml_SetSession(h->cred, h->nonce.data) == 2)
            return 2;
    }
    if (smlc.trace == 6) {
        smlc.trace++;
        if ((smlc.mode & 10) != 0) {
            if (h->cred != 0)
                smlc.pending = 401;
            else
                smlc.pending = 407;
        } else if (h->cred != 0 && (smlc.mode & 0x80) == 0)
            smlc.pending = 212;
        else
            smlc.pending = 200;
    }
    return 0;
}
