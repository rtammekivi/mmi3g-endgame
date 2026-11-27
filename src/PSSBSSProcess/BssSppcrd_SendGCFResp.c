/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssSppcrd {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssSppcrd_SendGCFResp(struct BssSppcrd *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081c0cdc");

extern const char msg_sendGcfRespParam[] __asm__("s_08375850");
extern const char msg_sendGcfRespAppend[] __asm__("s_08375880");
extern const char msg_sendGcfRespSend[] __asm__("s_083758bc");

int BssSppcrd_SendGCFResp(struct BssSppcrd *p, void *gcf, const char *ident, const char *value)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || ident == 0 || value == 0) {
        CDispatcher_SendError2Router(p->owner, msg_sendGcfRespParam);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, ident, value) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_sendGcfRespAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_sendGcfRespSend);
        err = 1;
    }
    return err;
}
