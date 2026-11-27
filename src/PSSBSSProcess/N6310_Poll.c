/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

union GPhoneMode {
    unsigned int raw;
    struct {
        unsigned int type : 3;
        unsigned int : 4;
        unsigned int ring : 1;
        unsigned int : 3;
        unsigned int roam : 1;
        unsigned int : 8;
        unsigned int active : 1;
        unsigned int : 11;
    } b;
};

struct N6310 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollService : 1;
    unsigned int pollSignal : 1;
    unsigned int : 28;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    int reqId;
    int profile;
    unsigned short line;
    char pad16[0x248 - 0x16];
    char job[0x2fc - 0x248];
    int f2fc;
    char timer[0x384 - 0x300];
    char ind[4];
};

int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int N6310_Poll(struct N6310 *d) __asm__("FUN_08176994");

int N6310_Poll(struct N6310 *d)
{
    struct GPhoneSrvLine *lines;
    int ret = 60000;
    int i = 0;
    int service;
    int call = 0;
    union GPhoneMode mode;

    service = GPhoneInd_GetValue(d->ind, 0);
    if (GPhoneInd_IsKnown(d->ind, 1) != 0)
        call = GPhoneInd_GetValue(d->ind, 1);
    mode.raw = GPhoneSrv_GetMode(d->srv);
    if (d->pollService)
        d->pollService = 0;
    else if (d->pollSignal)
        d->pollSignal = 0;
    else {
        if (!mode.b.roam && call > 0 && service > 0)
            Timer_Start(d->timer, 25000);
        if (mode.b.active && service <= 0 && call <= 0) {
            d->pollService = 1;
            ret = 1;
        } else if (mode.b.type > 5 && service > 0 && call > 0) {
            d->pollSignal = 1;
            ret = 1;
        }
    }
    if (!d->pollService && !d->pollSignal) {
        GPhoneSrv_SyncLines(d->srv);
        GPhoneSrv_GetCalls(d->srv, &lines);
        for (i = 0; i < 7; i++) {
            if (i > 1) {
                if (lines[i].state != 0)
                    GPhoneSrv_SetLineState(d->srv, i + 1, 0);
            } else {
                switch (lines[i].state) {
                case 1:
                    if (call <= 0 && service <= 0)
                        GPhoneSrv_SetLineState(d->srv, i + 1, 0);
                    break;
                case 7:
                    if (call == 1 && d->reqId != 0
                        && (d->profile == 31 || (d->profile == 15 && d->line == i + 1))) {
                        GPhoneSrv_SetLineState(d->srv, i + 1, 0);
                        break;
                    }
                    if (Timer_Running(d->timer) == 0 && (call != 1 || d->f2fc != 0))
                        GPhoneSrv_SetLineState(d->srv, i + 1, 0);
                    break;
                case 4:
                    if (Timer_Running(d->timer) == 0)
                        GPhoneSrv_SetLineState(d->srv, i + 1, 0);
                    break;
                }
            }
        }
        GPhoneSrv_SyncLines(d->srv);
        if (GPhoneJob_GetState(d->job) == 1 && d->indPending) {
            GPhoneJob_Trigger(d->job);
            d->indPending = 0;
        }
        mode.raw = GPhoneSrv_GetMode(d->srv);
        if (mode.b.active || service > 0 || call > 0)
            ret = 3000;
    }
    return ret;
}
