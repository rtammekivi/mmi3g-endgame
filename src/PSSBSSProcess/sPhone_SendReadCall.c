/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    long type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct sPhone {
    void *owner;
    char pad04[0x1c - 0x04];
    const char *addr;
    int handle;
    char pad24[0xc70 - 0x24];
    void *callMgr;
    char padc74[0xedc - 0xc74];
    const char *codec;
    char padee0[0xeec - 0xee0];
    const char *dstAddr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendReadCall(void *handle) __asm__("FUN_08121b00");

extern const char msg_srcInit[] __asm__("s_08318cd4");
extern const char msg_srcAddAddr[] __asm__("s_08318d04");
extern const char msg_srcCallId[] __asm__("s_08318d3c");
extern const char id_handle[] __asm__("s_08318514");
extern const char msg_srcHandle[] __asm__("s_08318d78");
extern const char id_codec[] __asm__("s_08318550");
extern const char msg_srcCodec[] __asm__("s_08318db0");
extern const char msg_srcSend[] __asm__("s_08318df0");

int sPhone_SendReadCall(void *handle)
{
    int err = 0;
    struct GCFStruct *gcf = 0;
    struct sPhone *p = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (GCFStruct_Init(&gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_srcInit);
            err = 1;
        } else if (GCFStruct_AddGCFAddr(&gcf->dst, p->addr) != 0
                   || GCFStruct_AddGCFAddr(&gcf->src, p->dstAddr) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_srcAddAddr);
            err = 1;
        } else if (SysCallMgr_GetNextCallId(p->callMgr, &gcf->seq) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_srcCallId);
            err = 1;
        } else {
            gcf->type = 1;
            if (GCFStruct_AppendIntFV(gcf, id_handle, p->handle) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srcHandle);
                err = 1;
            } else if (GCFStruct_AppendIdentFV(gcf, id_codec, p->codec) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srcCodec);
                err = 1;
            } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_srcSend);
                err = 1;
            }
        }
        if (err != 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return err;
}
