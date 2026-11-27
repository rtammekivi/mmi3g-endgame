/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct Hfp10;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x9c - 0x8];
    unsigned char flags[0x95c - 0x9c];
    char atseq[0x9bc - 0x95c];
    char f9bc[4];
};

extern char *Hfp10_InitCmds[] __asm__("d_083b2c05+807");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Hfp10 *h), struct Hfp10 *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Hfp10_InitSeqDone(struct Hfp10 *h) __asm__("FUN_081719d4");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void Hfp10_SlcDone(struct Hfp10 *h, int err) __asm__("FUN_08171aac");

void Hfp10_SlcDone(struct Hfp10 *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, Hfp10_InitCmds, Hfp10_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 0);
    GPhoneFlags_SetBit(h->flags, 17, 0);
    GPhoneFlags_SetBit(h->flags, 18, 0);
    GPhoneFlags_SetBit(h->flags, 14, 0);
    GPhoneFlags_SetBit(h->flags, 15, 0);
    FUN_081a677c(h->f9bc);
    GPhoneSrv_SyncLines(h->srv);
}
