#include "scp.h"

typedef struct Sig2 {
    int a0;
    int flag4;
    StarRec_PAL_Sema semA;
    int a12;
    int flag16;
    StarRec_PAL_Sema semB;
    int a24[2];
    int flag32;
} Sig2;

typedef struct Sig2Owner {
    int a[4];
    Sig2 *s;
} Sig2Owner;

int sSig2_Signal(Sig2Owner *o) __asm__("FUN_00038c4c");

int sSig2_Signal(Sig2Owner *o)
{
    Sig2 *s;

    if (o == NULL) {
        return 2;
    }
    s = o->s;
    if (s == NULL) {
        return 2;
    }
    s->flag32 = 1;
    if (s->semA == NULL) {
        return 2;
    }
    s->flag4 = 1;
    if (StarRec_PAL_SemaSignal(s->semA) != 0) {
        return 4;
    }
    if (s->semB == NULL) {
        return 2;
    }
    s->flag16 = 1;
    return StarRec_PAL_SemaSignal(s->semB) != 0 ? 4 : 0;
}
