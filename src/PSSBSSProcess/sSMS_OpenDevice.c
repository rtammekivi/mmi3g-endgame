/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

extern const char msg_getId[] __asm__("s_082a6e5c");
extern const char msg_create[] __asm__("s_082a6e88");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sSMS_GetDeviceID(struct SMS *sms, const char *name, const char *addr, int *id) __asm__("FUN_08091120");
int sSMS_CreateDevice(struct SMS *sms, const char *name, const char *addr, int *id) __asm__("FUN_0809148c");

int sSMS_OpenDevice(struct SMS *sms, int *id, const char *name, const char *addr) __asm__("FUN_080916bc");

int sSMS_OpenDevice(struct SMS *sms, int *id, const char *name, const char *addr)
{
    int ret;

    ret = sSMS_GetDeviceID(sms, name, addr, id);
    if (ret != 1)
        CDispatcher_SendError2Router(sms->owner, msg_getId);
    else if (*id == 0) {
        ret = sSMS_CreateDevice(sms, name, addr, id);
        if (ret != 1)
            CDispatcher_SendError2Router(sms->owner, msg_create);
    }
    return ret;
}
