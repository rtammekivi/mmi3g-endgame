/* cflags: -gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
void gc5b4(char *, int, int, int) __asm__("FUN_089fc518");
void f089fc5b4(char *self) __asm__("FUN_089fc5b4");
void f089fc5b4(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    gc5b4(self, o[4], o[5], o[6]);
}
void gc72c(char *, int, int, int) __asm__("FUN_089fc6ac");
void f089fc72c(char *self) __asm__("FUN_089fc72c");
void f089fc72c(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    gc72c(self, o[4], o[5], o[6]);
}
int gc67c(char *, int, int, int, int) __asm__("FUN_089fc5dc");
int f089fc67c(char *self) __asm__("FUN_089fc67c");
int f089fc67c(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    return gc67c(self, o[4], o[5], o[6], o[7]);
}
int gce48(char *, int, int, int, int) __asm__("FUN_089fcd98");
int f089fce48(char *self) __asm__("FUN_089fce48");
int f089fce48(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    return gce48(self, *(int *)((char *)o[5] + 0x1730), o[5], o[6], o[7]);
}
int gcfc4(char *, int, int, int, int, int, int) __asm__("FUN_089fce7c");
int f089fcfc4(char *self) __asm__("FUN_089fcfc4");
int f089fcfc4(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    return gcfc4(self, o[4], o[5], o[6], o[7], o[4], o[1]);
}
int gd7c0(char *, int, int, int, int, int, int, int) __asm__("FUN_089fd7c0");
int f089fd7c0(char *self) __asm__("FUN_089fd7c0");
int f089fd7c0(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    return gd7c0(self, o[8], o[11], o[9], o[10], o[5], o[6], o[7]);
}
void gda54(char *, int, int, int) __asm__("FUN_089fd9a4");
void f089fda54(char *self) __asm__("FUN_089fda54");
void f089fda54(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    *(int *)(self + 0x2b0) = 0;
    gda54(self, o[4], o[5], o[6]);
}
int ge318(char *, int, int, int, int, int) __asm__("FUN_089fe26c");
int f089fe318(char *self) __asm__("FUN_089fe318");
int f089fe318(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    return ge318(self, o[6], o[7], o[4], o[5], o[8]);
}
void gd074(char *, int, int) __asm__("FUN_089fcffc");
void f089fd074(char *self) __asm__("FUN_089fd074");
void f089fd074(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    int q = o[4];
    gd074(self, *(int *)(q + 136), q);
}
void gd67c(char *, int, int) __asm__("FUN_089fd604");
void f089fd67c(char *self) __asm__("FUN_089fd67c");
void f089fd67c(char *self)
{
    int *o = *(int **)(self + 0x2ac);
    gd67c(self, o[5], o[6]);
}
void g8774() __asm__("FUN_089f7730");
void f089f8774() __asm__("FUN_089f8774");
void f089f8774() { g8774(); }
void g51e0() __asm__("FUN_0805e680");
void f089f51e0() __asm__("FUN_089f51e0");
void f089f51e0() { g51e0(); }
int f089f8a1c(char *self, int a) __asm__("FUN_089f8a1c");
int f089f8a1c(char *self, int a)
{
    if (!a)
        return 0;
    *(int *)(self + 0x320) = a;
    return 1;
}
typedef int (*F9676)(char *);
int f089f9676(char *self) __asm__("FUN_089f9676");
int f089f9676(char *self) { return (*(F9676 **)(self + 0x334))[10](self); }
int f089f9e3c(char *self) __asm__("FUN_089f9e3c");
int f089f9e3c(char *self) { return (*(F9676 **)(self + 0x334))[11](self); }
void f089fbc5c(char *self) __asm__("FUN_089fbc5c");
void f089fbc5c(char *self) { *(int *)(self + 0x2d0) = 0; }
int *fnd2(char *, int) __asm__("FUN_089f77d8");
int g2fb(char *) __asm__("FUN_089fb380");
int f089fb398(char *self, int key) __asm__("FUN_089fb398");
int f089fb398(char *self, int key)
{
    int *n = fnd2(self, key);
    if (!n)
        return g2fb(self);
    return n[13];
}
int f089f9eac(char *self, int key, int bit) __asm__("FUN_089f9eac");
int f089f9eac(char *self, int key, int bit)
{
    int *n = fnd2(self, key);
    if (n)
        return (n[3] >> bit) & 1;
    return 0;
}
