/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Src0892c6d8 {
    char pad[0x14c];
    short w14c;
    char pad2[0x170 - 0x14e];
    int i170;
};

struct Msg0892c6d8 {
    char pad[28];
    int id;
};

struct Dst0892c6d8 {
    char pad[60];
    int i60;
    char pad2[136 - 64];
    Src0892c6d8 *src;
    char pad3[0x94 - 140];
    short w94;
    short w96;
};

void g0892c6d8(Dst0892c6d8 *a, Msg0892c6d8 *m) __asm__("FUN_0892c6d8");
void g0892c6d8(Dst0892c6d8 *a, Msg0892c6d8 *m)
{
    if (m->id == (int)0xc0000004) {
        if (a->w94 == -1) {
            a->i60 = a->src->i170;
            a->w96 = a->src->w14c;
        }
        a->i60 = a->src->i170;
        a->w94 = a->src->w14c;
    }
}
