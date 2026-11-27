/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0xb88 - 0x94];
    char atseq[4];
};

extern char *AppleIphone_InitCmds[] __asm__("d_083b2c05+0x2997");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, int (*cb)(struct AppleIphone *h), struct AppleIphone *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
int AppleIphone_InitSeqDone(struct AppleIphone *h) __asm__("FUN_0819c4bc");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void AppleIphone_SlcDone(struct AppleIphone *h, int err) __asm__("FUN_0819c5e8");

void AppleIphone_SlcDone(struct AppleIphone *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, AppleIphone_InitCmds, AppleIphone_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    GPhoneSrv_SyncLines(h->srv);
}
