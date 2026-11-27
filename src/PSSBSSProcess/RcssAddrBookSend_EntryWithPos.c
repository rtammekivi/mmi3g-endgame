/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATMap;

struct AbEntryPos {
    unsigned int entryId;
    unsigned int pos;
    int storage;
    char number[82];
    char firstName[41];
    char lastName[41];
    char pad0b0[12];
    unsigned int category;
};

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int AT_HexEncode(char *dst, const char *src) __asm__("FUN_081194bc");
const char *AT_MapLookup(const struct ATMap *m, int key) __asm__("FUN_08119898");
int GRemoteCtrl_Write(struct GRemoteCtrl *grc, const void *data, unsigned int len, int dnl) __asm__("FUN_08107168");
void RcssAddrBookSend_EntryWithPos(struct GRemoteCtrl *grc, struct AbEntryPos *e) __asm__("FUN_08117fd4");

extern const char d_08307d88[] __asm__("d_08307d88");
extern const char msg_abswpParam[] __asm__("s_08306114");
extern const char fmt_cablNumberPos[] __asm__("s_08306148");
extern const char fmt_cablNamePos[] __asm__("s_08306164");
extern const char msg_abswpWrite[] __asm__("s_08306188");

void RcssAddrBookSend_EntryWithPos(struct GRemoteCtrl *grc, struct AbEntryPos *e)
{
    char buf[512];
    char first[644];
    char last[324];
    int len;

    if (e == 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abswpParam);
        return;
    }
    if (StarRec_PAL_strlen(e->number) != 0) {
        AT_HexEncode(first, e->number);
        len = StarRec_PAL_sprintf(buf, fmt_cablNumberPos, e->entryId,
                                  AT_MapLookup((const struct ATMap *)(d_08307d88 + 104), e->storage), first,
                                  e->category);
    } else {
        AT_HexEncode(first, e->firstName);
        AT_HexEncode(last, e->lastName);
        len = StarRec_PAL_sprintf(buf, fmt_cablNamePos, e->entryId, e->pos,
                                  AT_MapLookup((const struct ATMap *)(d_08307d88 + 104), e->storage), first, last,
                                  e->category);
    }
    if (GRemoteCtrl_Write(grc, buf, len, 1) != 0 && grc != 0)
        CDispatcher_SendError2Router(grc->owner->owner, msg_abswpWrite);
}
