/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x63c - 0x8];
    char pin[0x944 - 0x63c];
    char infoSeq[4];
};

extern char *motv3hfp_info_cmds[] __asm__("d_083b2c05+0x1f7b");

int FUN_081a31b0(void *pin, char **line, int *status, int *out) __asm__("FUN_081a31b0");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3088(void *t) __asm__("FUN_081a3088");
void MotV3Hfp_InfoSeqDone(struct MotV3Hfp *h) __asm__("FUN_0818e2f8");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct MotV3Hfp *h), struct MotV3Hfp *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");

void MotV3Hfp_UrcCpin(struct MotV3Hfp *h, char **line, int *status) __asm__("FUN_0818f758");

void MotV3Hfp_UrcCpin(struct MotV3Hfp *h, char **line, int *status)
{
    int pin;
    int st;

    if (FUN_081a31b0(h->pin, line, status, &pin) == 0) {
        st = GPhoneSrv_GetState(h->srv);
        if (pin == 2) {
            FUN_081a3088(h->pin);
            if (pin != st)
                FUN_081a588c(h->infoSeq, motv3hfp_info_cmds, MotV3Hfp_InfoSeqDone, h, 1000, 3000);
        }
        GPhoneSrv_SetParam7(h->srv, pin);
    } else {
        GPhoneSrv_SetParam7(h->srv, 0);
        *status = 2;
    }
}
