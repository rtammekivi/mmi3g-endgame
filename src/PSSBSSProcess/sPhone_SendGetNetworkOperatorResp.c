/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetNetworkOperatorResp(struct sPhone *p, void *gcf, const char *code, const char *name,
                                      const char *shortName, const char *mode,
                                      const char *result) __asm__("FUN_08128958");

extern const char msg_noParam[] __asm__("s_08320f14");
extern const char id_code[] __asm__("s_0831eb5c");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char id_shortName[] __asm__("s_08320f4c");
extern const char msg_noAppendString[] __asm__("s_08320f58");
extern const char id_mode[] __asm__("s_0831c054");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_noAppendIdent[] __asm__("s_08320fa0");
extern const char msg_noSend[] __asm__("s_08320fe8");

int sPhone_SendGetNetworkOperatorResp(struct sPhone *p, void *gcf, const char *code, const char *name,
                                      const char *shortName, const char *mode, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_noParam);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_code, code) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_noAppendString);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_noAppendString);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_shortName, shortName) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_noAppendString);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_mode, mode) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_noAppendIdent);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_noAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_noSend);
        err = 1;
    }
    return err;
}
