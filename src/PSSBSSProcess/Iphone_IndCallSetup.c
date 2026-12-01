/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    int id;
    char text[0xa1];
    char padA9[0xac - 0xa9];
    unsigned int type;
    char name[0xa1];
    char pad151[0x16c - 0x151];
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    short sub;
    char pad16[0x248 - 0x16];
    char job[0x350 - 0x248];
    char timer[0x3d4 - 0x350];
    char ind[4];
};

extern char s_empty[] __asm__("d_08359863+1");
extern char s_unknown[] __asm__("d_08359863+5");

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void Iphone_IndCallSetup(struct Iphone *h, unsigned int n, int a, int v) __asm__("FUN_08199860");

void Iphone_IndCallSetup(struct Iphone *h, unsigned int n, int a, int v)
{
    struct GPhoneSrvLine *lines;
    int call;
    int st;

    GPhoneSrv_GetCalls(h->srv, &lines);
    call = GPhoneInd_GetValue(h->ind, 0);
    st = GPhoneJob_GetState(h->job);
    switch (v) {
    case -1:
    case 0:
        if (call <= 0)
            GPhoneSrv_SetLineState(h->srv, 1, 0);
        else
            GPhoneSrv_SetLineState(h->srv, 1, 5);
        if (lines[1].state != 0) {
            if ((st == 3 || st == 1) && h->code == 32)
                GPhoneSrv_SetLine(h->srv, 1, lines[1].text, lines[1].type, lines[1].name);
            else if ((st == 3 || st == 1) && h->code == 31)
                ;
            else if ((st == 3 || st == 1) && h->code == 15 && h->sub == 2)
                ;
            else
                { register const char *u __asm__ ("r6") = s_unknown; GPhoneSrv_SetLine(h->srv, 1, u, 0, s_empty); }
            GPhoneSrv_SetLineState(h->srv, 2, 0);
        }
        break;
    case 1:
        if (call <= 0) {
            GPhoneSrv_SetLineState(h->srv, 1, 4);
            Timer_Start(h->timer, 10000);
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
