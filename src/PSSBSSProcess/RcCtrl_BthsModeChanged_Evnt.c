/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BthsMode {
    int f0;
    char name[1];
};

struct RcCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcCtrl_BthsModeChanged_Evnt(struct RcCtrl *rc, const char *dest, struct BthsMode *mode) __asm__("FUN_0811fe38");

extern const char evt_modeChanged[] __asm__("s_0830d228");
extern const char msg_NoGcf[] __asm__("s_0830d240");
extern const char key_mode[] __asm__("s_0830a6cc");
extern const char msg_Append[] __asm__("s_0830d270");
extern const char msg_Send[] __asm__("s_0830d2a4");

int RcCtrl_BthsModeChanged_Evnt(struct RcCtrl *rc, const char *dest, struct BthsMode *mode)
{
    int failed = 1;
    void *gcf = 0;

    if (dest == 0)
        return 1;
    if (rc == 0)
        return 1;
    if (GCFStruct_CreateEvnt(dest, evt_modeChanged, &gcf) != 0 || gcf == 0) {
        CDispatcher_SendError2Router(rc->owner, msg_NoGcf);
    } else {
        if (GCFStruct_AppendStringFV(gcf, key_mode, mode->name) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_Append);
        else if (CDispatcher_SendGCFStruct2Router(rc->owner, gcf) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_Send);
        else
            failed = 0;
        if (failed)
            GCFStruct_FreeGCFStruct(gcf);
    }
    return failed;
}
