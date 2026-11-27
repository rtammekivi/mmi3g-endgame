/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");

extern const char msg_sgrInvalid[] __asm__("s_082ebe00");
extern const char msg_sgrAppend[] __asm__("s_082ebe30");
extern const char msg_sgrSend[] __asm__("s_082ebe70");

int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value)
{
    int failed = 0;

    if (c == 0) {
        failed = 1;
    } else if (gcf == 0 || ident == 0 || value == 0) {
        CDispatcher_SendError2Router(c->owner, msg_sgrInvalid);
        failed = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, ident, value) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_sgrAppend);
        failed = 1;
    } else if (CDispatcher_SendGCFStruct2Router(c->owner, gcf) != 0) {
        CDispatcher_SendError2Router(c->owner, msg_sgrSend);
        failed = 1;
    }
    return failed;
}
