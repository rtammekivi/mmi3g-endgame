/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcCtrl_RcSwdl_Evnt(struct RcCtrl *rc, const char *dest, int mode) __asm__("FUN_0810455c");

extern const char evt_swdl[] __asm__("s_082f3ab0");
extern const char msg_swNoGcf[] __asm__("s_082f3ac0");
extern const char key_mode[] __asm__("s_082f3ae8");
extern const char msg_swAppend[] __asm__("s_082f3af0");
extern const char msg_swSend[] __asm__("s_082f3b1c");

int RcCtrl_RcSwdl_Evnt(struct RcCtrl *rc, const char *dest, int mode)
{
    int failed = 1;
    void *gcf = 0;

    if (dest == 0)
        return 1;
    if (rc == 0)
        return 1;
    if (GCFStruct_CreateEvnt(dest, evt_swdl, &gcf) != 0 || gcf == 0) {
        CDispatcher_SendError2Router(rc->owner, msg_swNoGcf);
    } else {
        if (GCFStruct_AppendIntFV(gcf, key_mode, mode) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_swAppend);
        else if (CDispatcher_SendGCFStruct2Router(rc->owner, gcf) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_swSend);
        else
            failed = 0;
        if (failed)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return failed;
}
