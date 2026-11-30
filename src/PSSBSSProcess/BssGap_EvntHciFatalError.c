/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_0835cb4c");
extern const char s_ef_create[] __asm__("s_0836a63c");
extern const char s_ef_send[] __asm__("s_0836a670");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");

int BssGap_EvntHciFatalError(void) __asm__("FUN_081b391c");

int BssGap_EvntHciFatalError(void)
{
    int ret = 1;
    void *iter = 0;
    const char *dest;

    while ((dest = BssGap_NextEvntDest(&iter, s_evnt)) != 0) {
        void *evnt = 0;
        int ok = 0;

        if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_ef_create);
        else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
            GCFStruct_FreeGCFStruct(evnt);
            CDispatcher_SendError2Router(bssgap.owner, s_ef_send);
        } else
            ok = 1;
        ret = ret && ok;
    }
    return ret;
}
