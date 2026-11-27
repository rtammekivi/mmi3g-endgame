/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadEmergencyNumbersResp(struct sPhone *p, void *gcf, int count, void *numbers,
                                        const char *result) __asm__("FUN_0812a5fc");

extern const char msg_enParam[] __asm__("s_08322b1c");
extern const char id_count[] __asm__("s_0831e0c0");
extern const char msg_enAppendInt[] __asm__("s_0831e5ac");
extern const char msg_enAppendFV[] __asm__("s_08322b58");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_enAppendIdent[] __asm__("s_08322b9c");
extern const char msg_enSend[] __asm__("s_08322be8");

int sPhone_SendReadEmergencyNumbersResp(struct sPhone *p, void *gcf, int count, void *numbers, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || numbers == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_enParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_count, count) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_enAppendInt);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, numbers) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_enAppendFV);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_enAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_enSend);
        err = 1;
    }
    return err;
}
