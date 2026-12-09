#include <string.h>
#include "vgi.h"

typedef struct VGIStateSetup {
    int unk00[4];
    int f10;
    int unk14[6];
    int f2c;
    int unk30[4];
    struct {
        int unk00[6];
        int f18;
        int unk1c;
        int f20;
        int f24;
    } s;
    char unk68[0x2bc - 0x68 - 0];
    struct {
        int unk00[2];
        int f08;
        int f0c;
        int unk10[1];
        void *paintImage;
    } t;
} VGIStateSetup;

void vgiStateSetup(VGIStateSetup *st, int a, int b, int c, int d, int e, int f)
{
    if (st->t.paintImage != 0)
        vgiImageRelease((VGITableNode *)vgiPaintImage(st->t.paintImage), 2);
    memset(st, 0, 0x314);
    st->t.f08 = a;
    st->t.f0c = b;
    st->s.f20 = c;
    st->s.f24 = d;
    st->s.f18 = e;
    st->f2c = f;
    st->f10 = 0;
}
