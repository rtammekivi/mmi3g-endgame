/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadPhonebookPropertyResp(struct sPhone *p, void *gcf, int used, int total, int firstIndex,
                                         int lastIndex, int numberLength, int nameLength,
                                         const char *result) __asm__("FUN_0812a1c4");

extern const char msg_rpParam[] __asm__("s_0832267c");
extern const char id_used[] __asm__("s_083226b8");
extern const char id_total[] __asm__("s_083226c0");
extern const char id_firstIndex[] __asm__("s_083226c8");
extern const char id_lastIndex[] __asm__("s_083226d4");
extern const char id_numberLength[] __asm__("s_083226e0");
extern const char id_nameLength[] __asm__("s_083226f0");
extern const char msg_rpAppendInt[] __asm__("s_0831e5ac");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_rpAppendIdent[] __asm__("s_0831d1e8");
extern const char msg_rpSend[] __asm__("s_0831d230");

int sPhone_SendReadPhonebookPropertyResp(struct sPhone *p, void *gcf, int used, int total, int firstIndex,
                                         int lastIndex, int numberLength, int nameLength, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_used, used) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_total, total) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_firstIndex, firstIndex) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_lastIndex, lastIndex) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_numberLength, numberLength) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_nameLength, nameLength) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rpSend);
        err = 1;
    }
    return err;
}
