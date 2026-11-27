/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x15c - 0x4];
    int held;
    char pad160[0x16c - 0x160];
};

struct N3230 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollCpas : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x244 - 0x8];
    char job[0x2fc - 0x244];
    int slot[7];
    char pad318[0x390 - 0x318];
    char ind[0x500 - 0x390];
    char clcc[0x65c - 0x500];
    char f65c[0x7f4 - 0x65c];
    char cpas[4];
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
void FUN_081a2554(void *c) __asm__("FUN_081a2554");
void FUN_081a289c(void *c) __asm__("FUN_081a289c");

int N3230_Poll(struct N3230 *h, int force) __asm__("FUN_08174380");

int N3230_Poll(struct N3230 *h, int force)
{
    int ret = 30000;
    int n = 0;
    unsigned int held = 0;
    int service;
    int call = 0;
    struct GPhoneSrvLine *lines = 0;
    int flag = 0;
    int i;

    GPhoneSrv_GetLines(h->srv, &lines);
    service = GPhoneInd_GetValue(h->ind, 0);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        call = GPhoneInd_GetValue(h->ind, 1);
    if (force == 0) {
        if (h->pollCpas)
            h->pollCpas = 0;
        for (i = 0; i < 7; i++) {
            if (h->slot[i] == 0) {
                GPhoneSrv_SetLineState(h->srv, i + 1, 0);
            } else {
                n++;
                if (lines[i].state == 5)
                    held += lines[i].held == 0;
            }
        }
        if (n != 0) {
            for (i = 0; i < 7; i++) {
                if (lines[i].state == 5 && service != 1)
                    flag = 1;
            }
        }
        if (held > 1)
            flag = 1;
        if (!flag) {
            GPhoneSrv_SyncLines(h->srv);
            if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
        }
    } else if (h->pollCpas) {
        h->pollCpas = 0;
        GPhoneAtReq_Start(h->cpas);
    } else {
        h->pollCpas = 1;
        flag = 1;
    }
    for (i = 0; i < 7; i++)
        h->slot[i] = 0;
    FUN_081a2554(h->clcc);
    FUN_081a289c(h->f65c);
    if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    if (flag)
        ret = 100;
    return ret;
}
