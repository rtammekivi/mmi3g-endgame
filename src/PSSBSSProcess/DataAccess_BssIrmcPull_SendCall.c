/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct DataAccess_state {
    int f0;
    int f4;
    int pending;
};

struct DataAccess {
    void *owner;
    char pad4[0x4c - 4];
    int codec;
    char pad50[0x90 - 0x50];
    void *sysCallMgr;
    char pad94[0x98 - 0x94];
    const char *srcAddr;
    char pad9c[0xd8 - 0x9c];
    int handle;
    char paddc[0x108 - 0xdc];
    const char *pSysCallName;
    char pad10c[0x148 - 0x10c];
    struct DataAccess_state *state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Codec_toStr(int v, const char **out) __asm__("FUN_08062670");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DataAccess_BssIrmcPull_SendCall(struct DataAccess *da, const char *pObjectName) __asm__("FUN_080bb234");

extern const char msg_badObjectName[] __asm__("s_082da6e0");
extern const char msg_badSysCallName[] __asm__("s_082da724");
extern const char msg_codecFailed[] __asm__("s_082da76c");
extern const char msg_initFailed[] __asm__("s_082da7c4");
extern const char msg_destFailed[] __asm__("s_082da800");
extern const char msg_srcFailed[] __asm__("s_082da84c");
extern const char msg_callIdFailed[] __asm__("s_082da898");
extern const char id_handle[] __asm__("s_082d9f10");
extern const char msg_handleFailed[] __asm__("s_082da8e0");
extern const char id_name[] __asm__("s_082da92c");
extern const char msg_nameFailed[] __asm__("s_082da934");
extern const char msg_sendFailed[] __asm__("s_082da984");

int DataAccess_BssIrmcPull_SendCall(struct DataAccess *da, const char *pObjectName)
{
    int ret = 0;
    struct GCFStruct *gcf = 0;
    const char *codec = 0;

    if (da == 0)
        ret = 1;
    else if (da->owner == 0)
        ret = 1;
    else if (pObjectName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badObjectName);
    } else if (da->pSysCallName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badSysCallName);
    } else if (Codec_toStr(da->codec, &codec) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_codecFailed);
    } else if (GCFStruct_Init(&gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_initFailed);
    } else {
        gcf->type = 1;
        if (GCFStruct_AddGCFAddr(&gcf->dst, da->pSysCallName) != 0) {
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
        } else if (GCFStruct_AppendStringFV(gcf, id_name, pObjectName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_nameFailed);
        } else if (CDispatcher_SendGCFStruct2Router(da->owner, gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_sendFailed);
        }
        da->state->pending = 1;
        if (ret != 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return ret;
}
