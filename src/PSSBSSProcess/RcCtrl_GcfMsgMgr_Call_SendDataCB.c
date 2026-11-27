/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct RcCtrl {
    void *owner;
};

struct RcSendDataData {
    struct RcCtrl *rc;
    struct GCFStruct *gcf;
    void *featureValue;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
int RcCtrl_SendData_Call(struct RcCtrl *rc, void *featureValue, char **ppResult) __asm__("FUN_0811d6f4");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
void RcCtrl_GcfMsgMgr_Call_SendDataCB(void *pv, int cmd) __asm__("FUN_0811c1a4");

extern const char str_sendDataTimeout[] __asm__("s_08308bc4");
extern const char str_sendDataDefault[] __asm__("s_08308bdc");
extern const char str_error[] __asm__("s_08308bf4");
extern const char msg_sdSendResp[] __asm__("s_08308bfc");
extern const char msg_sdAborted[] __asm__("s_08308c4c");
extern const char msg_sdDiscarded[] __asm__("s_08308c98");

void RcCtrl_GcfMsgMgr_Call_SendDataCB(void *pv, int cmd)
{
    struct RcSendDataData *pData = pv;
    const char *value = 0;
    char *result = 0;
    int rc;

    if (pv == 0)
        return;
    if (pData->rc != 0) {
        if (cmd == 1) {
            rc = RcCtrl_SendData_Call(pData->rc, pData->featureValue, &result);
            value = result;
            if (rc != 0) {
                if (rc == 4)
                    value = str_sendDataTimeout;
                else
                    value = str_sendDataDefault;
            }
            if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_error, value) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_sdSendResp);
            else
                pData->gcf = 0;
            if (result != 0)
                internStarRec_PAL_free(result);
        } else if (cmd == 2) {
            if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_error, str_sendDataDefault) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_sdSendResp);
            else
                pData->gcf = 0;
            if (pData->featureValue != 0)
                StringList_Destroy(pData->featureValue);
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_sdAborted);
        } else {
            if (pData->featureValue != 0)
                StringList_Destroy(pData->featureValue);
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_sdDiscarded);
        }
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
