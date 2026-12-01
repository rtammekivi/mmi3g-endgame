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

struct RcSwdlReq {
    struct RcCtrl *rc;
    void *remote;
    struct GCFStruct *resp;
    int mode;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *msg, const char *name, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int callId, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int RcCtrl_FindRemote(struct RcCtrl *rc, const char *name, void **remote) __asm__("FUN_0811b7b8");
void sRcCtrl_SwdlReqResp(void) __asm__("FUN_0811c06c");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, void *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
int sRcCtrl_SysCallSwdlReqCallback(struct RcCtrl *rc, struct RcMsg *msg) __asm__("FUN_08102f80");

extern const char str_result[] __asm__("s_082f185c");
extern const char str_rcCtrlError[] __asm__("s_082f1864");
extern const char str_instance[] __asm__("s_082f1988");
extern const char str_mode[] __asm__("s_082f19d4");
extern const char msg_sqInvalid[] __asm__("s_082f18c8");
extern const char msg_sqType[] __asm__("s_082f190c");
extern const char msg_sqRespHeader[] __asm__("s_082f1944");
extern const char msg_sqGetString[] __asm__("s_082f1994");
extern const char msg_sqGetInteger[] __asm__("s_082f19dc");
extern const char msg_sqUnknown[] __asm__("s_082f1a1c");
extern const char msg_sqMalloc[] __asm__("s_082f1a54");
extern const char msg_sqInsert[] __asm__("s_082f1a94");
extern const char msg_sqSendResp[] __asm__("s_082f1ad4");

int sRcCtrl_SysCallSwdlReqCallback(struct RcCtrl *rc, struct RcMsg *msg)
{
    int failed = 0;
    void *resp = 0;
    void *remote = 0;
    const char *instance = 0;
    int *mode = 0;
    struct RcSwdlReq *p;

    if (rc == 0) {
        failed = 1;
    } else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqInvalid);
    } else if (msg->type != 1) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqType);
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqRespHeader);
    } else if (GCFStruct_GetString(msg, str_instance, &instance) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqGetString);
    } else if (GCFStruct_GetInteger(msg, str_mode, &mode) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqGetInteger);
    } else if (RcCtrl_FindRemote(rc, instance, &remote) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqUnknown);
    } else if ((p = internStarRec_PAL_malloc(16)) == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_sqMalloc);
    } else {
        p->rc = rc;
        p->remote = remote;
        p->resp = (struct GCFStruct *)resp;
        p->mode = *mode;
        if (GCFMsgMgr_InsertSysCall(rc->msgMgr, msg->callId, p, sRcCtrl_SwdlReqResp) != 0) {
            { register int k __asm__ ("r11"); __asm__ ("" : "=r" (k)); __asm__ ("" : : "r" (k)); }
            internStarRec_PAL_free(p);
            failed = 1;
            p = 0;
            CDispatcher_SendError2Router(rc->owner, msg_sqInsert);
        }
        if (failed != 0) {
            if (RcCtrl_SendGCFResp(rc, resp, str_result, str_rcCtrlError) != 0) {
                failed = 1;
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(rc->owner, msg_sqSendResp);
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
