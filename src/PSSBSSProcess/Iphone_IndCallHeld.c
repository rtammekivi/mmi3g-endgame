/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    char pad4[0x16c - 0x4];
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3d4 - 0x8];
    char ind[4];
};

int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Iphone_IndCallHeld(struct Iphone *h, unsigned int n, int a, int v) __asm__("FUN_08199c18");

void Iphone_IndCallHeld(struct Iphone *h, unsigned int n, int a, int v)
{
    struct GPhoneSrvLine *lines;
    int call = GPhoneInd_GetValue(h->ind, 0);

    GPhoneSrv_GetCalls(h->srv, &lines);
    switch (v) {
    case 0:
        if (call != 0) {
            if (lines[0].state == 6)
                GPhoneSrv_SetLineState(h->srv, 1, 5);
            if (lines[1].state == 6)
                GPhoneSrv_SetLineState(h->srv, 2, 0);
        } else {
            GPhoneSrv_SetLineState(h->srv, 1, 0);
            GPhoneSrv_SetLineState(h->srv, 2, 0);
        }
        break;
    case 1:
        GPhoneSrv_SetLineState(h->srv, 2, 6);
        break;
    case 2:
        GPhoneSrv_SetLineState(h->srv, 1, 6);
        GPhoneSrv_SetLineState(h->srv, 2, 6);
        break;
    }
    GPhoneInd_AtStart(h->ind);
}
