/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    void *owner;
    char pad4[0xd4 - 4];
    void *rxWait;
    char padd8[0xf4 - 0xd8];
    void *sema;
    int rxState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

extern const char msg_noCall[] __asm__("s_08353c64");
extern const char msg_badType[] __asm__("s_08353ca0");

int sModem_Sys_AbortCB(struct Modem *m, int *call) __asm__("FUN_081662f4");

int sModem_Sys_AbortCB(struct Modem *m, int *call)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 3) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (m->rxWait != 0) {
        m->rxState = 6;
        StarRec_PAL_SemaSignal(m->sema);
    }
    return ret;
}
