/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct N3230;

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0xab8 - 0x94];
    char atseq[0xb18 - 0xab8];
    char fb18[4];
};

extern char *N3230_InitCmds[] __asm__("d_083b2c05+0x4f7");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct N3230 *h), struct N3230 *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void N3230_InitSeqDone(struct N3230 *h) __asm__("FUN_08174194");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void N3230_SlcDone(struct N3230 *h, int err) __asm__("FUN_081742b8");

void N3230_SlcDone(struct N3230 *h, int err)
{
    if (err != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, N3230_InitCmds, N3230_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    FUN_081a677c(h->fb18);
    GPhoneSrv_SyncLines(h->srv);
}
