/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x550 - 0x04];
    char reqAddr[18];
    char reqService[18];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_0835caec");
extern const char s_address[] __asm__("s_0835eeb4");
extern const char s_service[] __asm__("s_08366818");
extern const char s_null_addr[] __asm__("s_0836a864");
extern const char s_null_service[] __asm__("s_0836a8ac");
extern const char s_mismatch[] __asm__("s_0836a8f4");
extern const char s_create[] __asm__("s_0836a958");
extern const char s_append_addr[] __asm__("s_0836a994");
extern const char s_append_service[] __asm__("s_0836a9f0");
extern const char s_send[] __asm__("s_0836aa4c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");

int BssGap_EvntServiceRequestError(const char *addr, const char *service) __asm__("FUN_081b3b04");

int BssGap_EvntServiceRequestError(const char *addr, const char *service)
{
    int ok = 0;
    int sent;
    void *iter;
    void *evnt;
    const char *dest;

    if (addr == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_null_addr);
    else if (service == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_null_service);
    else if (StarRec_PAL_strcmp(bssgap.reqAddr, addr) != 0 || StarRec_PAL_strcmp(bssgap.reqService, service) != 0)
        CDispatcher_SendInfo2Router(bssgap.owner, s_mismatch);
    else {
        iter = 0;
        ok = 1;
        while ((dest = BssGap_NextEvntDest(&iter, s_evnt)) != 0) {
            evnt = 0;
            sent = 0;
            if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_create);
            else if (GCFStruct_AppendStringFV(evnt, s_address, addr) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_addr);
            else if (GCFStruct_AppendStringFV(evnt, s_service, service) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_append_service);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_send);
            } else
                sent = 1;
            ok = ok && sent;
        }
        bssgap.reqAddr[0] = 0;
        bssgap.reqService[0] = 0;
    }
    return ok;
}
