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

struct RcSysCall {
    struct RcCtrl *rc;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int callId, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
void sRcCtrl_GetRemoteCtrlsResp(void) __asm__("FUN_0811c410");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, void *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
int sRcCtrl_SysCallGetRemoteCtrlsCallback(struct RcCtrl *rc, struct RcMsg *msg) __asm__("FUN_08102e7c");

extern const char str_result[] __asm__("s_082f185c");
extern const char str_rcCtrlError[] __asm__("s_082f1864");
extern const char msg_grInvalid[] __asm__("s_082f16d0");
extern const char msg_grType[] __asm__("s_082f1720");
extern const char msg_grRespHeader[] __asm__("s_082f1760");
extern const char msg_grMalloc[] __asm__("s_082f17bc");
extern const char msg_grInsert[] __asm__("s_082f1810");
extern const char msg_grSendResp[] __asm__("s_082f1874");

int sRcCtrl_SysCallGetRemoteCtrlsCallback(struct RcCtrl *rc, struct RcMsg *msg)
{
    int failed = 0;
    void *resp = 0;
    struct RcSysCall *p;

    if (rc == 0) {
        failed = 1;
    } else if (msg == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_grInvalid);
    } else if (msg->type != 1) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_grType);
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_grRespHeader);
    } else {
        p = internStarRec_PAL_malloc(8);
        if (p == 0) {
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_grMalloc);
        } else {
            p->rc = rc;
            p->resp = resp;
            if (GCFMsgMgr_InsertSysCall(rc->msgMgr, msg->callId, p, sRcCtrl_GetRemoteCtrlsResp) != 0) {
                internStarRec_PAL_free(p);
                failed = 1;
                CDispatcher_SendError2Router(rc->owner, msg_grInsert);
            }
        }
        if (failed != 0 && RcCtrl_SendGCFResp(rc, resp, str_result, str_rcCtrlError) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(rc->owner, msg_grSendResp);
        }
    }
    return failed;
}
