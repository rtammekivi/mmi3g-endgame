/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct Phonebook_getCall {
    struct Phonebook *m;
    void *resp;
    int storage;
    int start;
    int end;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PbStorage_fromStr(const char *s, int *out) __asm__("FUN_0805c4e4");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int Phonebook_Common_SysCallResp(struct Phonebook *m, void *resp, const char *name, const char *value) __asm__("FUN_0805cb18");
void PB_GcfMsgMgr_Call_GetPhonebookCB(void) __asm__("FUN_08055794");

extern const char str_paramError[] __asm__("s_0825a158");
extern const char msg_noCall[] __asm__("s_0825a174");
extern const char msg_badType[] __asm__("s_0825a1c0");
extern const char msg_respFailed[] __asm__("s_0825a1fc");
extern const char key_storageType[] __asm__("s_0825a254");
extern const char msg_storageFailed[] __asm__("s_0825a264");
extern const char key_startIndex[] __asm__("s_0825a2d0");
extern const char msg_startFailed[] __asm__("s_0825a2dc");
extern const char key_endIndex[] __asm__("s_0825a344");
extern const char msg_endFailed[] __asm__("s_0825a350");
extern const char msg_storageIdFailed[] __asm__("s_0825a3b8");
extern const char str_systemError[] __asm__("s_0825a404");
extern const char msg_mallocFailed[] __asm__("s_0825a41c");
extern const char msg_insertFailed[] __asm__("s_0825a46c");
extern const char str_result[] __asm__("s_0825a4b4");
extern const char msg_sendFailed[] __asm__("s_0825a4bc");

int sPhonebook_GetPhonebook_SysCallCB(struct Phonebook *m, int *call) __asm__("FUN_0805cbb4");

int sPhonebook_GetPhonebook_SysCallCB(struct Phonebook *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *storageStr;
    int *start = 0;
    int *end = 0;
    int storage;
    const char *result = str_paramError;
    struct Phonebook_getCall *sc;

    storageStr = 0;
    storage = 0;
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
        if (GCFStruct_GetIdentifier(call, key_storageType, &storageStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_storageFailed);
        } else if (GCFStruct_GetInteger(call, key_startIndex, &start) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_startFailed);
        } else if (GCFStruct_GetInteger(call, key_endIndex, &end) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_endFailed);
        } else if (PbStorage_fromStr(storageStr, &storage) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_storageIdFailed);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            sc->storage = storage;
            sc->start = *start;
            sc->end = *end;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, PB_GcfMsgMgr_Call_GetPhonebookCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1 && Phonebook_Common_SysCallResp(m, resp, str_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
