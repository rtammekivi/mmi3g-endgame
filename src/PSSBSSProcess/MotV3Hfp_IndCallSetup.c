/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 0x4];
};

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2fc - 0x8];
    char timer[0x380 - 0x2fc];
    char ind[4];
};

extern char d_08358814[] __asm__("d_08358814");
extern char d_08358818[] __asm__("d_08358814+4");

int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void MotV3Hfp_IndCallSetup(struct MotV3Hfp *h, unsigned int n, int a, int v) __asm__("FUN_0818e074");

void MotV3Hfp_IndCallSetup(struct MotV3Hfp *h, unsigned int n, int a, int v)
{
    struct GPhoneSrvLine *lines;
    int call = GPhoneInd_GetValue(h->ind, 0);

    switch (v) {
    case -1:
    case 0:
        if (call <= 0)
            GPhoneSrv_SetLineState(h->srv, 1, 0);
        else
            GPhoneSrv_SetLineState(h->srv, 1, 5);
        GPhoneSrv_GetCalls(h->srv, &lines);
        if (lines[1].state != 0) {
            GPhoneSrv_SetLine(h->srv, 1, d_08358818, 0, d_08358814);
            GPhoneSrv_SetLineState(h->srv, 2, 0);
        }
        break;
    case 1:
        if (call <= 0) {
            GPhoneSrv_SetLineState(h->srv, 1, 4);
            Timer_Start(h->timer, 5500);
        } else
            GPhoneSrv_SetLineState(h->srv, 2, 7);
        break;
    case 2:
        if (call <= 0)
            GPhoneSrv_SetLineState(h->srv, 1, 2);
        else {
            GPhoneSrv_SetLineState(h->srv, 1, 6);
            GPhoneSrv_SetLineState(h->srv, 2, 2);
        }
        break;
    case 3:
        if (call <= 0)
            GPhoneSrv_SetLineState(h->srv, 1, 3);
        else {
            GPhoneSrv_SetLineState(h->srv, 1, 6);
            GPhoneSrv_SetLineState(h->srv, 2, 3);
        }
        break;
    }
}
