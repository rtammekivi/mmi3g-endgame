/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BssOppserver_fromStr(const char *s, int *out) __asm__("FUN_080a07a0");

extern const char msg_invalid_param[] __asm__("s_082bc18c");
extern const char key_result[] __asm__("s_082b8378");
extern const char msg_get_failed[] __asm__("s_082bc1e8");
extern const char msg_conv_failed[] __asm__("s_082bc258");

struct VCardDynResp {
    void *owner;
    int result;
};

int sVCardDyn_BssOppServerDisconnect_respDataDecompFunc(void *pRespGCFStruct, struct VCardDynResp *pResp) __asm__("FUN_080a0668");

int sVCardDyn_BssOppServerDisconnect_respDataDecompFunc(void *pRespGCFStruct, struct VCardDynResp *pResp)
{
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
    const char *result = 0;

    if (pResp == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid_param);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_get_failed);
    } else if (BssOppserver_fromStr(result, &pResp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_conv_failed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
