/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadVoiceMailNumberResp(struct sPhone *p, void *gcf, const char *number, int numberType,
                                       const char *result) __asm__("FUN_08127cb4");

extern const char msg_vmParam[] __asm__("s_08320114");
extern const char id_number[] __asm__("s_08319010");
extern const char id_numberType[] __asm__("s_08320150");
extern const char msg_vmAppendInt[] __asm__("s_0832015c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_vmAppendIdent[] __asm__("s_083201a4");
extern const char msg_vmSend[] __asm__("s_083201ec");

int sPhone_SendReadVoiceMailNumberResp(struct sPhone *p, void *gcf, const char *number, int numberType,
                                       const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_vmParam);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_number, number) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_vmAppendIdent);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_numberType, numberType) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_vmAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_vmAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_vmSend);
        err = 1;
    }
    return err;
}
