/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad4[4];
    void *sysCallMgr;
    void *gcfMsgMgr;
    char pad10[0x828 - 0x10];
    int dbPluginBusy;
};

struct Phonebook_closeCall {
    struct Phonebook *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SysCallMgr_AbortSysCall(void *mgr, const char *sysCall) __asm__("FUN_0804839c");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int Phonebook_SetControlMode(struct Phonebook *m, int mode) __asm__("FUN_080540fc");
int Phonebook_Common_SysCallResp(struct Phonebook *m, void *resp, const char *name, const char *value) __asm__("FUN_0805cb18");
void PB_GcfMsgMgr_Call_CloseCB(void) __asm__("FUN_08054148");

extern const char d_0825abb2[] __asm__("d_0825abb2");
extern const char str_systemError[] __asm__("s_0825a404");
extern const char msg_noCall[] __asm__("s_0825abf4");
extern const char msg_badType[] __asm__("s_0825ac38");
extern const char msg_respFailed[] __asm__("s_0825ac6c");
extern const char str_notAllowed[] __asm__("s_0825acbc");
extern const char msg_notOpen[] __asm__("s_0825acd4");
extern const char msg_mallocFailed[] __asm__("s_0825ad10");
extern const char str_dbPluginExec[] __asm__("s_0825ad5c");
extern const char msg_abortFailed[] __asm__("s_0825ad70");
extern const char msg_setModeFailed[] __asm__("s_0825adc0");
extern const char msg_insertFailed[] __asm__("s_0825ae10");
extern const char str_result[] __asm__("s_0825a4b4");
extern const char msg_sendFailed[] __asm__("s_0825ae60");

int sPhonebook_Close_SysCallCB(struct Phonebook *m, int *call) __asm__("FUN_0805d144");

int sPhonebook_Close_SysCallCB(struct Phonebook *m, int *call)
{
    int ret = 0;
    char name[64];
    void *resp = 0;
    const char *result;
    struct Phonebook_closeCall *sc;

    name[0] = d_0825abb2[2];
    memset(name + 1, 0, sizeof(name) - 1);
    result = str_systemError;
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
        if (Phonebook_GetControlMode(m) != 2) {
            ret = 1;
            result = str_notAllowed;
            CDispatcher_SendError2Router(m->owner, msg_notOpen);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            if (m->dbPluginBusy != 0) {
                StarRec_PAL_strcpy(name, str_dbPluginExec);
                if (SysCallMgr_AbortSysCall(m->sysCallMgr, name) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_abortFailed);
                }
            }
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            if (Phonebook_SetControlMode(m, 1) != 1) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_setModeFailed);
            } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, PB_GcfMsgMgr_Call_CloseCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (Phonebook_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
