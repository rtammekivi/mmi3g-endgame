/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct PCtrl {
    void *owner;
};

struct PCtrlSendDataData {
    struct PCtrl *pc;
    struct GCFStruct *gcf;
    void *pFeatureValue;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int PCtrl_SendData_Call(struct PCtrl *pc, void *fv, char **result) __asm__("FUN_081450e8");
int PCtrl_SendGCFResp(struct PCtrl *pc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrl_GcfMsgMgr_Call_SendDataCB(void *pv, int cmd) __asm__("FUN_08140b30");

extern const char str_sdTimeout[] __asm__("s_083365ac");
extern const char str_sdDefault[] __asm__("s_083365c4");
extern const char str_error[] __asm__("s_083365dc");
extern const char msg_sdSendResp[] __asm__("s_083365e4");
extern const char msg_sdAborted[] __asm__("s_08336634");
extern const char msg_sdDiscarded[] __asm__("s_0833667c");

void PCtrl_GcfMsgMgr_Call_SendDataCB(void *pv, int cmd)
{
    struct PCtrlSendDataData *pData = pv;
    const char *value = 0;
    char *res = 0;
    int r;

    if (pv == 0)
        return;
    if (pData->pc != 0) {
        if (cmd == 1) {
            r = PCtrl_SendData_Call(pData->pc, pData->pFeatureValue, &res);
            value = res;
            if (r != 0) {
                if (r == 4)
                    value = str_sdTimeout;
                else
                    value = str_sdDefault;
            }
            if (PCtrl_SendGCFResp(pData->pc, pData->gcf, str_error, value) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_sdSendResp);
            else
                pData->gcf = 0;
            if (res != 0)
                internStarRec_PAL_free(res);
        } else if (cmd == 2) {
            if (PCtrl_SendGCFResp(pData->pc, pData->gcf, str_error, str_sdDefault) != 0)
                CDispatcher_SendError2Router(pData->pc->owner, msg_sdSendResp);
            else
                pData->gcf = 0;
            if (pData->pFeatureValue != 0)
                GCFStruct_FreeFV(pData->pFeatureValue);
            CDispatcher_SendInfo2Router(pData->pc->owner, msg_sdAborted);
        } else {
            if (pData->pFeatureValue != 0)
                GCFStruct_FreeFV(pData->pFeatureValue);
            CDispatcher_SendInfo2Router(pData->pc->owner, msg_sdDiscarded);
        }
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
