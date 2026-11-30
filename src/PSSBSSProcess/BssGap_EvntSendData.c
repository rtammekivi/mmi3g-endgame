/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x58 - 0x04];
    void *sendData;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_0835ca34");
extern const char s_ed_empty[] __asm__("s_0836a270");
extern const char s_ed_create[] __asm__("s_0836a290");
extern const char s_ed_append[] __asm__("s_0836a2c0");
extern const char s_ed_send[] __asm__("s_0836a308");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
const char *BssGap_NextEvntDest(void **iter, const char *name) __asm__("FUN_081b1bbc");

int BssGap_EvntSendData(void) __asm__("FUN_081b3474");

int BssGap_EvntSendData(void)
{
    int ret = 0;
    void *iter;
    void *evnt;
    const char *dest;

    if (bssgap.sendData == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ed_empty);
    else {
        iter = 0;
        dest = BssGap_NextEvntDest(&iter, s_evnt);
        if (dest == 0)
            ret = 1;
        else {
            evnt = 0;
            if (GCFStruct_CreateEvnt(dest, s_evnt, &evnt) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ed_create);
            else if (GCFStruct_AppendFV(evnt, bssgap.sendData) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_ed_append);
            else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
                GCFStruct_FreeGCFStruct(evnt);
                CDispatcher_SendError2Router(bssgap.owner, s_ed_send);
            } else {
                bssgap.sendData = 0;
                ret = 1;
            }
        }
    }
    return ret;
}
