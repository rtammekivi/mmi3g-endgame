/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x11c - 0x8];
    unsigned char flags[0x98c - 0x11c];
    char atseq[0x9ec - 0x98c];
    char f9ec[4];
};

extern char *SieHfp_InitCmds[] __asm__("d_083b2c05+0x1b2b");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct SieHfp *h), struct SieHfp *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void SieHfp_InitSeqDone(struct SieHfp *h) __asm__("FUN_081883c8");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void SieHfp_SlcDone(struct SieHfp *h, int err) __asm__("FUN_0818856c");

void SieHfp_SlcDone(struct SieHfp *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, SieHfp_InitCmds, SieHfp_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    FUN_081a677c(h->f9ec);
    GPhoneSrv_SyncLines(h->srv);
}
