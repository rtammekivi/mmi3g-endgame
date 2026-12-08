/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN6Msg20enwEj=0x0807e738 _ZN6Msg20eC1Eiii=0x0848eba0 */

struct Msg20e {
    Msg20e(int p, int k, int v);
    void *operator new(unsigned size) throw();
    char m_0[56];
    char m_38[24];
    int m_50;
    char m_54[20];
    char m_4c[8];
};

extern "C" {
int G806ee48(int, int) __asm__("FUN_0806ee48");
int G8060c80(int, int) __asm__("FUN_08060c80");
int G80641d0(void *, int) __asm__("FUN_080641d0");
void G806f404(int, int, Msg20e *) __asm__("FUN_0806f404");
}

void FUN_0848e20c(int a, int b, const int *c) __asm__("FUN_0848e20c");
void FUN_0848e20c(int a, int b, const int *c)
{
    int k = G806ee48(a, 0x80000000);
    if (k >= 0) {
        int s = G8060c80(a + 16, k) + 8;
        Msg20e *m = new Msg20e(s, 0x200, 0x80000000);
        int *q = (int *)((char *)m + 56);
        G80641d0((char *)m + 76, b);
        q[6] = *c;
        G806f404(a, k, m);
    }
}
