/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadPhonebookEntryResp(struct sPhone *p, void *gcf, void *fv1, void *fv2, void *fv3, void *fv4,
                                      void *fv5, const char *result) __asm__("FUN_0812a0c8");

extern const char msg_reParam[] __asm__("s_08322568");
extern const char msg_reAppendFV[] __asm__("s_083225a0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_reAppendIdent[] __asm__("s_083225e4");
extern const char msg_reSend[] __asm__("s_0832262c");

int sPhone_SendReadPhonebookEntryResp(struct sPhone *p, void *gcf, void *fv1, void *fv2, void *fv3, void *fv4,
                                      void *fv5, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || fv1 == 0 || fv2 == 0 || fv3 == 0 || fv4 == 0 || fv5 == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_reParam);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, fv1) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reAppendFV);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, fv2) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reAppendFV);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, fv3) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reAppendFV);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, fv4) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reAppendFV);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, fv5) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reAppendFV);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_reSend);
        err = 1;
    }
    return err;
}
