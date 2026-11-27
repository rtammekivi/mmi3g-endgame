/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct DataAccess {
    void *owner;
    char pad4[0x90 - 4];
    void *sysCallMgr;
    char pad94[0x98 - 0x94];
    const char *srcAddr;
    char pad9c[0xd8 - 0x9c];
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Codec_toStr(int v, const char **out) __asm__("FUN_08062670");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");

extern const char msg_codecFailed[] __asm__("s_082d9d8c");
extern const char msg_initFailed[] __asm__("s_082d9de4");
extern const char msg_destFailed[] __asm__("s_082d9e24");
extern const char msg_srcFailed[] __asm__("s_082d9e74");
extern const char msg_callIdFailed[] __asm__("s_082d9ec4");
extern const char id_handle[] __asm__("s_082d9f10");
extern const char msg_handleFailed[] __asm__("s_082d9f18");
extern const char id_codec[] __asm__("s_082d9f64");
extern const char msg_identFailed[] __asm__("s_082d9f6c");
extern const char msg_sendFailed[] __asm__("s_082d9fbc");

int DataAccess_BssServiceRead_SendCall(struct DataAccess *da, int codec, const char *pSysCallName)
{
    int ret = 0;
    struct GCFStruct *gcf = 0;
    const char *codecStr = 0;

    if (da == 0)
        ret = 1;
    else if (pSysCallName == 0)
        ret = 1;
    else if (da->owner == 0)
        ret = 1;
    else if (Codec_toStr(codec, &codecStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_codecFailed);
    } else if (GCFStruct_Init(&gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_initFailed);
    } else {
        gcf->type = 1;
        if (GCFStruct_AddGCFAddr(&gcf->dst, pSysCallName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_destFailed);
        } else if (GCFStruct_AddGCFAddr(&gcf->src, da->srcAddr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_srcFailed);
        } else if (SysCallMgr_GetNextCallId(da->sysCallMgr, &gcf->seq) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_callIdFailed);
        } else if (GCFStruct_AppendIntFV(gcf, id_handle, da->handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_handleFailed);
        } else if (GCFStruct_AppendIdentFV(gcf, id_codec, codecStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_identFailed);
        } else if (CDispatcher_SendGCFStruct2Router(da->owner, gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_sendFailed);
        }
        if (ret != 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return ret;
}
