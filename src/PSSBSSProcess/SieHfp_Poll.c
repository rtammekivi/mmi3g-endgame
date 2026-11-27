/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x164 - 0x4];
    int f164;
    char pad168[0x16c - 0x168];
};

struct SieHfp {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollCalls : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    unsigned int profile;
    char pad14[0x98 - 0x14];
    int f98;
    char pad9c[0x2d0 - 0x9c];
    char job[0x354 - 0x2d0];
    char job2[0x40c - 0x354];
    int slot[7];
    char pad428[0x4a0 - 0x428];
    char ind[0x64c - 0x4a0];
    char cpas[4];
};

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");

int SieHfp_Poll(struct SieHfp *h, int force) __asm__("FUN_08188634");

int SieHfp_Poll(struct SieHfp *d, int force)
{
    struct SieHfp *h = d;
    int ret = 30000;
    int n = 0;
    int call = 0;
    struct GPhoneSrvLine *calls = 0;
    int flag = 0;
    struct GPhoneSrvLine *lines = 0;
    int service;
    int i;
    int st;

    GPhoneSrv_GetCalls(h->srv, &calls);
    GPhoneSrv_GetLines(h->srv, &lines);
    if (force == 0) {
        if (h->pollCalls) {
            h->pollCalls = 0;
            for (i = 0; i < 7; i++) {
                if (h->slot[i] == 0)
                    GPhoneSrv_SetLineState(h->srv, i + 1, 0);
                else
                    n++;
            }
        } else {
            st = GPhoneJob_GetState(h->job);
            for (i = 0; i < 7; i++) {
                if (h->slot[i] == 0) {
                    if (calls[i].state - 2 <= 1 && lines[i].f164 == 0
                        && ((st != 3 && st != 1) || h->profile - 15 > 1)) {
                        h->pollCalls = 1;
                        flag = 1;
                        ret = 1000;
                    } else
                        GPhoneSrv_SetLineState(h->srv, i + 1, 0);
                } else
                    n++;
            }
        }
        if (!flag) {
            GPhoneSrv_SyncLines(h->srv);
            if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
        }
    } else
        GPhoneAtReq_Start(h->cpas);
    for (i = 0; i < 7; i++)
        h->slot[i] = 0;
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (n != 0 || service > 0 || call > 0) {
        if ((GPhoneJob_GetState(h->job2) == 1 || GPhoneJob_GetState(h->job2) == 2) && h->f98 == 85)
            GPhoneJob_Finish(h->job2, 0, 0);
        ret = 1000;
    }
    return ret;
}
