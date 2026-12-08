/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x15c - 0x4];
    int held;
    char pad160[0x16c - 0x160];
};

struct Hfp10Clcc {
    unsigned int open : 1;
    unsigned int indPending : 1;
    unsigned int pollCpas : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    unsigned int profile;
    char pad14[0x24c - 0x14];
    char job[0x358 - 0x24c];
    char timer[0x394 - 0x358];
    int slot[7];
    char pad3b0[0x464 - 0x3b0];
    char ind[0x588 - 0x464];
    char clcc[0x5d4 - 0x588];
    char clip[0x730 - 0x5d4];
    char ccwa[0x8c8 - 0x730];
    char cpas[4];
};

extern const char empty[] __asm__("d_0835944d+3");

int GPhoneSrv_GetLines(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815ba10");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
int GPhoneAtReq_Cancel(void *r) __asm__("FUN_08167d50");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
void FUN_081a2554(void *t) __asm__("FUN_081a2554");
void FUN_081a289c(void *t) __asm__("FUN_081a289c");

int Hfp10Clcc_Poll(struct Hfp10Clcc *h, int force) __asm__("FUN_08196ac0");

int Hfp10Clcc_Poll(struct Hfp10Clcc *d, int force)
{
    struct Hfp10Clcc *h = d;
    struct GPhoneSrvLine *lines;
    struct GPhoneSrvLine *calls;
    int ret = 30000;
    int n = 0;
    unsigned int c1 = 0;
    unsigned int c3 = 0;
    unsigned int c5 = 0;
    unsigned int c5h = 0;
    unsigned int c6 = 0;
    unsigned int c6h = 0;
    unsigned int c4 = 0;
    unsigned int c7 = 0;
    int service;
    int call = -1;
    int flag = 0;
    int checked = 0;
    int st;
    int in;
    int out;
    int mode;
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
            if (h->slot[i] != 0) {
                n++;
                switch (lines[i].state) {
                case 1:
                case 2:
                    c1++;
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
            for (i = 0; i < 7; i++)
                if (h->slot[i] == 0)
                    GPhoneSrv_SetLineState(h->srv, i + 1, 0);
        } else {
            out = 0;
            in = 0;
            st = GPhoneJob_GetState(h->job);
            mode = GPhoneSrv_GetMode(h->srv);
            if (c6 || c5 || c7 || c5h || c6h)
                in = 1;
            if (c1 || c4 || c3)
                out = 1;
            if ((st == 3 || st == 1) && h->profile == 15) {
                checked = 1;
                if ((mode & 7) > 5) {
                    if (in || out) {
                        h->pollCpas = 1;
                        ret = 1000;
                        flag = 1;
                    }
                } else if (in && out) {
                    h->pollCpas = 1;
                    ret = 1000;
                    flag = 1;
                }
            }
            if ((st == 3 || st == 1) && h->profile == 16) {
                checked = 1;
                if (in || out) {
                    h->pollCpas = 1;
                    ret = 1000;
                    flag = 1;
                }
            } else if ((st == 3 || st == 1) && h->profile - 31 <= 1) {
                checked = 1;
                if (in && out) {
                    h->pollCpas = 1;
                    ret = 1;
                    flag = 1;
                }
            }
            for (i = 0; i < 7; i++) {
                if (h->slot[i] == 0) {
                    if (h->indPending && calls[i].state == 1)
                        FUN_081a240c(h->clcc);
                    else if ((calls[i].state != 0) & !checked) {
                        h->pollCpas = 1;
                        ret = 3000;
                    } else
                        GPhoneSrv_SetLineState(h->srv, i + 1, 0);
                }
            }
        }
        if (service <= 0 && (c5 || c5h)) {
            GPhoneInd_AtStart(h->ind);
            flag = 1;
        } else if (c5 > 1)
            flag = 1;
        else {
            for (i = 0; i < 7; i++) {
                if (c5 && c4 && lines[i].state == 4)
                    GPhoneSrv_SetLineState(h->srv, i + 1, 7);
                if (lines[i].state == 7 && (c5 == 0 && service == 0))
                    GPhoneSrv_SetLineState(h->srv, i + 1, 4);
                if (lines[i].state == 2 && call == 3)
                    GPhoneSrv_SetLineState(h->srv, i + 1, 3);
                if (lines[i].state == 7 && calls[i].state == 0)
                    Timer_Start(h->timer, 35000);
                if (Timer_Running(h->timer) == 0 && lines[i].state == 7) {
                    GPhoneSrv_SetLineState(h->srv, i + 1, 0);
                    GPhoneSrv_SetLine(h->srv, i + 1, empty, 0, empty);
                }
            }
        }
        if (flag == 0) {
            GPhoneSrv_SyncLines(h->srv);
            if (GPhoneJob_GetState(h->job) == 1 && h->indPending) {
                GPhoneJob_Trigger(h->job);
                h->indPending = 0;
            }
            GPhoneAtReq_Cancel(h->cpas);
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
    FUN_081a2554(h->clip);
    FUN_081a289c(h->ccwa);
    if (ret == 30000) {
        if (flag)
            ret = 100;
        else if (n != 0 || service > 0 || call > 0)
            ret = 1000;
    }
    return ret;
}
