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
    char pad8[0x3d4 - 0x8];
    char ind[4];
};

extern char s_empty[] __asm__("d_08359863+1");

int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Iphone_IndCall(struct Iphone *h, unsigned int n, int a, int v) __asm__("FUN_081997a8");

void Iphone_IndCall(struct Iphone *h, unsigned int n, int a, int v)
{
    struct Iphone *g = h;
    struct GPhoneSrvLine *lines;
    int setup;

    GPhoneSrv_GetCalls(h->srv, &lines);
    setup = GPhoneInd_GetValue(h->ind, 1);
    if (v <= 0) {
        if (setup == 1) {
            if (lines[1].state == 7)
                GPhoneSrv_SetLine(h->srv, 1, lines[1].text, lines[1].type, lines[1].name);
            else
                GPhoneSrv_SetLine(h->srv, 1, s_empty, 0, s_empty);
            GPhoneSrv_SetLineState(g->srv, 1, 4);
        } else
            GPhoneSrv_SetLineState(h->srv, 1, 0);
        GPhoneSrv_SetLineState(g->srv, 2, 0);
    } else
        GPhoneSrv_SetLineState(h->srv, 1, 5);
}
