/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M09028628 {
    char h[6];
    short code;
    int pad;
    int z;
    int a;
    char rest[2056 - 20];
};
void s09028628(void *, int, int, int) __asm__("FUN_09027604");
void f09028628(int a, int b, int c) __asm__("FUN_09028628");
void f09028628(int a, int b, int c)
{
    M09028628 m;
    m.a = a;
    m.code = 1061;
    m.z = 0;
    s09028628(&m, 8, b, c);
}

struct M090286d4 {
    char h[6];
    short code;
    int pad;
    int z;
    int a;
    char rest[2056 - 20];
};
void s090286d4(void *, int, int, int) __asm__("FUN_09027604");
void f090286d4(int a, int b, int c) __asm__("FUN_090286d4");
void f090286d4(int a, int b, int c)
{
    M090286d4 m;
    m.a = a;
    m.code = 1061;
    m.z = 2;
    s090286d4(&m, 8, b, c);
}

struct M09028710 {
    char h[6];
    short code;
    int pad;
    int z;
    int a;
    char rest[2056 - 20];
};
void s09028710(void *, int, int, int) __asm__("FUN_09027604");
void f09028710(int a, int b, int c) __asm__("FUN_09028710");
void f09028710(int a, int b, int c)
{
    M09028710 m;
    m.a = a;
    m.code = 1061;
    m.z = 4;
    s09028710(&m, 8, b, c);
}

struct M0902874c {
    char h[6];
    short code;
    int pad;
    int z;
    int a;
    char rest[2056 - 20];
};
void s0902874c(void *, int, int, int) __asm__("FUN_09027604");
void f0902874c(int a, int b, int c) __asm__("FUN_0902874c");
void f0902874c(int a, int b, int c)
{
    M0902874c m;
    m.a = a;
    m.code = 1061;
    m.z = 3;
    s0902874c(&m, 8, b, c);
}
