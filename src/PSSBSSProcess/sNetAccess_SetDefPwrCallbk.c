/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    void *cfg;
    char pad8[0x178 - 8];
    const char *cfgFile;
};

struct NetAccess_Call {
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int ConfigMgr_SetValueStringElem(void *cfg, const char *section, const char *key, const char *value) __asm__("FUN_08048ad4");
int ConfigMgr_StoreFile(void *cfg, const char *file, const char *sections, int flags) __asm__("FUN_08046e10");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_08348dec");
extern const char msg_badType[] __asm__("s_08348e1c");
extern const char msg_respFailed[] __asm__("s_08348e50");
extern const char str_powerState[] __asm__("s_08348a10");
extern const char msg_getIdentifier[] __asm__("s_08348e94");
extern const char str_on[] __asm__("d_08347905+3");
extern const char str_off[] __asm__("d_083478f2+2");
extern const char msg_invalidValue[] __asm__("s_08348edc");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char str_defaultPower[] __asm__("s_08348f1c");
extern const char msg_setValue[] __asm__("s_08348f2c");
extern const char str_all[] __asm__("d_08348f75+3");
extern const char msg_storeFile[] __asm__("s_08348f7c");
extern const char str_resultSystemError[] __asm__("s_08347c30");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_08348fb8");

int sNetAccess_SetDefPwrCallbk(void *h, struct NetAccess_Call *call) __asm__("FUN_0814d730");

int sNetAccess_SetDefPwrCallbk(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    const char *result = str_resultOk;
    void *resp;
    const char *value = 0;

    resp = 0;
    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
            } else if (GCFStruct_GetIdentifier(call, str_powerState, &value) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getIdentifier);
                result = str_resultParamError;
            } else if (StarRec_PAL_strcmp(value, str_on) != 0 && StarRec_PAL_strcmp(value, str_off) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_invalidValue);
                result = str_resultParamError;
            } else if (n->cfg != 0) {
                if (ConfigMgr_SetValueStringElem(n->cfg, 0, str_defaultPower, value) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_setValue);
                    result = str_resultSystemError;
                } else if (ConfigMgr_StoreFile(n->cfg, n->cfgFile, str_all, 0) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_storeFile);
                    result = str_resultSystemError;
                }
            } else
                result = str_resultNotAllowed;
            if (err == 0) {
                if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                }
            }
            if (err != 0 && resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
