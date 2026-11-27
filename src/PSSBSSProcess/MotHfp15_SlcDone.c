/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0xb98 - 0x94];
    char atseq[4];
};

extern char *MotHfp15_InitCmds[] __asm__("d_083b2c05+0x2393");

int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct MotHfp15 *h), struct MotHfp15 *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void MotHfp15_InitSeqDone(struct MotHfp15 *h) __asm__("FUN_08193204");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");

void MotHfp15_SlcDone(struct MotHfp15 *h, int status) __asm__("FUN_08193330");

void MotHfp15_SlcDone(struct MotHfp15 *h, int status)
{
    if (status != 0) {
        GPhoneSrv_SetSimState(h->srv, 6);
        return;
    }
    FUN_081a588c(h->atseq, MotHfp15_InitCmds, MotHfp15_InitSeqDone, h, 1000, 3000);
    GPhoneFlags_SetBit(h->flags, 19, 1);
    GPhoneSrv_SyncLines(h->srv);
}
