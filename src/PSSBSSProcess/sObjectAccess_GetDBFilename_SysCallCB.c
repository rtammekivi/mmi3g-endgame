/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad04[0x24 - 0x04];
    const char *dbFilename;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");

extern const char str_systemError[] __asm__("s_08270730");
extern const char msg_noCall[] __asm__("s_08270748");
extern const char msg_badType[] __asm__("s_08270798");
extern const char msg_respFailed[] __asm__("s_082707d8");
extern const char key_filename[] __asm__("s_08270834");
extern const char msg_appendFailed[] __asm__("s_08270840");
extern const char str_ok[] __asm__("s_082708a4");
extern const char str_result[] __asm__("s_082708b4");
extern const char msg_sendFailed[] __asm__("s_082708bc");

int sObjectAccess_GetDBFilename_SysCallCB(void *arg, int *call) __asm__("FUN_0806b25c");

int sObjectAccess_GetDBFilename_SysCallCB(void *arg, int *call)
{
    struct OA *m = arg;
    int ret = 0;
    void *resp = 0;
    const char *result = str_systemError;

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
        if (GCFStruct_AppendStringFV(resp, key_filename, m->dbFilename) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendFailed);
        } else
            result = str_ok;
        if (ObjectAccess_Common_SysCallResp(m, resp, str_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        } else
            ret = 0;
    }
    return ret;
}
