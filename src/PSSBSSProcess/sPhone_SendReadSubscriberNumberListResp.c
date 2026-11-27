/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadSubscriberNumberListResp(struct sPhone *p, void *gcf, int count, void *numberList,
                                            void *numberTypeList, void *serviceList, const char *result) __asm__("FUN_08126134");

extern const char msg_snParam[] __asm__("s_0831e080");
extern const char id_count[] __asm__("s_0831e0c0");
extern const char msg_snInt[] __asm__("s_0831e0c8");
extern const char msg_snAppend[] __asm__("s_0831e114");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_snIdent[] __asm__("s_0831e15c");
extern const char msg_snSend[] __asm__("s_0831e1ac");

int sPhone_SendReadSubscriberNumberListResp(struct sPhone *p, void *gcf, int count, void *numberList,
                                            void *numberTypeList, void *serviceList, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || numberList == 0 || numberTypeList == 0 || serviceList == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_snParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_count, count) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_snInt);
        err = 1;
    } else if (GCFStruct_AppendFV(gcf, numberList) != 0
               || GCFStruct_AppendFV(gcf, numberTypeList) != 0
               || GCFStruct_AppendFV(gcf, serviceList) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_snAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_snIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_snSend);
        err = 1;
    }
    return err;
}
