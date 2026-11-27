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
        unsigned int : 1;
        unsigned int f4 : 3;
        unsigned int : 4;
        unsigned int f11 : 1;
        unsigned int : 8;
        unsigned int active : 1;
        unsigned int : 11;
    } b;
};

struct MotV3Hfp {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollService : 1;
    unsigned int pollSignal : 1;
    unsigned int : 28;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int profile;
    char pad14[0x248 - 0x14];
    char job[0x2fc - 0x248];
    char timer[0x380 - 0x2fc];
    char ind[0x6f0 - 0x380];
    char at[4];
};

int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");

int MotV3Hfp_Poll(struct MotV3Hfp *d) __asm__("FUN_0818e640");

int MotV3Hfp_Poll(struct MotV3Hfp *d)
{
    struct GPhoneSrvLine *lines;
    int ret = 60000;
    int i;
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
    else if (mode.b.active && service <= 0 && call <= 0) {
        d->pollService = 1;
        if (d->profile == 32 && (int)mode.b.f4 > 0 && (int)mode.b.f11 > 0)
            ret = 3000;
        else
            ret = 1;
    } else if (mode.b.type > 5 && service > 0 && call > 0) {
        d->pollSignal = 1;
        ret = 1;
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
                case 2:
                case 3:
                    GPhoneAtReq_Start(d->at);
                    break;
                case 7:
                    if (call == 1)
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
