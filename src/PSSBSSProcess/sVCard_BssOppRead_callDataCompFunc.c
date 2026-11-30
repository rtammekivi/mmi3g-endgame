/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCReq {
    void *owner;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char msg_invalid_param[] __asm__("s_082464f4");
extern const char key_handle[] __asm__("s_08244ab0");
extern const char key_codec[] __asm__("s_08246540");
extern const char s_CODEC_HEX[] __asm__("s_08246548");
extern const char msg_append[] __asm__("s_08246554");

int sVCard_BssOppRead_callDataCompFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0804f4d0");

int sVCard_BssOppRead_callDataCompFunc(void *pCallGCFStruct, void *pData)
{
    struct VCReq *pReq = pData;
    int ret = 0;

    if (pReq == 0)
        ret = 2;
    else if (pReq->owner == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->owner, msg_invalid_param);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_handle, pReq->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append);
    } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_codec, s_CODEC_HEX) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_append);
    }
    return ret;
}
