/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int VCardDyn_GetDAFlowControlString(int state, const char **out) __asm__("FUN_080a0ac4");

extern const char msg_invalid_param[] __asm__("s_082bb280");
extern const char msg_toStr_failed[] __asm__("s_082bb2d4");
extern const char key_fc_state[] __asm__("s_082bb330");
extern const char msg_append_failed[] __asm__("s_082bb33c");

struct VCardDynReq {
    void *owner;
    int state;
};

int sVCardDyn_DAFlowControl_CallDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0809fe90");

int sVCardDyn_DAFlowControl_CallDataComposeFunc(void *pCallGCFStruct0, void *pData)
{
    register void *pCallGCFStruct __asm__("r10") = pCallGCFStruct0;
    struct VCardDynReq *pReq = pData;
    int ret = 0;
    register int busy asm ("r11");

    asm ("" : "=r" (busy));
    const char *str = 0;

    if (pReq == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (VCardDyn_GetDAFlowControlString(pReq->state, &str) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_toStr_failed);
    } else if (({ int r_ = GCFStruct_AppendStringFV(pCallGCFStruct, key_fc_state, str); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append_failed);
    }
    return ret;
}
