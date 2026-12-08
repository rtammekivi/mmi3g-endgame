/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvType {
    char pad0[0x2c];
    unsigned int f2c;
};

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x15c - 0x4];
    int held;
    char pad160[0x16c - 0x160];
};

struct HfpClip {
    char number[0xa4];
    unsigned int type;
    char name[4];
};

struct MotHfp15 {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollCpas : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x24c - 0x8];
    char job[0x324 - 0x24c];
    char timer[0x360 - 0x324];
    int slot[7];
    char pad37c[0x450 - 0x37c];
    char ind[0x5c0 - 0x450];
    char clcc[0x71c - 0x5c0];
    char ccwa[0x8d4 - 0x71c];
    char cpas[4];
};

extern const char empty[] __asm__("d_08359005+3");

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
struct HfpClip *FUN_081a2536(void *c) __asm__("FUN_081a2536");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int Timer_Start(void *timer, unsigned int ms) __asm__("FUN_08104e08");
void FUN_081a2554(void *t) __asm__("FUN_081a2554");
void FUN_081a289c(void *t) __asm__("FUN_081a289c");

int MotHfp15_Poll(struct MotHfp15 *h, int force) __asm__("FUN_08193400");

static __inline__ void MotHfp15_SetCallLine(struct MotHfp15 *h, int service, int call)
{
    struct HfpClip *clip;

    if (service > 0)
        GPhoneSrv_SetLineState(h->srv, 1, 5);
    else
        switch (call) {
        case 1:
            clip = FUN_081a2536(h->clcc);
            GPhoneSrv_SetLineState(h->srv, 1, 4);
            if (clip != 0)
                GPhoneSrv_SetLine(h->srv, 1, clip->number, clip->type, clip->name);
            break;
        case 2:
            GPhoneSrv_SetLineState(h->srv, 1, 2);
            break;
        case 3:
            GPhoneSrv_SetLineState(h->srv, 1, 3);
            break;
        }
}

#define MOTHFP15_UPDATE() \
    do { \
        if ((c12 != 0) & (call == 0)) { \
            flag = 1; \
            break; \
        } \
        if (((service > 0) | (call > 0)) && n == 0 \
            && (GPhoneSrv_GetType(h->srv)->f2c == 2 || GPhoneSrv_GetType(h->srv)->f2c == 3)) { \
            MotHfp15_SetCallLine(h, service, call); \
            break; \
        } \
        for (i = 0; i < 7; i++) { \
            if ((c5 != 0) & (c4 != 0) && lines[i].state == 4) \
                GPhoneSrv_SetLineState(h->srv, i + 1, 7); \
            if ((lines[i].state == 2) & (call == 3)) \
                GPhoneSrv_SetLineState(h->srv, i + 1, 3); \
            if (lines[i].state == 7 && calls[i].state == 0) \
                Timer_Start(h->timer, 35000); \
            if (Timer_Running(h->timer) == 0 && lines[i].state == 7) { \
                GPhoneSrv_SetLineState(h->srv, i + 1, 0); \
                GPhoneSrv_SetLine(h->srv, i + 1, empty, 0, empty); \
            } \
        } \
    } while (0)

int MotHfp15_Poll(struct MotHfp15 *d, int force)
{
    struct MotHfp15 *h = d;
    struct GPhoneSrvLine *lines;
    struct GPhoneSrvLine *calls;
    int ret = 30000;
    int n = 0;
    unsigned int c12 = 0;
    unsigned int c5 = 0;
    unsigned int c5h = 0;
    unsigned int c4 = 0;
    unsigned int c3 = 0;
    unsigned int c6 = 0;
    unsigned int c6h = 0;
    unsigned int c7 = 0;
    int service;
    int call = -1;
    int flag = 0;
    int i;

    calls = 0;
    lines = 0;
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
                case 2:
                    c12++;
                    break;
                case 3:
                    c3++;
                    break;
                case 4:
                    c4++;
                    break;
                case 5:
                    if (lines[i].held == 0)
                        c5++;
                    else
                        c5h++;
                    break;
                case 6:
                    if (lines[i].held == 0)
                        c6++;
                    else
                        c6h++;
                    break;
                case 7:
                    c7++;
                    break;
                }
            }
        }
        if (h->pollCpas) {
            h->pollCpas = 0;
            MOTHFP15_UPDATE();
        } else if (service <= 0 && (c5h | c5)) {
            GPhoneInd_AtStart(h->ind);
            flag = 1;
            h->pollCpas = 1;
        } else if (c5 > 1) {
            flag = 1;
            h->pollCpas = 1;
        } else
            MOTHFP15_UPDATE();
        if (flag == 0) {
            GPhoneSrv_SyncLines(h->srv);
            if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
            GPhoneAtReq_Cancel(h->cpas);
        }
    } else if ((service > 0) | (call > 0)) {
        for (i = 0; i < 7; i++)
            GPhoneSrv_SetLineState(h->srv, i + 1, 0);
        if (service > 0)
            GPhoneSrv_SetLineState(h->srv, 1, 5);
        else {
            MotHfp15_SetCallLine(h, 0, call);
            GPhoneSrv_SyncLines(h->srv);
        }
    } else if (h->pollCpas) {
        h->pollCpas = 0;
        GPhoneAtReq_Start(h->cpas);
    } else {
        h->pollCpas = 1;
        ret = 100;
    }
    for (i = 0; i < 7; i++)
        h->slot[i] = 0;
    FUN_081a2554(h->clcc);
    FUN_081a289c(h->ccwa);
    if (flag)
        ret = 100;
    else if (n != 0 || service > 0 || call > 0)
        ret = 1000;
    return ret;
}
