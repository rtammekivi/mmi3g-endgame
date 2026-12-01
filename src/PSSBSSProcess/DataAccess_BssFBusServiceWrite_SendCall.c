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
    char pad4[0x48 - 4];
    void *codecMgr;
    char pad4c[0x90 - 0x4c];
    void *sysCallMgr;
    char pad94[0x98 - 0x94];
    const char *srcAddr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Codec_toStr(int v, const char **out) __asm__("FUN_08062670");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen)
    __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_noData[] __asm__("s_082da1f8");
extern const char msg_noName[] __asm__("s_082da240");
extern const char msg_codecFailed[] __asm__("s_082da290");
extern const char msg_initFailed[] __asm__("s_082da2f0");
extern const char msg_destFailed[] __asm__("s_082da334");
extern const char msg_srcFailed[] __asm__("s_082da388");
extern const char msg_callIdFailed[] __asm__("s_082da3dc");
extern const char id_handle[] __asm__("s_082d9f10");
extern const char msg_handleFailed[] __asm__("s_082da42c");
extern const char id_codec[] __asm__("s_082d9f64");
extern const char msg_identFailed[] __asm__("s_082da480");
extern const char msg_encodeFailed[] __asm__("s_082da4d4");
extern const char msg_callocFailed[] __asm__("s_082da534");
extern const char msg_tooSmall[] __asm__("s_082da58c");
extern const char msg_memcpyFailed[] __asm__("s_082da5d4");
extern const char id_data[] __asm__("s_082da62c");
extern const char msg_dataFailed[] __asm__("s_082da634");
extern const char msg_sendFailed[] __asm__("s_082da688");

int DataAccess_BssFBusServiceWrite_SendCall(struct DataAccess *da, int handle, int codec, const char *pData,
                                            int len, const char *pSysCallName) __asm__("FUN_080bafd0");

int DataAccess_BssFBusServiceWrite_SendCall(struct DataAccess *da, int handle, int codec, const char *pData,
                                            const int len, const char *pSysCallName)
{
    int ret = 0;
    const char *codecStr;
    struct GCFStruct *gcf;
    int n;
    char *buf = 0;

    gcf = 0;
    codecStr = 0;
    n = 0;
    if (da == 0)
        ret = 1;
    else if (da->owner == 0)
        ret = 1;
    else if (pData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_noData);
    } else if (pSysCallName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_noName);
    } else if (Codec_toStr(codec, &codecStr) != 0) {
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
        } else if (GCFStruct_AppendIntFV(gcf, id_handle, handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_handleFailed);
        } else if (GCFStruct_AppendIdentFV(gcf, id_codec, codecStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_identFailed);
        } else if (StarRec_StrCodecMgrEncode(da->codecMgr, codecStr, pData, len, 0, &n) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_encodeFailed);
        } else if ((buf = internStarRec_PAL_calloc(n, 1)) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(da->owner, msg_callocFailed);
        } else {
            if (codec == 0) {
                if (StarRec_StrCodecMgrEncode(da->codecMgr, codecStr, pData, len, buf, &n) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(da->owner, msg_encodeFailed);
                }
            } else if ((unsigned int)len > (unsigned int)n) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_tooSmall);
            } else if (StarRec_PAL_memcpy(buf, pData, len) == 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_memcpyFailed);
            }
            if (GCFStruct_AppendStringFV(gcf, id_data, buf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_dataFailed);
            } else if (CDispatcher_SendGCFStruct2Router(da->owner, gcf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_sendFailed);
            }
        }
        if (buf != 0)
            internStarRec_PAL_free(buf);
        if (ret != 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return ret;
}
