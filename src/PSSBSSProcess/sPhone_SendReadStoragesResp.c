/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadStoragesResp(struct sPhone *p, void *gcf, void *rdList, void *wrList, void *rxList,
                                const char *result) __asm__("FUN_08126ba0");

extern const char msg_rsParam[] __asm__("s_0831ee34");
extern const char msg_rsAppend[] __asm__("s_0831ee68");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_rsIdent[] __asm__("s_0831eea4");
extern const char msg_rsSend[] __asm__("s_0831eee8");

int sPhone_SendReadStoragesResp(struct sPhone *p, void *gcf, void *rdList, void *wrList, void *rxList,
                                const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || rdList == 0 || wrList == 0 || rxList == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_rsParam);
        err = 1;
    } else {
        if (GCFStruct_AppendFV(gcf, rdList) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_rsAppend);
        }
        if (GCFStruct_AppendFV(gcf, wrList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_rsAppend);
            err = 1;
        } else if (GCFStruct_AppendFV(gcf, rxList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_rsAppend);
            err = 1;
        } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_rsIdent);
            err = 1;
        } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_rsSend);
            err = 1;
        }
    }
    return err;
}
