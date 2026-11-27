/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendSMSWritePDUResp(struct sPhone *p, void *gcf, int index,
                                  const char *result) __asm__("FUN_0812a780");

extern const char msg_wpParam[] __asm__("s_08322d3c");
extern const char id_index[] __asm__("s_08319370");
extern const char msg_wpAppendInt[] __asm__("s_08322d70");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_wpAppendIdent[] __asm__("s_08322db0");
extern const char msg_wpSend[] __asm__("s_08322df0");

int sPhone_SendSMSWritePDUResp(struct sPhone *p, void *gcf, int index, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_wpParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_index, index) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_wpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_wpAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_wpSend);
        err = 1;
    }
    return err;
}
