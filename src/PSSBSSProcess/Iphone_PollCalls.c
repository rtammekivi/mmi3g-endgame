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
        unsigned int : 17;
        unsigned int active : 1;
        unsigned int : 11;
    } b;
};

struct Iphone {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollService : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int profile;
    char pad14[0x248 - 0x14];
    char job[0x350 - 0x248];
    char timer[0x3d4 - 0x350];
    char ind[4];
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

int Iphone_PollCalls(struct Iphone *d) __asm__("FUN_08199fd4");

int Iphone_PollCalls(struct Iphone *d)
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
    if (d->pollService)
        d->pollService = 0;
    else {
        st = GPhoneJob_GetState(d->job);
        if ((st == 3 || st == 1) && d->profile == 15) {
            if (mode.b.type > 5) {
                if (service > 0 || call > 0) {
                    d->pollService = 1;
                    ret = 1000;
                }
            } else if (service > 0 && call > 0) {
                d->pollService = 1;
                ret = 1000;
            }
        } else if ((st == 3 || st == 1) && d->profile == 16) {
            if (service > 0 || call > 0) {
                d->pollService = 1;
                ret = 1000;
            }
        } else if ((st == 3 || st == 1) && (d->profile == 31 || d->profile == 32)) {
            if (service > 0 && call > 0) {
                d->pollService = 1;
                ret = 1;
            }
        } else if (mode.b.active && service <= 0 && call <= 0) {
            d->pollService = 1;
            ret = 3000;
        } else if (mode.b.type > 5 && service > 0 && call > 0) {
            d->pollService = 1;
            ret = 1;
        }
    }
    if (!d->pollService) {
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
