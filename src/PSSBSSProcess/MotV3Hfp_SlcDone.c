/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x944 - 0x94];
    char seq[0x9a4 - 0x944];
    char f9a4[4];
};

extern char *MotV3Hfp_InitCmds[] __asm__("d_083b2c05+0x1f8f");

int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct MotV3Hfp *h), struct MotV3Hfp *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void MotV3Hfp_InitSeqDone(struct MotV3Hfp *h) __asm__("FUN_0818e360");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void MotV3Hfp_SlcDone(struct MotV3Hfp *h) __asm__("FUN_0818e46c");

void MotV3Hfp_SlcDone(struct MotV3Hfp *h)
{
    FUN_081a588c(h->seq, MotV3Hfp_InitCmds, MotV3Hfp_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 0);
    GPhoneFlags_SetBit(h->flags, 17, 0);
    GPhoneFlags_SetBit(h->flags, 18, 0);
    FUN_081a677c(h->f9a4);
    GPhoneSrv_SyncLines(h->srv);
}
