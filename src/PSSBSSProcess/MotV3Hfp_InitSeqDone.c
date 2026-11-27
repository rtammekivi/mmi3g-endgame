/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x380 - 0x8];
    char ind[0x63c - 0x380];
    char f63c[0x6b8 - 0x63c];
    char f6b8[0x6f0 - 0x6b8];
    char at[0x944 - 0x6f0];
    char seq[4];
};

extern char s_0835881c[] __asm__("s_0835881c");
extern char *MotV3Hfp_InfoCmds[] __asm__("d_083b2c05+0x1f7b");

int GPhoneSrv_GetActivity(struct GPhoneSrv *d) __asm__("FUN_0815b346");
int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3048(void *t, int a, int b, int c) __asm__("FUN_081a3048");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct MotV3Hfp *h), struct MotV3Hfp *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void MotV3Hfp_InfoSeqDone(struct MotV3Hfp *h) __asm__("FUN_0818e2f8");

void MotV3Hfp_InitSeqDone(struct MotV3Hfp *h) __asm__("FUN_0818e360");

void MotV3Hfp_InitSeqDone(struct MotV3Hfp *h)
{
    int act = GPhoneSrv_GetActivity(h->srv);

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneInd_QueryCIND(h->ind, 1, 400, 3000);
        GPhoneAtReq_Set(h->at, 1, 400, 3000, s_0835881c);
        if (act == 1)
            FUN_081a3048(h->f63c, 0, 150, 3000);
        else {
            GPhoneSrv_SetParam17(h->srv, 5);
            GPhoneSrv_SetParam7(h->srv, 2);
        }
        FUN_081a3538(h->f6b8, 1);
    }
    if (GPhoneSrv_GetState(h->srv) == 2)
        FUN_081a588c(h->seq, MotV3Hfp_InfoCmds, MotV3Hfp_InfoSeqDone, h, 1000, 3000);
}
