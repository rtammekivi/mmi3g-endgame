/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    char pad0[0x16c];
    int active;
};

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x300 - 0x8];
    char timer[0x384 - 0x300];
    char ind[4];
};

extern char s_empty[] __asm__("d_0835697b+1");

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int GPhoneInd_IsKnown(void *ind, unsigned int n) __asm__("FUN_08167afc");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void N6310_UrcRing(struct N6310 *h, char **line, int *status) __asm__("FUN_08177dac");

void N6310_UrcRing(struct N6310 *h, char **line, int *status)
{
    struct GPhoneSrvLine *lines;

    GPhoneSrv_GetCalls(h->srv, &lines);
    GPhoneSrv_SetLineState(h->srv, 1, 4);
    if (lines->active != 0) {
        GPhoneSrv_SetLineState(h->srv, 2, 0);
        GPhoneSrv_SetLine(h->srv, 1, s_empty, 0, s_empty);
    }
    GPhoneInd_AtStart(h->ind);
    if (GPhoneInd_IsKnown(h->ind, 1) != 0)
        Timer_Start(h->timer, 12000);
    else
        Timer_Start(h->timer, 6500);
}
