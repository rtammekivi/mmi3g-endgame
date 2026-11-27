/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct SieHfp {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x11c - 0x8];
    unsigned char flags[0x2d0 - 0x11c];
    char job[0x4a0 - 0x2d0];
    char ind[0x5c4 - 0x4a0];
    char clcc[4];
};

int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

int SieHfp_GetPollDelay(struct SieHfp *d, int busy) __asm__("FUN_08188838");

int SieHfp_GetPollDelay(struct SieHfp *d, int busy)
{
    int n = 0;
    int call = 0;
    struct GPhoneSrvLine *lines;
    int i;
    int ret;

    GPhoneSrv_SyncLines(d->srv);
    if (busy == 0) {
        GPhoneSrv_GetCalls(d->srv, &lines);
        for (i = 0; i < 7; i++)
            if (lines[i].state != 0)
                n++;
    }
    ret = GPhoneInd_GetValue(d->ind, 0);
    if (GPhoneInd_IsKnown(d->ind, 1) != 0)
        call = GPhoneInd_GetValue(d->ind, 1);
    if (n != 0 || ret > 0 || call > 0)
        ret = 1000;
    else
        ret = 0;
    if (GPhoneJob_GetState(d->job) == 1 && d->indPending) {
        GPhoneJob_Trigger(d->job);
        d->indPending = 0;
    }
    if (GPhoneFlags_TestBit(d->flags, 19)) {
        FUN_081a240c(d->clcc);
        ret = 0;
    }
    return ret;
}
