/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x9fc - 0x94];
    char atseq[0xa5c - 0x9fc];
    char fa5c[4];
};

extern char *Hfp15_InitCmds[] __asm__("d_083b2c05+0x1d7f");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Hfp15 *h), struct Hfp15 *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Hfp15_InitSeqDone(struct Hfp15 *h) __asm__("FUN_0818b5c4");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void Hfp15_SlcDone(struct Hfp15 *h, int err) __asm__("FUN_0818b780");

void Hfp15_SlcDone(struct Hfp15 *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, Hfp15_InitCmds, Hfp15_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    FUN_081a677c(h->fa5c);
    GPhoneSrv_SyncLines(h->srv);
}
