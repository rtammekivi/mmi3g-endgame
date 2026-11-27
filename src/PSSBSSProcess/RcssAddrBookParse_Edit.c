/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATMap;

struct AbCreateNumber {
    char number[44];
    unsigned int numType;
    int cats[13];
};

struct AbCreate {
    unsigned int entryId;
    unsigned int hash;
    int storage;
    char pad0c[94 - 12];
    char firstName[41];
    char lastName[41];
    unsigned int count;
    struct AbCreateNumber *numbers;
    char padb8[0xc0 - 0xb8];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_MapFind(const struct ATMap *m, const char *name) __asm__("FUN_0811affc");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void AT_MaskToList(unsigned int mask, const int *tab, char n, int *out) __asm__("FUN_081178b4");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int RcssAddrBookParse_Edit(struct ATCtx *at, void *args) __asm__("FUN_08118adc");

extern const char d_08307d88[] __asm__("d_08307d88");
extern const char d_083a0907[] __asm__("d_083a0907");
extern const char msg_abeEntryId[] __asm__("s_083068ac");
extern const char msg_abeHash[] __asm__("s_083068f0");
extern const char msg_abeStorage[] __asm__("s_08306930");
extern const char msg_abeFirstName[] __asm__("s_08306978");
extern const char msg_abeLastName[] __asm__("s_083069c0");
extern const char msg_abeCount[] __asm__("s_08306a08");
extern const char msg_abeAlloc[] __asm__("s_08306a50");
extern const char msg_abeNumber[] __asm__("s_08306a88");
extern const char msg_abeNumType[] __asm__("s_08306acc");
extern const char msg_abeCat[] __asm__("s_08306b10");
extern const char msg_abeCommand[] __asm__("s_08306b50");

int RcssAddrBookParse_Edit(struct ATCtx *at, void *args)
{
    struct AbCreate req;
    char storage[4];
    char tmp[324];
    unsigned int len;
    unsigned int cat;
    int ok = 1;
    unsigned int i;
    struct GRemoteCtrl *grc = 0;
    int rc;

    if (at != 0)
        grc = at->grc;
    if (grc == 0)
        return 1;
    StarRec_PAL_memset(&req, 0, sizeof req);
    rc = AT_ParamInt(args, 0, &req.entryId);
    if (rc != 0) {
        if (grc != 0)
            CDispatcher_SendError2Router(grc->owner->owner, msg_abeEntryId);
        ok = 0;
    } else {
        rc = AT_ParamInt(args, 1, &req.hash);
        if (rc != 0) {
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abeHash);
            ok = 0;
        } else {
            rc = AT_ParamString(args, 2, storage, 3, &len);
            if (rc != 0) {
                if (grc != 0)
                    CDispatcher_SendError2Router(grc->owner->owner, msg_abeStorage);
                ok = 0;
            } else {
                req.storage = AT_MapFind((const struct ATMap *)(d_08307d88 + 104), storage);
                rc = AT_ParamString(args, 3, tmp, 321, &len);
                if (rc != 0) {
                    if (grc != 0)
                        CDispatcher_SendError2Router(grc->owner->owner, msg_abeFirstName);
                    ok = 0;
                } else {
                    AT_HexDecode(tmp);
                    StarRec_PAL_strcpy(req.firstName, tmp);
                    rc = AT_ParamString(args, 4, tmp, 321, &len);
                    if (rc != 0) {
                        if (grc != 0)
                            CDispatcher_SendError2Router(grc->owner->owner, msg_abeLastName);
                        ok = 0;
                    } else {
                        AT_HexDecode(tmp);
                        StarRec_PAL_strcpy(req.lastName, tmp);
                        rc = AT_ParamInt(args, 5, &req.count);
                        if (rc != 0) {
                            if (grc != 0)
                                CDispatcher_SendError2Router(grc->owner->owner, msg_abeCount);
                            ok = 0;
                        }
                    }
                }
            }
        }
    }
    if (ok != 0) {
        req.numbers = internStarRec_PAL_calloc(req.count, 100);
        if (req.numbers == 0) {
            if (grc != 0)
                CDispatcher_SendError2Router(grc->owner->owner, msg_abeAlloc);
            ok = 0;
        } else
            StarRec_PAL_memset(req.numbers, 0, req.count * 100);
        for (i = 0; i < req.count; i++) {
            rc = AT_ParamString(args, i * 3 + 6, req.numbers[i].number, 41, &len);
            if (rc != 0) {
                if (grc != 0)
                    CDispatcher_SendError2Router(grc->owner->owner, msg_abeNumber);
                ok = 0;
                break;
            }
            rc = AT_ParamInt(args, i * 3 + 7, &req.numbers[i].numType);
            if (rc != 0) {
                if (grc != 0)
                    CDispatcher_SendError2Router(grc->owner->owner, msg_abeNumType);
                ok = 0;
                break;
            }
            rc = AT_ParamInt(args, i * 3 + 8, &cat);
            if (rc != 0) {
                if (grc != 0)
                    CDispatcher_SendError2Router(grc->owner->owner, msg_abeCat);
                ok = 0;
                break;
            }
            StarRec_PAL_memset(req.numbers[i].cats, 0, sizeof req.numbers[i].cats);
            AT_MaskToList(cat, (const int *)(d_083a0907 + 0xff69), 13, req.numbers[i].cats);
        }
        if (ok != 0) {
            if (GRemoteCtrl_SendCmd(grc, 82, &req, 0) == 0) {
                if (grc != 0)
                    CDispatcher_SendError2Router(grc->owner->owner, msg_abeCommand);
                ok = 0;
            }
        }
    }
    if (req.numbers != 0)
        internStarRec_PAL_free(req.numbers);
    if (rc == 0 && (ok ^ 1))
        rc = 2;
    return AT_Result((struct ATCtx *)grc->link, rc);
}
