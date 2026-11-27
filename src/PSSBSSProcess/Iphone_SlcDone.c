/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct Iphone;

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x950 - 0x94];
    char atseq[0x9d0 - 0x950];
    char f9bc[4];
};

extern char *Iphone_InitCmds[] __asm__("d_083b2c05+0x2777");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Iphone *h), struct Iphone *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Iphone_InitSeqDone(struct Iphone *h) __asm__("FUN_08199ce8");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void Iphone_SlcDone(struct Iphone *h, int err) __asm__("FUN_08199dd4");

void Iphone_SlcDone(struct Iphone *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, Iphone_InitCmds, Iphone_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 0);
    GPhoneFlags_SetBit(h->flags, 17, 0);
    GPhoneFlags_SetBit(h->flags, 18, 0);
    FUN_081a677c(h->f9bc);
    GPhoneSrv_SyncLines(h->srv);
}
