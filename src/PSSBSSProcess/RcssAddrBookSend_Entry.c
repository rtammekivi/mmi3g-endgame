/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATMap;

struct AbEntry {
    unsigned int entryId;
    unsigned int hash;
    int storage;
    char number[82];
    char firstName[41];
    char lastName[41];
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
const char *AT_MapLookup(const struct ATMap *m, int key) __asm__("FUN_08119898");
int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");
void RcssAddrBookSend_Entry(struct GRemoteCtrl *grc, struct AbEntry *e) __asm__("FUN_08117ed0");

extern const char d_08307d88[] __asm__("d_08307d88");
extern const char msg_abseParam[] __asm__("s_0830607c");
extern const char fmt_cablNumber[] __asm__("s_083060a8");
extern const char fmt_cablName[] __asm__("s_083060c0");
extern const char msg_abseWrite[] __asm__("s_083060e0");

void RcssAddrBookSend_Entry(struct GRemoteCtrl *grc, struct AbEntry *e)
{
    char buf[512];
    char first[644];
    char last[324];
    int len;

    if (e == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abseParam);
        return;
    }
    if (StarRec_PAL_strlen(e->number) != 0) {
        AT_HexEncode(first, e->number);
        len = StarRec_PAL_sprintf(buf, fmt_cablNumber, e->entryId,
                                  AT_MapLookup((const struct ATMap *)(d_08307d88 + 104), e->storage), first);
    } else {
        AT_HexEncode(first, e->firstName);
        AT_HexEncode(last, e->lastName);
        len = StarRec_PAL_sprintf(buf, fmt_cablName, e->entryId, e->hash,
                                  AT_MapLookup((const struct ATMap *)(d_08307d88 + 104), e->storage), first, last);
    }
    if (GRemoteCtrl_Write(grc, buf, len, 1) != 0 && grc != 0)
        CDispatcher_SendError2Router(grc->owner->owner, msg_abseWrite);
}
