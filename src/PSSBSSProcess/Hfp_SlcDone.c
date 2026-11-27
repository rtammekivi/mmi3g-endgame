/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct Hfp;

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x854 - 0x94];
    char atseq[0x8b4 - 0x854];
    char f8b4[4];
};

extern char *Hfp_InitCmds[] __asm__("d_083b2c05+379");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Hfp *h), struct Hfp *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Hfp_InitSeqDone(struct Hfp *h) __asm__("FUN_0816f748");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void Hfp_SlcDone(struct Hfp *h, int err) __asm__("FUN_0816f7e8");

void Hfp_SlcDone(struct Hfp *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, Hfp_InitCmds, Hfp_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 0);
    GPhoneFlags_SetBit(h->flags, 17, 0);
    GPhoneFlags_SetBit(h->flags, 18, 0);
    GPhoneFlags_SetBit(h->flags, 14, 0);
    GPhoneFlags_SetBit(h->flags, 15, 0);
    FUN_081a677c(h->f8b4);
    GPhoneSrv_SyncLines(h->srv);
}
