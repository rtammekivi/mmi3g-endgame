/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1104 - 0x8];
    unsigned int f1104;
};

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void Psc_ResetState(struct Psc *d, unsigned char sim) __asm__("FUN_08185c84");

void Psc_ResetState(struct Psc *d, unsigned char sim)
{
    unsigned short i;

    if (sim == 1)
        GPhoneSrv_SetSimState(d->srv, 0);
    GPhoneSrv_SetParam17(d->srv, 0);
    GPhoneSrv_SetParam7(d->srv, 0);
    i = 7;
    do {
        GPhoneSrv_SetLineState(d->srv, i, 0);
        i--;
    } while (i != 0);
    GPhoneSrv_SetRegState(d->srv, 0);
    GPhoneSrv_SetParam14(d->srv, -1, -1);
    d->f1104 = i;
}
