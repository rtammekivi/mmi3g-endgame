/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN6Msg492nwEj=0x0807e738 _ZN6Msg492C1Eiii=0x08492f20 */

struct Msg492 {
    Msg492(int p, int k, int v);
    void *operator new(unsigned size) throw();
    char m_0[32];
};

extern "C" {
int G806fb00(int) __asm__("FUN_0806fb00");
int G849a0a0(int, const int *, const int *, int *, int *, Msg492 *) __asm__("FUN_0849a0a0");
}

void FUN_08492f60(int a, const int *b, const int *c) __asm__("FUN_08492f60");
void FUN_08492f60(int a, const int *b, const int *c)
{
    int L[2];
    int x = G806fb00(a + 20);
    Msg492 *m = new Msg492(x, *b, *c);
    L[1] = 200;
    L[0] = 0;
    G849a0a0(a + 0x88, b, c, &L[1], L, m);
}
