/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    char pad0[0x40a0];
    unsigned int : 20;
    unsigned int hmut : 1;
    unsigned int : 11;
};

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x15c - 0x4];
    int held;
    char pad160[0x16c - 0x160];
};

struct GsmSia {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int init : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x248 - 0x8];
    char job[0x2fc - 0x248];
    int slot[7];
    char pad318[0x408 - 0x318];
    char ind[0x52c - 0x408];
    char clcc[0x578 - 0x52c];
    char f578[0x6d4 - 0x578];
    char f6d4[0x88c - 0x6d4];
    char cpas[0xc38 - 0x88c];
    char hmut[0xccc - 0xc38];
    int hmutState;
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
void FUN_081a2554(void *c) __asm__("FUN_081a2554");
void FUN_081a289c(void *c) __asm__("FUN_081a289c");

int GsmSia_Poll(struct GsmSia *h, int force) __asm__("FUN_0817d9dc");

int GsmSia_Poll(struct GsmSia *h, int force)
{
    int ret = 30000;
    int n = 0;
    unsigned int held = 0;
    unsigned int free = 0;
    int waiting = 0;
    int service;
    int call = -1;
    struct GPhoneSrvLine *calls = 0;
    struct GPhoneSrvLine *lines = 0;
    int flag = 0;
    int i;
    int st;

    GPhoneSrv_GetLines(h->srv, &lines);
    GPhoneSrv_GetCalls(h->srv, &calls);
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (force == 0) {
        for (i = 0; i < 7; i++) {
            if (h->slot[i] == 0) {
                if (h->indPending && calls[i].state == 1)
                    FUN_081a240c(h->clcc);
                else
                    GPhoneSrv_SetLineState(h->srv, i + 1, 0);
            } else {
                n++;
                switch (lines[i].state) {
                case 1:
                    st = 1;
                    break;
                case 2:
                    st = 2;
                    break;
                case 3:
                    st = 3;
                    break;
                case 4:
                    waiting++;
                    break;
                case 5:
                    if (lines[i].held == 0)
                        held++;
                    else
                        free++;
                    break;
                case 6:
                    st = 6;
                    break;
                case 7:
                    st = 7;
                    break;
                }
            }
        }
        if (service <= 0 && (free | held) != 0)
            flag = 1;
        else if (held != 0 && waiting != 0) {
            for (i = 0; i < 7; i++) {
                if (lines[i].state == 4)
                    GPhoneSrv_SetLineState(h->srv, i + 1, 7);
            }
        } else if (held > 1)
            flag = 1;
        if (!flag) {
            GPhoneSrv_SyncLines(h->srv);
            if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
            GPhoneAtReq_Cancel(h->cpas);
        }
    } else
        GPhoneAtReq_Start(h->cpas);
    for (i = 0; i < 7; i++)
        h->slot[i] = 0;
    FUN_081a2554(h->f578);
    FUN_081a289c(h->f6d4);
    if (flag)
        ret = 100;
    else if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    if (h->init == 1) {
        if (h->hmutState == 0 && h->srv->hmut == 1)
            GPhoneAtReq_Start(h->hmut);
        else if (h->hmutState == 1 && h->srv->hmut == 0)
            GPhoneAtReq_Cancel(h->hmut);
    }
    h->hmutState = h->srv->hmut;
    return ret;
}
