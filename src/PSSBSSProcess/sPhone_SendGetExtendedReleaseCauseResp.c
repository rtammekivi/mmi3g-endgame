/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetExtendedReleaseCauseResp(struct sPhone *p, void *gcf, const char *releaseCause, const char *result) __asm__("FUN_0812b114");

extern const char msg_param[] __asm__("s_08323b00");
extern const char id_releaseCause[] __asm__("s_08323b40");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ident[] __asm__("s_08323b50");
extern const char msg_send[] __asm__("s_08323b9c");

int sPhone_SendGetExtendedReleaseCauseResp(struct sPhone *p, void *gcf, const char *releaseCause, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_param);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_releaseCause, releaseCause) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_ident);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_ident);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_send);
        err = 1;
    }
    return err;
}
