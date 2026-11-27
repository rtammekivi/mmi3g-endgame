/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    void *phone;
    void *srv;
    char pad8[0x324 - 0x8];
    char job[0x344 - 0x324];
    char cmd[64];
};

extern char s_08359438[];

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Hfp10Clcc *h, int err), struct Hfp10Clcc *h) __asm__("FUN_081672e4");
void Hfp10Clcc_InfoSeqDone(struct Hfp10Clcc *h, int err) __asm__("FUN_08196714");

void Hfp10Clcc_NrecDone(struct Hfp10Clcc *h, int err) __asm__("FUN_08196794");
void Hfp10Clcc_NrecStart(struct Hfp10Clcc *h, int err) __asm__("FUN_08196820");

void Hfp10Clcc_NrecDone(struct Hfp10Clcc *h, int err)
{
    if (err == 0) {
        Hfp10Clcc_InfoSeqDone(h, 0);
        return;
    }
    StarRec_PAL_sprintf(h->cmd, s_08359438);
    if (GPhoneJob_Start(h->job, h->cmd, 500, 1000, 5000, Hfp10Clcc_InfoSeqDone, h) != 0)
        Hfp10Clcc_InfoSeqDone(h, err);
}

void Hfp10Clcc_NrecStart(struct Hfp10Clcc *h, int err)
{
    StarRec_PAL_sprintf(h->cmd, s_08359438);
    if (GPhoneJob_Start(h->job, h->cmd, 500, 0, 5000, Hfp10Clcc_NrecDone, h) != 0)
        Hfp10Clcc_NrecDone(h, err);
}
