/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad004[0xf0 - 0x004];
    int flags;
    char padf4[0xf8 - 0xf4];
    void *opp;
    char padfc[0x124 - 0xfc];
    void *putResp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int sVCard_SendPutData(struct VCard *m, void *opp, const char *more, const char *data) __asm__("FUN_080511dc");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char str_paramError[] __asm__("s_0824806c");
extern const char msg_noCall[] __asm__("s_08249de8");
extern const char msg_badType[] __asm__("s_08249e2c");
extern const char msg_respFailed[] __asm__("s_08249e64");
extern const char str_data[] __asm__("s_08249d3c");
extern const char str_more[] __asm__("s_08249c70");
extern const char msg_getFailed[] __asm__("s_08249eb8");
extern const char str_notAllowed[] __asm__("s_082499b8");
extern const char msg_running[] __asm__("s_08249f08");
extern const char msg_notOpen[] __asm__("s_08249f50");
extern const char str_systemError[] __asm__("s_082481f0");
extern const char str_result[] __asm__("s_08248298");
extern const char msg_sendFailed[] __asm__("s_08249f98");

int sVCard_SendPutData_SysCallCB(struct VCard *m, int *call) __asm__("FUN_08051328");

int sVCard_SendPutData_SysCallCB(struct VCard *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = str_paramError;
    const char *data = 0;
    const char *more = 0;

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
        if (GCFStruct_GetString(call, str_data, &data) != 0 || GCFStruct_GetIdentifier(call, str_more, &more) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (m->putResp != 0) {
            ret = 1;
            result = str_notAllowed;
            CDispatcher_SendError2Router(m->owner, msg_running);
        } else if (!(m->flags & 1)) {
            result = str_notAllowed;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_notOpen);
        } else {
            ret = sVCard_SendPutData(m, m->opp, more, data);
            if (ret == 1)
                result = str_systemError;
            else
                m->putResp = resp;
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
