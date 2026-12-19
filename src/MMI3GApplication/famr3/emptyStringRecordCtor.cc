extern char g_empty[] __asm__("d_09a31390");
struct S {
    S() : p(g_empty) {}
    char *p;
};
struct A { A(); char d[16]; };
struct Bt { Bt(); char d[48]; };
struct C { C(); char d[16]; };
struct T {
    virtual void key();
    T();
    int m4[2];
    S m12;
    S m16;
    A m20;
    Bt m36;
    S m84;
    S m88;
    int m92[5];
    S m112;
    int m116;
    S m120;
    int m124[2];
    S m132;
    int m136[3];
    S m148;
    int m152;
    S m156;
    C m160;
    S m176;
};
T::T()
{
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN1AC1Ev=0x080642b0 _ZN2BtC1Ev=0x08099b5c _ZN1CC1Ev=0x08073e7c _ZTV1T=0x09985d10 _ZN1TC2Ev=0x085ad8d8 _ZN1TC1Ev=0x085bc214 */
