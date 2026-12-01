/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct Mot {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x248 - 0x8];
    char job[0x2fc - 0x248];
    int clcc[7];
    char pad318[0x390 - 0x318];
    char ind[0x4b4 - 0x390];
    char clip[0x500 - 0x4b4];
    char clccList[0x698 - 0x500];
    char at[4];
};

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
void GPhoneClccList_Clear(void *l) __asm__("FUN_081a2554");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");

int Mot_Poll(struct Mot *d, int clear) __asm__("FUN_08190c10");

int Mot_Poll(struct Mot *d, int clear)
{
    struct GPhoneSrvLine *lines;
    int ret = 60000;
    int i = 0;
    int service = 0;
    int call;
    int active;
    int held;

    lines = 0;
    held = 0;
    active = 0;
    GPhoneSrv_GetLines(d->srv, &lines);
    service = GPhoneInd_GetValue(d->ind, 0);
    call = GPhoneInd_GetValue(d->ind, 1);
    if (clear == 0) {
        for (i = 0; i < 7; i++) {
            if (d->clcc[i] == 0) {
                if (d->indPending && lines[i].state == 1)
                    FUN_081a240c(d->clip);
                else
                    GPhoneSrv_SetLineState(d->srv, i + 1, 0);
            } else
                active++;
        }
        if (active != 0) {
            for (i = 0; i < 7; i++) {
                if (lines[i].state == 5 && service != 1)
                    held = 1;
                else if (lines[i].state == 2 && call == 3)
                    GPhoneSrv_SetLineState(d->srv, i + 1, 3);
            }
        }
        if (!held) {
            GPhoneSrv_SyncLines(d->srv);
            if (GPhoneJob_GetState(d->job) == 1 && d->indPending) {
                GPhoneJob_Trigger(d->job);
                d->indPending = 0;
            }
        }
    } else
        GPhoneAtReq_Start(d->at);
    for (i = 0; i < 7; i++)
        d->clcc[i] = 0;
    GPhoneClccList_Clear(d->clccList);
    if (active != 0 || service > 0)
        ret = 1000;
    if (held)
        ret = 100;
    return ret;
}
