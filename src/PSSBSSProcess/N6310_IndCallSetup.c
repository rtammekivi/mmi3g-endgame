/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 0x4];
};

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x300 - 0x8];
    char timer[0x384 - 0x300];
    char ind[4];
};

extern char s_empty[] __asm__("d_0835697b+1");
extern char s_unknown[] __asm__("d_0835697b+5");

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void N6310_IndCallSetup(struct N6310 *h, unsigned int n, int a, int v) __asm__("FUN_08176590");

void N6310_IndCallSetup(struct N6310 *h, unsigned int n, int a, int v)
{
    struct GPhoneSrvLine *lines;
    int call;

    call = GPhoneInd_GetValue(h->ind, 0);
    switch (v) {
    case -1:
    case 0:
        if (call <= 0)
            GPhoneSrv_SetLineState(h->srv, 1, 0);
        else
            GPhoneSrv_SetLineState(h->srv, 1, 5);
        GPhoneSrv_GetCalls(h->srv, &lines);
        if (lines[1].state == 0)
            break;
        GPhoneSrv_SetLine(h->srv, 1, s_unknown, 0, s_empty);
        GPhoneSrv_SetLineState(h->srv, 2, 0);
        break;
    case 1:
        if (call <= 0) {
            GPhoneSrv_SetLineState(h->srv, 1, 4);
            Timer_Start(h->timer, 12000);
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
