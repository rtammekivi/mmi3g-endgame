/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int DD_BssFbusResultID(const char *s, int *out) __asm__("FUN_08089cdc");

extern const char msg_invalid_param[] __asm__("s_08293cfc");
extern const char key_result[] __asm__("s_08291108");
extern const char msg_get_failed[] __asm__("s_08293d48");
extern const char msg_conv_failed[] __asm__("s_08293d90");
extern const char key_handle[] __asm__("s_0829232c");
extern const char msg_getInteger_failed[] __asm__("s_08293dd4");

struct DDResp {
    void *owner;
    int handle;
    int result;
};

int sDD_BssFbusOpen_respDataDecompFunc(void *pRespGCFStruct, void *pData) __asm__("FUN_08086328");

int sDD_BssFbusOpen_respDataDecompFunc(void *pRespGCFStruct, void *pData)
{
    struct DDResp *pResp = pData;
    int *handle = 0;
    int ret = 0;
    register int busy asm ("r11");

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
    } else if (DD_BssFbusResultID(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_conv_failed);
    } else if (({ int r_ = GCFStruct_GetInteger(pRespGCFStruct, key_handle, &handle); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getInteger_failed);
    } else
        pResp->handle = *handle;
    return ret;
}
