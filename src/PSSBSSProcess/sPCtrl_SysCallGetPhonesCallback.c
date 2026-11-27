/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_sysCall {
    struct PhoneCtrl *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int PhoneCtrl_SendGCFResp(struct PhoneCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrl_GcfMsgMgr_Call_GetPhonesCB(void) __asm__("FUN_08140d64");

extern const char msg_noCall[] __asm__("s_08343670");
extern const char msg_badType[] __asm__("s_083436b8");
extern const char msg_respFailed[] __asm__("s_083436f4");
extern const char msg_mallocFailed[] __asm__("s_0834374c");
extern const char msg_insertFailed[] __asm__("s_0834379c");
extern const char str_result[] __asm__("s_083437e4");
extern const char str_phoneCtrlError[] __asm__("s_083437ec");
extern const char msg_sendFailed[] __asm__("s_08343800");

int sPCtrl_SysCallGetPhonesCallback(struct PhoneCtrl *m, int *call) __asm__("FUN_08149ad8");

int sPCtrl_SysCallGetPhonesCallback(struct PhoneCtrl *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    struct PhoneCtrl_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(8);
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, PCtrl_GcfMsgMgr_Call_GetPhonesCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret != 0 && PhoneCtrl_SendGCFResp(m, resp, str_result, str_phoneCtrlError) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
