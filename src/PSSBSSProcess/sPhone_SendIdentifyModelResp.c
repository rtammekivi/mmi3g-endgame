/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendIdentifyModelResp(struct sPhone *p, void *gcf, const char *vendor, const char *model,
                                 const char *version, const char *result) __asm__("FUN_08124954");

extern const char msg_imParam[] __asm__("s_0831c3cc");
extern const char id_vendor[] __asm__("s_08319b6c");
extern const char id_model[] __asm__("s_08319bbc");
extern const char id_version[] __asm__("s_08319c0c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_imAppend[] __asm__("s_0831c400");
extern const char msg_imSend[] __asm__("s_0831c444");

int sPhone_SendIdentifyModelResp(struct sPhone *p, void *gcf, const char *vendor, const char *model,
                                 const char *version, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_imParam);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_vendor, vendor) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_imAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_model, model) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_imAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_version, version) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_imAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_imAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_imSend);
        err = 1;
    }
    return err;
}
