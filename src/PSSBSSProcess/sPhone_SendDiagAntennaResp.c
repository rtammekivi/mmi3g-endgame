/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendDiagAntennaResp(struct sPhone *p, void *gcf, const char *status, const char *result) __asm__("FUN_0812aad0");

extern const char msg_param[] __asm__("s_083231a4");
extern const char id_status[] __asm__("s_08320578");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ident[] __asm__("s_083231d8");
extern const char msg_send[] __asm__("s_08323218");

int sPhone_SendDiagAntennaResp(struct sPhone *p, void *gcf, const char *status, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_param);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_status, status) != 0) {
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
