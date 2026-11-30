/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    int pad04;
    void *sysCallMgr;
    char pad0c[0x120 - 0x0c];
    void *pushResp;
    void *writeResp;
    int pushPending;
};

struct VCard_resp {
    int type;
    int pad04[2];
    const char **name;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");
int VCard_BssOppClientResultID(const char *s, int *id) __asm__("FUN_0804ff24");
int VCard_BssOppClientErrorID(const char *s, int *id) __asm__("FUN_0804ff40");
int VCard_Common_SysCallResp(struct VCard *v, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char msg_noResp[] __asm__("s_0824a544");
extern const char str_push[] __asm__("s_082499d4");
extern const char str_result[] __asm__("s_08248298");
extern const char str_sysError[] __asm__("s_082481f0");
extern const char msg_pushGetId[] __asm__("s_0824a580");
extern const char msg_pushResultId[] __asm__("s_0824a5d8");
extern const char str_ok[] __asm__("s_08248b5c");
extern const char str_aborted[] __asm__("s_0824a630");
extern const char msg_pushResp[] __asm__("s_0824a648");
extern const char str_write[] __asm__("s_08249ba8");
extern const char str_error[] __asm__("s_0824a69c");
extern const char msg_writeGetId[] __asm__("s_0824a6a4");
extern const char msg_writeResultId[] __asm__("s_0824a6fc");
extern const char msg_writeResp[] __asm__("s_0824a754");
extern const char msg_recvResp[] __asm__("s_0824a7a8");

int sVCard_Common_RespCB(struct VCard *v, struct VCard_resp *resp) __asm__("FUN_08051764");

int sVCard_Common_RespCB(struct VCard *v, struct VCard_resp *resp)
{
    int ret = 0;
    int handled = 0;
    int r;
    const char *result;
    int id;
    const char *error;
    int errId;

    if (v == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(v->owner, msg_noResp);
    } else {
        if (StarRec_PAL_strcmp(*resp->name, str_push) == 0) {
            result = 0;
            id = 0;
            handled = 1;
            r = 1;
            if (GCFStruct_GetIdentifier(resp, str_result, &result) != 0) {
                result = str_sysError;
                CDispatcher_SendError2Router(v->owner, msg_pushGetId);
            } else if (VCard_BssOppClientResultID(result, &id) != 0) {
                result = str_sysError;
                CDispatcher_SendError2Router(v->owner, msg_pushResultId);
            } else if (id == 0)
                result = str_ok;
            else if (id == 2)
                result = str_aborted;
            else
                result = str_sysError;
            if (VCard_Common_SysCallResp(v, v->pushResp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(v->pushResp);
                CDispatcher_SendError2Router(v->owner, msg_pushResp);
            } else {
                v->pushPending = 0;
                r = 0;
            }
            v->pushResp = 0;
            ret = r;
        } else if (StarRec_PAL_strcmp(*resp->name, str_write) == 0) {
            error = 0;
            errId = 0;
            handled = 1;
            r = 1;
            if (GCFStruct_GetIdentifier(resp, str_error, &error) != 0)
                CDispatcher_SendError2Router(v->owner, msg_writeGetId);
            else if (VCard_BssOppClientErrorID(error, &errId) != 0)
                CDispatcher_SendError2Router(v->owner, msg_writeResultId);
            else {
                if (errId == 0)
                    error = str_ok;
                else if (errId == 3)
                    error = str_aborted;
                else
                    error = str_sysError;
                if (VCard_Common_SysCallResp(v, v->writeResp, str_result, error) != 0) {
                    GCFStruct_FreeGCFStruct(v->writeResp);
                    CDispatcher_SendError2Router(v->owner, msg_writeResp);
                } else
                    r = 0;
            }
            v->writeResp = 0;
            ret = r;
        }
        if (handled == 0) {
            r = SysCallMgr_RecvResp(v->sysCallMgr, resp);
            if (r != 0) {
                if (r != 3) {
                    ret = 1;
                    CDispatcher_SendError2Router(v->owner, msg_recvResp);
                }
            }
        }
    }
    return ret;
}
