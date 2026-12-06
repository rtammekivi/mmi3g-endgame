/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
void C084abc7c(int *, int) __asm__("FUN_084abc7c");
void S084ab890(int, int *) __asm__("FUN_084ab890");
void D084ab06c(int *) __asm__("FUN_084ab06c");

int FUN_084abcc8(int a, int b)
{
    int fr[4];
    if (a != b) {
        C084abc7c(fr, b);
        S084ab890(a, fr);
        D084ab06c(fr);
    }
    return a;
}

void C08484914(int *) __asm__("FUN_08484914");
int Q08484e4c(int, int *) __asm__("FUN_08484e4c");
void D0848492a(int *) __asm__("FUN_0848492a");

int FUN_08484ec0(int a)
{
    int fr[2];
    C08484914(fr);
    int r = Q08484e4c(a, fr);
    D0848492a(fr);
    return r;
}

void C3_08484914(int *, int, int *) __asm__("FUN_08484914");
int Q08484bb0(int, int *) __asm__("FUN_08484bb0");

int FUN_08484c08(int a, int b)
{
    int fr[3];
    fr[2] = 0;
    C3_08484914(fr, b, fr + 2);
    int r = Q08484bb0(a, fr);
    D0848492a(fr);
    return r;
}

struct Str {
    int m_p[3];
};
void K08078b38(Str *, int) __asm__("FUN_08078b38");

Str FUN_08481558(int a)
{
    Str r;
    K08078b38(&r, a + 4);
    return r;
}
}
