/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x1e0 - 0x04];
    void *passkeyList;
};

struct BssGapPasskeyReq {
    void *f00;
    char address[1];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_0835ca98");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_reason[] __asm__("s_0835eb04");
extern const char s_REASON_TIMEOUT[] __asm__("s_0836a774");
extern const char s_tp_ud[] __asm__("s_0836a6b0");
extern const char s_tp_create[] __asm__("s_0836a6dc");
extern const char s_tp_address[] __asm__("s_0836a718");
extern const char s_tp_reason[] __asm__("s_0836a784");
extern const char s_tp_send[] __asm__("s_0836a7dc");
extern const char s_tp_timeout[] __asm__("s_0836a824");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");
int StarRec_LL_remove(void *list, void *item) __asm__("FUN_08046710");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void BssGap_TimeoutPasskeyRequired(struct BssGapPasskeyReq *req) __asm__("FUN_081b39e4");

void BssGap_TimeoutPasskeyRequired(struct BssGapPasskeyReq *req)
{
    void *iter;
    const char *dest;
    const char *address;

    if (req == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_tp_ud);
        return;
    }
    iter = 0;
    address = req->address;
    while ((dest = BssGap_NextEvntDest(&iter, s_evnt)) != 0) {
        void *evnt = 0;

        if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_tp_create);
        else if (GCFStruct_AppendStringFV(evnt, s_address, address) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_tp_address);
        else if (GCFStruct_AppendIdentFV(evnt, s_reason, s_REASON_TIMEOUT) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_tp_reason);
        else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
            GCFStruct_FreeGCFStruct(evnt);
            CDispatcher_SendError2Router(bssgap.owner, s_tp_send);
        }
    }
    if (StarRec_LL_remove(bssgap.passkeyList, req) == 0)
        internStarRec_PAL_free(req);
    CDispatcher_SendError2Router(bssgap.owner, s_tp_timeout);
}
