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
    int f8;
    int pending;
};

struct DataAccess {
    void *owner;
    char pad4[0x90 - 4];
    void *sysCallMgr;
    char pad94[0x98 - 0x94];
    const char *srcAddr;
    char pad9c[0x158 - 0x9c];
    struct DataAccess_state *state;
};

struct PBAP_PullParam {
    int btHandle;
    const char *pObjectName;
    int maxCount;
    int vcOffset;
    const char *vcFilter;
    int vcFormat;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssPbapFormat_toStr(int v, const char **out) __asm__("FUN_080626e0");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DataAccess_BssPBAP_PullPhoneBook_SendCall(struct DataAccess *da, const char *pSysCallName,
                                              struct PBAP_PullParam *pCallParam) __asm__("FUN_080bb3c4");

extern const char msg_badSysCallName[] __asm__("s_082da9d4");
extern const char msg_badCallParam[] __asm__("s_082daa24");
extern const char msg_initFailed[] __asm__("s_082daa74");
extern const char msg_destFailed[] __asm__("s_082daabc");
extern const char msg_srcFailed[] __asm__("s_082dab14");
extern const char msg_callIdFailed[] __asm__("s_082dab68");
extern const char id_handle[] __asm__("s_082d9f10");
extern const char msg_handleFailed[] __asm__("s_082dabb8");
extern const char id_name[] __asm__("s_082da92c");
extern const char msg_nameFailed[] __asm__("s_082dac10");
extern const char id_maxCount[] __asm__("s_082dac68");
extern const char msg_maxCountFailed[] __asm__("s_082dac74");
extern const char id_startOffset[] __asm__("s_082daccc");
extern const char msg_offsetFailed[] __asm__("s_082dacd8");
extern const char id_filter[] __asm__("s_082dad30");
extern const char msg_filterFailed[] __asm__("s_082dad38");
extern const char msg_versionFailed[] __asm__("s_082dad90");
extern const char id_format[] __asm__("s_082dadf4");
extern const char msg_formatFailed[] __asm__("s_082dadfc");
extern const char msg_sendFailed[] __asm__("s_082dae54");

int DataAccess_BssPBAP_PullPhoneBook_SendCall(struct DataAccess *da, const char *pSysCallName,
                                              struct PBAP_PullParam *pCallParam)
{
    int ret = 0;
    struct GCFStruct *gcf = 0;
    const char *format = 0;

    if (da == 0)
        ret = 1;
    else if (da->owner == 0)
        ret = 1;
    else if (pSysCallName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badSysCallName);
    } else if (pCallParam == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badCallParam);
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
        } else if (GCFStruct_AppendIntFV(gcf, id_handle, pCallParam->btHandle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_handleFailed);
        } else if (GCFStruct_AppendStringFV(gcf, id_name, pCallParam->pObjectName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_nameFailed);
        } else if (GCFStruct_AppendIntFV(gcf, id_maxCount, pCallParam->maxCount) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_maxCountFailed);
        } else if (GCFStruct_AppendIntFV(gcf, id_startOffset, pCallParam->vcOffset) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_offsetFailed);
        } else if (GCFStruct_AppendStringFV(gcf, id_filter, pCallParam->vcFilter) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_filterFailed);
        } else if (BssPbapFormat_toStr(pCallParam->vcFormat, &format) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_versionFailed);
        } else if (GCFStruct_AppendIdentFV(gcf, id_format, format) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_formatFailed);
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
