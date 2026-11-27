/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct N3230 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x244 - 0x94];
    char job[0x390 - 0x244];
    char ind[0x4b4 - 0x390];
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

int N3230_PollCalls(struct N3230 *h, int skip) __asm__("FUN_08174564");

int N3230_PollCalls(struct N3230 *h, int skip)
{
    struct GPhoneSrvLine *lines;
    int n = 0;
    int call = 0;
    int service;
    int ret;
    int i;

    GPhoneSrv_SyncLines(h->srv);
    if (skip == 0) {
        GPhoneSrv_GetCalls(h->srv, &lines);
        for (i = 0; i < 7; i++)
            if (lines[i].state != 0)
                n++;
    }
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    else
        ret = 0;
    if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
        GPhoneJob_Trigger(h->job);
        h->indPending = 0;
    }
    if (GPhoneFlags_TestBit(h->flags, 19) != 0) {
        ret = 0;
        FUN_081a240c(h->clcc);
    }
    return ret;
}
