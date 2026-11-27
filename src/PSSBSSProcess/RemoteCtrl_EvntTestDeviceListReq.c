/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks */
struct RemoteCtrl_ctx {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *RemoteCtrl_GetGcfStruct(struct RemoteCtrl_ctx **rc, const char *name) __asm__("FUN_080fd19c");
int RemoteCtrl_SendGcfStruct(struct RemoteCtrl_ctx **rc, void *gcf) __asm__("FUN_080fd3e0");
int RemoteCtrl_EvntTestDeviceListReq(void *handle, void *msg) __asm__("FUN_080fffd0");

extern const char msg_tdlInvalid[] __asm__("s_082eecf0");
extern const char name_gapDeviceListGet[] __asm__("s_082eb238");
extern const char msg_tdlNoGcf[] __asm__("s_082eed28");
extern const char msg_tdlSendFailed[] __asm__("s_082eed5c");

int RemoteCtrl_EvntTestDeviceListReq(void *handle, void *msg)
{
    int failed = 0;
    struct RemoteCtrl_ctx **rc;
    void *gcf;

    if (handle == 0) {
        failed = 1;
    } else {
        rc = handle;
        if (msg == 0) {
        CDispatcher_SendError2Router(*rc, msg_tdlInvalid);
        failed = 1;
    } else {
        gcf = RemoteCtrl_GetGcfStruct(rc, name_gapDeviceListGet);
        if (gcf == 0) {
            CDispatcher_SendError2Router(*rc, msg_tdlNoGcf);
            failed = 1;
        } else if (RemoteCtrl_SendGcfStruct(rc, gcf) == 0) {
            CDispatcher_SendError2Router(*rc, msg_tdlSendFailed);
            failed = 1;
        }
    }
    }
    return failed;
}
