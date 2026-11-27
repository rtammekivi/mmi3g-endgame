/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct MotV3Hfp {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x248 - 0x8];
    char job[0x380 - 0x248];
    char ind[4];
};

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int MotV3Hfp_GetPollDelay(struct MotV3Hfp *d, int busy) __asm__("FUN_0818e948");

int MotV3Hfp_GetPollDelay(struct MotV3Hfp *d, int busy)
{
    int n = 0;
    struct GPhoneSrvLine *lines;
    int i;
    int ret;
    int service;

    if (busy == 0) {
        GPhoneSrv_GetCalls(d->srv, &lines);
        for (i = 0; i < 7; i++)
            if (lines[i].state != 0)
                n++;
    }
    service = GPhoneInd_GetValue(d->ind, 0);
    if (n != 0 || service > 0)
        ret = 1000;
    else
        ret = 0;
    if (GPhoneJob_GetState(d->job) == 1 && d->indPending) {
        GPhoneJob_Trigger(d->job);
        d->indPending = 0;
    }
    return ret;
}
