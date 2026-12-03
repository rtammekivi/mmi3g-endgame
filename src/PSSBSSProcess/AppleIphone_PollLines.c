/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x15c - 0x4];
    int held;
    char pad160[0x16c - 0x160];
};

struct AppleIphone {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x24c - 0x8];
    char job[0x354 - 0x24c];
    int slot[7];
    char pad370[0x440 - 0x370];
    char ind[0x5b0 - 0x440];
    char f5b0[0x70c - 0x5b0];
    char f70c[0x8c4 - 0x70c];
    char cpas[4];
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
void FUN_081a2554(void *c) __asm__("FUN_081a2554");
void FUN_081a289c(void *c) __asm__("FUN_081a289c");

int AppleIphone_PollLines(struct AppleIphone *h, int force) __asm__("FUN_0819c6cc");

int AppleIphone_PollLines(struct AppleIphone *h, int force)
{
    int ret;
    int n;
    struct GPhoneSrvLine *calls;
    struct GPhoneSrvLine *lines;
    unsigned int held;
    unsigned int active;
    int waiting;
    int service;
    int call;
    int flag;
    int i;
    int st;

    ret = 0x0fffffff;
    n = 0;
    call = -1;
    calls = 0;
    lines = 0;
    held = 0;
    active = 0;
    waiting = 0;
    flag = 0;
    GPhoneSrv_GetLines(h->srv, &lines);
    GPhoneSrv_GetCalls(h->srv, &calls);
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (force == 0) {
        for (i = 0; i < 7; i++) {
            if (h->slot[i] == 0) {
                if (h->indPending && calls[i].state == 1)
                    ret = 1500;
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
                        active++;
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
        if (service <= 0 && (active | held) != 0)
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
    FUN_081a2554(h->f5b0);
    FUN_081a289c(h->f70c);
    if (flag)
        ret = 100;
    else if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    return ret;
}
