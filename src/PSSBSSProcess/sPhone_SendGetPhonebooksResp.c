/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetPhonebooksResp(struct sPhone *p, void *gcf, void *books,
                                 const char *result) __asm__("FUN_0812a01c");

extern const char msg_gpParam[] __asm__("s_08322464");
extern const char msg_gpAppendFV[] __asm__("s_08322498");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_gpAppendIdent[] __asm__("s_083224d8");
extern const char msg_gpSend[] __asm__("s_0832251c");

int sPhone_SendGetPhonebooksResp(struct sPhone *p, void *gcf, void *books, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || books == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_gpParam);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, books) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_gpAppendFV);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_gpAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_gpSend);
        err = 1;
    }
    return err;
}
