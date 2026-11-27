/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadStringResp(struct sPhone *p, void *gcf, const char *ident, const char *value,
                              const char *resultIdent, const char *result) __asm__("FUN_08127108");

extern const char msg_rstrParam[] __asm__("s_0831f4d4");
extern const char msg_rstrAppend[] __asm__("s_0831f504");
extern const char msg_rstrSend[] __asm__("s_0831f544");

int sPhone_SendReadStringResp(struct sPhone *p, void *gcf, const char *ident, const char *value,
                              const char *resultIdent, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_rstrParam);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, ident, value) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rstrAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, resultIdent, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rstrAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rstrSend);
        err = 1;
    }
    return err;
}
