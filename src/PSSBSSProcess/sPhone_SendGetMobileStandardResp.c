/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetMobileStandardResp(struct sPhone *p, void *gcf, const char *mobileStandard, const char *result) __asm__("FUN_0812b1b4");

extern const char msg_param[] __asm__("s_08323bf4");
extern const char id_mobileStandard[] __asm__("s_08323c2c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ident[] __asm__("s_08323c3c");
extern const char msg_send[] __asm__("s_08323c84");

int sPhone_SendGetMobileStandardResp(struct sPhone *p, void *gcf, const char *mobileStandard, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || mobileStandard == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_param);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_mobileStandard, mobileStandard) != 0) {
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
