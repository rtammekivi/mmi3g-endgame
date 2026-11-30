/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
};

struct VCard_recvStatusData {
    struct VCard *vc;
    const char *name;
    int size;
    int type;
    int status;
};

extern const char key_status[] __asm__("s_08245968");
extern const char msg_appendType[] __asm__("s_08245970");
extern const char msg_string[] __asm__("s_082459c0");
extern const char key_type[] __asm__("s_08245a0c");
extern const char msg_appendStatus[] __asm__("s_08245a14");
extern const char key_name[] __asm__("s_082457e0");
extern const char msg_appendName[] __asm__("s_08245a68");
extern const char key_size[] __asm__("s_08245abc");
extern const char msg_appendSize[] __asm__("s_08245ac4");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int VCard_RecvTypeString(int type, const char **str) __asm__("FUN_0804fe0c");
int VCard_RecvStatusString(int status, const char **str) __asm__("FUN_0804fe28");

int sVCard_RecvStatus_eventDataComposeFunc(void *gcf, struct VCard_recvStatusData *d) __asm__("FUN_0804ef00");

int sVCard_RecvStatus_eventDataComposeFunc(void *gcf, struct VCard_recvStatusData *d)
{
    int ret = 1;
    const char *str = 0;

    if (gcf == 0)
        ret = 2;
    else if (d == 0)
        ret = 2;
    else if (d->vc != 0) {
        if (VCard_RecvTypeString(d->type, &str) == 1)
            CDispatcher_SendError2Router(d->vc->owner, msg_string);
        else if (GCFStruct_AppendIdentFV(gcf, key_status, str) != 0)
            CDispatcher_SendError2Router(d->vc->owner, msg_appendType);
        else if (VCard_RecvStatusString(d->status, &str) == 1)
            CDispatcher_SendError2Router(d->vc->owner, msg_string);
        else if (GCFStruct_AppendIdentFV(gcf, key_type, str) != 0)
            CDispatcher_SendError2Router(d->vc->owner, msg_appendStatus);
        else if (GCFStruct_AppendStringFV(gcf, key_name, d->name) != 0)
            CDispatcher_SendError2Router(d->vc->owner, msg_appendName);
        else if (GCFStruct_AppendIntFV(gcf, key_size, d->size) != 0)
            CDispatcher_SendError2Router(d->vc->owner, msg_appendSize);
        else
            ret = 0;
    }
    return ret;
}
