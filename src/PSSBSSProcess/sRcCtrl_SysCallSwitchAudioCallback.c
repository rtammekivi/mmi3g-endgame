/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *msgMgr;
};

struct RcMsg {
    int type;
    int pad4;
    int callId;
};

struct RcSwitchAudio {
    struct RcCtrl *rc;
    void *remote;
    struct GCFStruct *resp;
    int on;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *msg, const char *name, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int callId, void *ctx, void (*cb)(void *, int)) __asm__("FUN_080472a8");
int RcCtrl_FindRemote(struct RcCtrl *rc, const char *name, void **remote) __asm__("FUN_0811b7b8");
void RcCtrl_GcfMsgMgr_Call_SwitchAudioCB(void *pv, int cmd) __asm__("FUN_0811bd34");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, void *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
int sRcCtrl_SysCallSwitchAudioCallback(struct RcCtrl *rc, struct RcMsg *msg) __asm__("FUN_08103124");

extern const char str_result[] __asm__("s_082f185c");
extern const char str_rcCtrlError[] __asm__("s_082f1864");
extern const char str_instance[] __asm__("s_082f1988");
extern const char str_mode[] __asm__("s_082f19d4");
extern const char msg_saInvalid[] __asm__("s_082f1b10");
extern const char msg_saType[] __asm__("s_082f1b58");
extern const char msg_saRespHeader[] __asm__("s_082f1b94");
extern const char msg_saGetString[] __asm__("s_082f1be0");
extern const char msg_saGetInteger[] __asm__("s_082f1c24");
extern const char msg_saUnknown[] __asm__("s_082f1c68");
extern const char msg_saMalloc[] __asm__("s_082f1ca4");
extern const char msg_saInsert[] __asm__("s_082f1ce8");
extern const char msg_saSendResp[] __asm__("s_082f1d2c");

int sRcCtrl_SysCallSwitchAudioCallback(struct RcCtrl *rc, struct RcMsg *msg)
{
    int failed = 0;
    void *resp = 0;
    void *remote = 0;
    const char *instance = 0;
    int *mode = 0;
    struct RcSwitchAudio *p;

    if (rc == 0) {
        failed = 1;
    } else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saInvalid);
    } else if (msg->type != 1) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saType);
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saRespHeader);
    } else if (GCFStruct_GetString(msg, str_instance, &instance) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saGetString);
    } else if (GCFStruct_GetInteger(msg, str_mode, &mode) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saGetInteger);
    } else if (RcCtrl_FindRemote(rc, instance, &remote) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saUnknown);
    } else if ((p = internStarRec_PAL_malloc(16)) == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_saMalloc);
    } else {
        p->rc = rc;
        p->remote = remote;
        p->resp = (struct GCFStruct *)resp;
        p->on = *mode > 0;
        if (GCFMsgMgr_InsertSysCall(rc->msgMgr, msg->callId, p, RcCtrl_GcfMsgMgr_Call_SwitchAudioCB) != 0) {
            internStarRec_PAL_free(p);
            failed = 1;
            p = 0;
            CDispatcher_SendError2Router(rc->owner, msg_saInsert);
        }
        if (failed != 0) {
            if (RcCtrl_SendGCFResp(rc, resp, str_result, str_rcCtrlError) != 0) {
                failed = 1;
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(rc->owner, msg_saSendResp);
            } else {
                resp = 0;
            }
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
            if (p != 0)
                internStarRec_PAL_free(p);
        }
    }
    return failed;
}
