/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendSendPDUResp(struct sPhone *p, void *gcf, int msgReference,
                                  const char *result) __asm__("FUN_0812a6d0");

extern const char msg_spParam[] __asm__("s_08322c3c");
extern const char id_msgReference[] __asm__("s_08322c6c");
extern const char msg_spAppendInt[] __asm__("s_08322c7c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_spAppendIdent[] __asm__("s_08322cb8");
extern const char msg_spSend[] __asm__("s_08322cf4");

int sPhone_SendSendPDUResp(struct sPhone *p, void *gcf, int msgReference, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_spParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_msgReference, msgReference) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_spAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_spAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_spSend);
        err = 1;
    }
    return err;
}
