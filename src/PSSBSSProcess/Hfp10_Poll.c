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
        unsigned int : 8;
        unsigned int roam : 1;
        unsigned int : 8;
        unsigned int active : 1;
        unsigned int : 11;
    } b;
};

struct Hfp10 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollCalls : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int profile;
    char pad14[0x250 - 0x14];
    char job[0x350 - 0x250];
    int held;
    char timer[0x360 - 0x354];
    int polled;
    char pad364[0x418 - 0x364];
    char ind[4];
};

int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int Hfp10_Poll(struct Hfp10 *d) __asm__("FUN_08171cc4");

int Hfp10_Poll(struct Hfp10 *d)
{
    struct GPhoneSrvLine *lines;
    int ret = 60000;
    int i = 0;
    int service;
    int call = 0;
    union GPhoneMode mode;
    int st;

    service = GPhoneInd_GetValue(d->ind, 0);
    if (GPhoneInd_IsKnown(d->ind, 1) != 0)
        call = GPhoneInd_GetValue(d->ind, 1);
    mode.raw = GPhoneSrv_GetMode(d->srv);
    st = GPhoneJob_GetState(d->job);
    if (d->pollCalls) {
        if ((st == 3 || st == 1) && d->profile == 32 && service == 0 && call > 0) {
            if (d->polled == 0) {
                ret = 1000;
                d->polled = 1;
            } else {
                d->pollCalls = 0;
                d->polled = 0;
            }
        } else {
            d->pollCalls = 0;
            d->polled = 0;
        }
    } else if ((st == 3 || st == 1) && d->profile == 15) {
        if (mode.b.type > 5) {
            if (service > 0 || call > 0) {
                d->pollCalls = 1;
                ret = 1000;
            }
        } else if (service > 0 && call > 0) {
            d->pollCalls = 1;
            ret = 1000;
        }
    } else if ((st == 3 || st == 1) && d->profile == 16) {
        if (service > 0 || call > 0) {
            d->pollCalls = 1;
            ret = 1000;
        }
    } else if ((st == 3 || st == 1) && (unsigned int)(d->profile - 31) <= 1) {
        if (call > 0) {
            d->pollCalls = 1;
            ret = 500;
        }
    } else {
        if (!mode.b.roam && call > 0 && service > 0)
            Timer_Start(d->timer, 25000);
        if (mode.b.active && service <= 0 && call <= 0) {
            d->pollCalls = 1;
            ret = 3000;
        } else if (mode.b.type > 5 && service > 0 && call > 0) {
            d->pollCalls = 1;
            ret = 1;
        }
    }
    if (!d->pollCalls) {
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
                    if (Timer_Running(d->timer) == 0 && (call != 1 || d->held != 0))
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
