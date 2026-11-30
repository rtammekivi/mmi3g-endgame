/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DDReq {
    void *owner;
    int handle;
    const char *pin;
    const char *userid;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char key_handle[] __asm__("s_0829232c");
extern const char msg_handle_failed[] __asm__("s_08297bf0");
extern const char msg_pin_failed[] __asm__("s_08297c58");
extern const char key_userid[] __asm__("s_08297cbc");
extern const char msg_userid_failed[] __asm__("s_08297cc4");

int sDD_BssPbapAuthenticate_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_08089584");

int sDD_BssPbapAuthenticate_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pReq == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_handle, pReq->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_handle_failed);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, msg_handle_failed + 100, pReq->pin) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_pin_failed);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_userid, pReq->userid) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->owner, msg_userid_failed);
    }
    return ret;
}
