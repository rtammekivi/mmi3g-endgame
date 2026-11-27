/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetLockstateResp(struct sPhone *p, void *gcf, const char *lockState, const char *result) __asm__("FUN_08123d40");

extern const char msg_lsRespParam[] __asm__("s_0831b5f0");
extern const char id_lockState[] __asm__("s_0831b624");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_lsRespAppend[] __asm__("s_0831b630");
extern const char msg_lsRespSend[] __asm__("s_0831b674");

int sPhone_SendGetLockstateResp(struct sPhone *p, void *gcf, const char *lockState, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_lsRespParam);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_lockState, lockState) != 0
               || GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_lsRespAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_lsRespSend);
        err = 1;
    }
    return err;
}
