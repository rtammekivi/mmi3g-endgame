/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadOperatorListResp(struct sPhone *p, void *gcf, int count, void *stateList, void *codeList,
                                    void *nameList, void *shortNameList, const char *reason,
                                    const char *result) __asm__("FUN_081264a4");

extern const char msg_olParam[] __asm__("s_0831e574");
extern const char id_count[] __asm__("s_0831e0c0");
extern const char msg_olInt[] __asm__("s_0831e5ac");
extern const char msg_olAppend[] __asm__("s_0831e5f4");
extern const char id_reason[] __asm__("s_08318ea0");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_olIdent[] __asm__("s_0831e634");
extern const char msg_olSend[] __asm__("s_0831e67c");

int sPhone_SendReadOperatorListResp(struct sPhone *p, void *gcf, int count, void *stateList, void *codeList,
                                    void *nameList, void *shortNameList, const char *reason,
                                    const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || stateList == 0 || codeList == 0 || nameList == 0 || shortNameList == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_olParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_count, count) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_olInt);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, stateList) != 0
               || GCFStruct_AppendFV(gcf, codeList) != 0
               || GCFStruct_AppendFV(gcf, nameList) != 0
               || GCFStruct_AppendFV(gcf, shortNameList) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_olAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_reason, reason) != 0
               || GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_olIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_olSend);
        err = 1;
    }
    return err;
}
