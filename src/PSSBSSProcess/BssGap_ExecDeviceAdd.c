/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x290 - 0x04];
    char devAddr[18];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_handle[] __asm__("s_08363f90");
extern const char s_userdata[] __asm__("s_08363fbc");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_add_fail[] __asm__("s_08363fe0");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int bt_devAddUnknown(const char *addr) __asm__("FUN_081e1bc8");
int BssGap_RespDeviceAdd(const char *error) __asm__("FUN_081aab94");

void BssGap_ExecDeviceAdd(struct BssMsg *m) __asm__("FUN_081ae4ac");

void BssGap_ExecDeviceAdd(struct BssMsg *m)
{
    if (m == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_handle);
    else if (m->arg != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_userdata);
    if (bt_devAddUnknown(bssgap.devAddr) == 0)
        BssGap_RespDeviceAdd(s_GAP_ERROR_NONE);
    else {
        CDispatcher_SendError2Router(bssgap.owner, s_add_fail);
        BssGap_RespDeviceAdd(s_GAP_ERROR_DEFAULT);
    }
}
