/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks */
struct GcfSrv {
    void *owner;
    char pad4[0x24 - 4];
    const char *instance;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *RemoteCtrl_GetGcfStruct(struct GcfSrv *c, const char *name) __asm__("FUN_080fd19c");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int RemoteCtrl_SendGcfMsg(struct GcfSrv *c, void *gcf) __asm__("FUN_080fd3e0");
int RemoteCtrl_SwitchAudio(void *handle, int mode) __asm__("FUN_080fec90");

extern const char name_rcCtrlSwitchAudio[] __asm__("s_082eb0ac");
extern const char str_mode[] __asm__("s_082ed9e8");
extern const char str_instance[] __asm__("s_082ed760");
extern const char msg_saHeader[] __asm__("s_082ed9a8");
extern const char msg_saAppend[] __asm__("s_082ed9f0");
extern const char msg_saSend[] __asm__("s_082eda24");

int RemoteCtrl_SwitchAudio(void *handle, int mode)
{
    int failed = 0;
    struct GcfSrv *c;
    void *gcf;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        gcf = RemoteCtrl_GetGcfStruct(c, name_rcCtrlSwitchAudio);
        if (gcf == 0) {
            CDispatcher_SendError2Router(c->owner, msg_saHeader);
            failed = 1;
        } else if (GCFStruct_AppendIntFV(gcf, str_mode, mode) != 0
                   || GCFStruct_AppendStringFV(gcf, str_instance, c->instance) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_saAppend);
            failed = 1;
        } else if (RemoteCtrl_SendGcfMsg(c, gcf) == 0) {
            CDispatcher_SendError2Router(c->owner, msg_saSend);
            failed = 1;
        }
    }
    return failed;
}
