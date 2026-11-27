/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetPINCountResp(struct sPhone *p, void *gcf, int pinCount, const char *result) __asm__("FUN_08124eb8");

extern const char msg_pcParam[] __asm__("s_0831c974");
extern const char id_pinCount[] __asm__("s_0831c9a8");
extern const char msg_pcInt[] __asm__("s_0831c9b4");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_pcResult[] __asm__("s_0831c9f4");
extern const char msg_pcSend[] __asm__("s_0831ca34");

int sPhone_SendGetPINCountResp(struct sPhone *p, void *gcf, int pinCount, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_pcParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_pinCount, pinCount) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_pcInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_pcResult);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_pcSend);
        err = 1;
    }
    return err;
}
