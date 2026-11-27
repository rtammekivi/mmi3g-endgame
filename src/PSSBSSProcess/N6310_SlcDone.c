/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct N6310;

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x8c8 - 0x94];
    char atseq[0x928 - 0x8c8];
    char f928[4];
};

extern char *N6310_InitCmds[] __asm__("d_083b2c05+0x69b");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct N6310 *h), struct N6310 *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void N6310_InitSeqDone(struct N6310 *h) __asm__("FUN_081766d8");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void N6310_SlcDone(struct N6310 *h, int err) __asm__("FUN_0817679c");

void N6310_SlcDone(struct N6310 *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, N6310_InitCmds, N6310_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 0);
    GPhoneFlags_SetBit(h->flags, 17, 0);
    GPhoneFlags_SetBit(h->flags, 18, 0);
    GPhoneFlags_SetBit(h->flags, 14, 0);
    GPhoneFlags_SetBit(h->flags, 15, 0);
    FUN_081a677c(h->f928);
    GPhoneSrv_SyncLines(h->srv);
}
