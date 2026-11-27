/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Modem {
    char pad0[0xf4];
    void *sema;
    int rxState;
};

int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");

int sModem_RxTimeoutCB(void *timer, struct Modem *m) __asm__("FUN_08166510");

int sModem_RxTimeoutCB(void *timer, struct Modem *m)
{
    m->rxState = 0;
    StarRec_PAL_SemaSignal(m->sema);
    return -1;
}
