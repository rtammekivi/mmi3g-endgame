/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x9a0 - 0x94];
    char atseq[0xa00 - 0x9a0];
    char fa00[4];
};

extern char *Mot_InitCmds[] __asm__("d_083b2c05+0x2173");

int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mot *h), struct Mot *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Mot_InitSeqDone(struct Mot *h) __asm__("FUN_08190a20");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void Mot_SlcDone(struct Mot *h) __asm__("FUN_08190b60");

void Mot_SlcDone(struct Mot *h)
{
    FUN_081a588c(h->atseq, Mot_InitCmds, Mot_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    FUN_081a677c(h->fa00);
    GPhoneSrv_SyncLines(h->srv);
}
