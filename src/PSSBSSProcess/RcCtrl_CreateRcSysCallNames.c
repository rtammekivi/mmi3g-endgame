/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcSlot {
    char name[0xa8];
    char *openName;
    char *closeName;
    char padb0[0xf0 - 0xb0];
};

struct RcCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int slotCount;
    struct RcSlot *slots;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sRcCtrl_CreateRcSysCallName(struct RcCtrl *rc, const char *rcName, const char *sysCallName, char **ppName) __asm__("FUN_081037d4");
int RcCtrl_CreateRcSysCallNames(struct RcCtrl *rc) __asm__("FUN_081038b8");

extern const char sfx_open[] __asm__("s_082f2558");
extern const char msg_crnsOpen[] __asm__("s_082f2560");
extern const char sfx_close[] __asm__("s_082f25b4");
extern const char msg_crnsClose[] __asm__("s_082f25bc");

int RcCtrl_CreateRcSysCallNames(struct RcCtrl *rc)
{
    int failed = 0;
    unsigned int i;

    if (rc == 0) {
        failed = 1;
    } else {
        for (i = 0; i < rc->slotCount; i++) {
            failed = sRcCtrl_CreateRcSysCallName(rc, rc->slots[i].name, sfx_open, &rc->slots[i].openName);
            if (failed != 0) {
                failed = 1;
                CDispatcher_SendError2Router(rc->owner, msg_crnsOpen);
            } else {
                failed = sRcCtrl_CreateRcSysCallName(rc, rc->slots[i].name, sfx_close, &rc->slots[i].closeName);
                if (failed != 0) {
                    failed = 1;
                    CDispatcher_SendError2Router(rc->owner, msg_crnsClose);
                }
            }
        }
    }
    return failed;
}
