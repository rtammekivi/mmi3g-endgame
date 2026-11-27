/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct Phonebook_sysCall {
    struct Phonebook *m;
    void *resp;
    char type[64];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int Phonebook_Common_SysCallResp(struct Phonebook *m, void *resp, const char *name, const char *value) __asm__("FUN_0805cb18");
void PB_GcfMsgMgr_Call_SetProfileCB(void) __asm__("FUN_08058664");

extern const char str_paramError[] __asm__("s_0825a158");
extern const char msg_noCall[] __asm__("s_0825fca4");
extern const char msg_badType[] __asm__("s_0825fcec");
extern const char msg_respFailed[] __asm__("s_0825fd28");
extern const char key_type[] __asm__("s_0825fd80");
extern const char msg_getStringFailed[] __asm__("s_0825fd88");
extern const char str_systemError[] __asm__("s_0825a404");
extern const char msg_mallocFailed[] __asm__("s_0825fddc");
extern const char msg_insertFailed[] __asm__("s_0825fe2c");
extern const char str_result[] __asm__("s_0825a4b4");
extern const char msg_sendFailed[] __asm__("s_0825fe74");

int sPhonebook_SetProfile_SysCallCB(struct Phonebook *m, int *call) __asm__("FUN_0805fbe8");

int sPhonebook_SetProfile_SysCallCB(struct Phonebook *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *type = 0;
    const char *result = str_paramError;
    struct Phonebook_sysCall *sc;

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
        if (GCFStruct_GetString(call, key_type, &type) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getStringFailed);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            StarRec_PAL_strncpy(sc->type, type, 63);
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, PB_GcfMsgMgr_Call_SetProfileCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (Phonebook_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
        ret = 0;
    }
    return ret;
}
