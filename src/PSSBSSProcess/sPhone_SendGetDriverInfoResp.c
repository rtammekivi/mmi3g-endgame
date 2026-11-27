/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetDriverInfoResp(struct sPhone *p, void *gcf, const char *name, const char *version,
                                 const char *result) __asm__("FUN_0812a2cc");

extern const char msg_diParam[] __asm__("s_083226fc");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char id_version[] __asm__("s_08319c0c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_diAppend[] __asm__("s_08322730");
extern const char msg_diSend[] __asm__("s_08322774");

int sPhone_SendGetDriverInfoResp(struct sPhone *p, void *gcf, const char *name, const char *version,
                                 const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_diParam);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_diAppend);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_version, version) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_diAppend);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_diAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_diSend);
        err = 1;
    }
    return err;
}
