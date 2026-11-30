/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad004[0xf0 - 0x004];
    int flags;
    char padf4[0xf8 - 0xf4];
    void *opp;
    char padfc[0x120 - 0xfc];
    void *infoResp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int sVCard_SendInfo(struct VCard *m, void *opp, const char *name, int size, const char *type) __asm__("FUN_08051484");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_paramError[] __asm__("s_0824806c");
extern const char msg_noCall[] __asm__("s_0824a2fc");
extern const char msg_badType[] __asm__("s_0824a340");
extern const char msg_respFailed[] __asm__("s_0824a374");
extern const char str_name[] __asm__("s_082487c4");
extern const char msg_getName[] __asm__("s_0824a3c4");
extern const char str_size[] __asm__("s_0824a414");
extern const char msg_getSize[] __asm__("s_0824a41c");
extern const char str_empty[] __asm__("s_08247ac8");
extern const char str_notAllowed[] __asm__("s_082499b8");
extern const char msg_running[] __asm__("s_0824a46c");
extern const char msg_notOpen[] __asm__("s_0824a4b0");
extern const char str_systemError[] __asm__("s_082481f0");
extern const char str_result[] __asm__("s_08248298");
extern const char msg_sendFailed[] __asm__("s_0824a4f4");

int sVCard_SendInfo_SysCallCB(struct VCard *m, int *call) __asm__("FUN_080515ec");

int sVCard_SendInfo_SysCallCB(struct VCard *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = str_paramError;
    const char *name = 0;
    int *size = 0;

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
        if (GCFStruct_GetString(call, str_name, &name) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getName);
        } else if (GCFStruct_GetInteger(call, str_size, &size) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getSize);
        } else if (m->infoResp != 0) {
            ret = 1;
            result = str_notAllowed;
            CDispatcher_SendError2Router(m->owner, msg_running);
        } else if (!(m->flags & 1)) {
            result = str_notAllowed;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_notOpen);
        } else {
            ret = sVCard_SendInfo(m, m->opp, name, *size, str_empty);
            if (ret == 1)
                result = str_systemError;
            else
                m->infoResp = resp;
        }
        if (ret == 1) {
            if (VCard_Common_SysCallResp(m, resp, str_result, result) == 1) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
