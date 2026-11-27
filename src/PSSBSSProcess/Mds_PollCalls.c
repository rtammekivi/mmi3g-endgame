/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct Mds {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x3d8 - 0x8];
    char job[0x658 - 0x3d8];
    char ind[4];
};

int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int Mds_PollCalls(struct Mds *h, int skip) __asm__("FUN_08179110");

int Mds_PollCalls(struct Mds *h, int skip)
{
    int ret;
    int n = 0;
    int service = -1;
    int call = -1;
    struct GPhoneSrvLine *calls;
    int i;

    GPhoneSrv_SyncLines(h->srv);
    if (skip == 0) {
        GPhoneSrv_GetCalls(h->srv, &calls);
        for (i = 0; i < 7; i++)
            if (calls[i].state != 0)
                n++;
    }
    if (GPhoneInd_IsKnown(h->ind, 0) != 0)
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
    return ret;
}
