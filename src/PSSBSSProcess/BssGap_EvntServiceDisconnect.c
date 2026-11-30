/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
    char pad04[0x2c - 0x04];
    int maxServiceConnections;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_evnt[] __asm__("s_083694bc");
extern const char s_handle[] __asm__("s_0836649c");
extern const char s_es_device[] __asm__("s_0836940c");
extern const char s_es_handle[] __asm__("s_08369454");
extern const char s_es_create[] __asm__("s_083694d8");
extern const char s_es_append[] __asm__("s_08369510");
extern const char s_es_send[] __asm__("s_08369568");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

int BssGap_EvntServiceDisconnect(const char *device, int handle) __asm__("FUN_081b2c64");

int BssGap_EvntServiceDisconnect(const char *device, int handle)
{
    int ret = 0;
    void *evnt = 0;

    if (device == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_es_device);
    else if (handle <= 0 || bssgap.maxServiceConnections < handle)
        CDispatcher_SendError2Router(bssgap.owner, s_es_handle);
    else if (GCFStruct_CreateEvnt(device, s_evnt, &evnt) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_es_create);
    else if (GCFStruct_AppendIntFV(evnt, s_handle, handle) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_es_append);
    else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, evnt) != 0) {
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(bssgap.owner, s_es_send);
    } else
        ret = 1;
    return ret;
}
