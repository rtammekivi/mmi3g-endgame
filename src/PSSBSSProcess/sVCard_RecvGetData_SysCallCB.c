/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct VCard_getDataCtx {
    struct VCard *m;
    void *resp;
    int codec;
    int blockSize;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int Codec_fromStr(const char *s, int *out) __asm__("FUN_0804fe60");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
void VCard_GcfMsgMgr_Call_RecvGetDataCB(void) __asm__("FUN_0804dc58");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_paramError[] __asm__("s_0824806c");
extern const char str_systemError[] __asm__("s_082481f0");
extern const char msg_noCall[] __asm__("s_08248f44");
extern const char msg_badType[] __asm__("s_08248f88");
extern const char msg_respFailed[] __asm__("s_08248fc0");
extern const char key_codec[] __asm__("s_08249014");
extern const char msg_codecFailed[] __asm__("s_0824901c");
extern const char msg_codecIdFailed[] __asm__("s_08249070");
extern const char key_blockSize[] __asm__("s_082490bc");
extern const char msg_blockSizeFailed[] __asm__("s_082490c8");
extern const char msg_mallocFailed[] __asm__("s_08249120");
extern const char msg_insertFailed[] __asm__("s_08249160");
extern const char str_result[] __asm__("s_08248298");
extern const char msg_sendFailed[] __asm__("s_082491a4");

int sVCard_RecvGetData_SysCallCB(struct VCard *m, int *call) __asm__("FUN_08050b24");

int sVCard_RecvGetData_SysCallCB(struct VCard *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *codecStr = 0;
    int codec;
    int *blockSize = 0;
    const char *result = str_paramError;
    struct VCard_getDataCtx *ctx;

    codec = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetIdentifier(call, key_codec, &codecStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_codecFailed);
        } else if (Codec_fromStr(codecStr, &codec) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_codecIdFailed);
        } else if (GCFStruct_GetInteger(call, key_blockSize, &blockSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_blockSizeFailed);
        } else if ((ctx = internStarRec_PAL_malloc(sizeof(*ctx))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(ctx, 0, sizeof(*ctx));
            ctx->resp = resp;
            ctx->m = m;
            ctx->codec = codec;
            ctx->blockSize = *blockSize;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], ctx, VCard_GcfMsgMgr_Call_RecvGetDataCB) != 0) {
                StarRec_PAL_MemFree(ctx);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1 && VCard_Common_SysCallResp(m, resp, str_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
