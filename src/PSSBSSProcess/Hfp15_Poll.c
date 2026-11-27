/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct Hfp15 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollCalls : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    unsigned int profile;
    char pad14[0x248 - 0x14];
    char job[0x4f4 - 0x248];
    int slot[7];
    int f510;
    char pad514[0x58c - 0x514];
    char ind[0x6b0 - 0x58c];
    char clcc[0x738 - 0x6b0];
    char cpas[4];
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");

int Hfp15_Poll(struct Hfp15 *h, int force) __asm__("FUN_0818b848");

int Hfp15_Poll(struct Hfp15 *d, int force)
{
    struct Hfp15 *h = d;
    int call;
    int k = 0;
    int n = 0;
    int ret = 30000;
    struct GPhoneSrvLine *calls;
    struct GPhoneSrvLine *lines = 0;
    int flag;
    int service;
    int i;
    int st;
    int dummy;

    call = 0;
    flag = 0;
    if (force == 0) {
        GPhoneSrv_GetLines(h->srv, &lines);
        i = 0;
        GPhoneSrv_GetCalls(h->srv, &calls);
        for (; i < 7; i++) {
            if (h->slot[i] == 0) {
                if (h->indPending && calls[i].state == 1)
                    FUN_081a240c(h->clcc);
                else
                    GPhoneSrv_SetLineState(h->srv, i + 1, 0);
            } else {
                n++;
                switch (lines[i].state) {
                case 1:
                    dummy = 1;
                    break;
                case 2:
                    dummy = 2;
                    break;
                case 3:
                    dummy = 3;
                    break;
                case 4:
                    dummy = 4;
                    break;
                case 5:
                    dummy = 5;
                    break;
                case 6:
                    dummy = 6;
                    break;
                case 7:
                    k++;
                    break;
                }
            }
        }
        st = GPhoneJob_GetState(h->job);
        if (h->pollCalls) {
            h->pollCalls = 0;
            GPhoneSrv_SyncLines(h->srv);
            if (st == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
        } else {
            if ((st == 3 || st == 1) && h->profile == 32 && k != 0 && n == k) {
                flag = 1;
                h->pollCalls = 1;
            }
            if (!flag) {
                GPhoneSrv_SyncLines(h->srv);
                if (st == 1 && h->indPending) {
                    GPhoneJob_Trigger(h->job);
                    h->indPending = 0;
                }
            }
        }
    } else
        GPhoneAtReq_Start(h->cpas);
    for (i = 0; i < 7; i++)
        h->slot[i] = 0;
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    if ((service || call) && n == 0)
        h->f510++;
    return ret;
}
