/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0xb8c - 0x94];
    char atseq[0xbec - 0xb8c];
    char fbec[4];
};

extern char *Hfp10Clcc_InitCmds[] __asm__("d_083b2c05+0x2583");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Hfp10Clcc *h, int err), struct Hfp10Clcc *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Hfp10Clcc_InitSeqDone(struct Hfp10Clcc *h, int err) __asm__("FUN_081968a0");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void Hfp10Clcc_SlcDone(struct Hfp10Clcc *h, int err) __asm__("FUN_081969e0");

void Hfp10Clcc_SlcDone(struct Hfp10Clcc *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, Hfp10Clcc_InitCmds, Hfp10Clcc_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    FUN_081a677c(h->fbec);
    GPhoneSrv_SyncLines(h->srv);
}
