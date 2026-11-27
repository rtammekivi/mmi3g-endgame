/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendCallHandlingResp(struct sPhone *p, void *gcf, const char *reason, const char *result) __asm__("FUN_08126854");

extern const char msg_chParam[] __asm__("s_0831e9c0");
extern const char id_reason[] __asm__("s_08318ea0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_chAppend[] __asm__("s_08318ea8");
extern const char msg_chSend[] __asm__("s_0831e9f4");

int sPhone_SendCallHandlingResp(struct sPhone *p, void *gcf, const char *reason, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_chParam);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_reason, reason) != 0
               || GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_chAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_chSend);
        err = 1;
    }
    return err;
}
