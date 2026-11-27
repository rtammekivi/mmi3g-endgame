/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BssOppclient_fromStr(const char *s, int *out) __asm__("FUN_0804ff24");

extern const char msg_invalid_param[] __asm__("s_08247224");
extern const char key_result[] __asm__("s_082447b8");
extern const char msg_get_failed[] __asm__("s_0824727c");
extern const char msg_conv_failed[] __asm__("s_082472e8");

struct VCardResp {
    void *owner;
    int result;
};

int sVCard_BssOppClientDisconnect_respDataDecompFunc(void *pRespGCFStruct, struct VCardResp *pResp) __asm__("FUN_0804fc9c");

int sVCard_BssOppClientDisconnect_respDataDecompFunc(void *pRespGCFStruct, struct VCardResp *pResp)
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
    } else if (BssOppclient_fromStr(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_conv_failed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
