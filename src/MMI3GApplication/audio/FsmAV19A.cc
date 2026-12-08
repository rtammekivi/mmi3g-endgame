/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void put083662bc(int, int *) __asm__("FUN_083662bc");
void f083659a0(char *self, int x) __asm__("FUN_083659a0");

void f083659a0(char *self, int x)
{
    int v = 14;
    switch (x) {
    case 0: v = 0; break;
    case 1: v = 1; break;
    case 2: v = 2; break;
    case 3: v = 3; break;
    case 4: v = 5; break;
    case 5: v = 6; break;
    case 6: v = 7; break;
    default: v = 1; break;
    }
    put083662bc(*(int *)(self + 32), &v);
}

struct L08363ba8 {
    int a;
    char b;
    int c;
};
void g083508b0(char *, int *, char *, int *) __asm__("FUN_083508b0");
void f08363ba8(char *self, int *p) __asm__("FUN_08363ba8");

void f08363ba8(char *self, int *p)
{
    register char *o __asm__("r0") = *(char **)(self + 124 + 28);
    L08363ba8 l;
    l.c = ((int *)o)[0x14c / 4];
    l.a = 1;
    l.b = *p;
    g083508b0(o + 0x89c, &l.a, &l.b, &l.c);
}
