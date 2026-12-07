/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN3TmpD1Ev=0x08305d40 */

struct Tmp {
    int a, b;
    ~Tmp() __asm__("FUN_08305d40");
};
Tmp g1(int a, int b) __asm__("FUN_08f5b5a8");

struct R4ce4 {
    int a, b, c;
};
R4ce4 c1(const Tmp &t) __asm__("FUN_08329238");
int c2(const Tmp &t) __asm__("FUN_08329088");
long long c3(const Tmp &t) __asm__("FUN_0832914c");

R4ce4 f087a4ce4(void *self, int a, int b) __asm__("FUN_087a4ce4");
R4ce4 f087a4ce4(void *self, int a, int b)
{
    Tmp t = g1(a, b);
    return c1(t);
}

int f087a4d24(void *self, int a, int b) __asm__("FUN_087a4d24");
int f087a4d24(void *self, int a, int b)
{
    Tmp t = g1(a, b);
    return c2(t);
}

long long f087a4d60(void *self, int a, int b) __asm__("FUN_087a4d60");
long long f087a4d60(void *self, int a, int b)
{
    Tmp t = g1(a, b);
    return c3(t);
}

long long c4(const Tmp &t) __asm__("FUN_083290cc");
long long f087a4da4(void *self, int a, int b) __asm__("FUN_087a4da4");
long long f087a4da4(void *self, int a, int b)
{
    Tmp t = g1(a, b);
    return c4(t);
}
