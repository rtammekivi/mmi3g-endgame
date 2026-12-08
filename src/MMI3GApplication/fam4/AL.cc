/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B086a21a8 { int x, y, z; };
void c086a21a8(B086a21a8 *, int, int *) __asm__("FUN_086a13c0");
int g086a21a8(char *, B086a21a8 *) __asm__("FUN_086a2150");
void d086a21a8(B086a21a8 *) __asm__("FUN_086a13d6");
int f086a21a8(char *self, int a) __asm__("FUN_086a21a8");
int f086a21a8(char *self, int a)
{
    B086a21a8 b;
    b.z = 0;
    c086a21a8(&b, a, &b.z);
    int r = g086a21a8(self, &b);
    d086a21a8(&b);
    return r;
}

struct B086bd280 { int x, y, z; };
void c086bd280(B086bd280 *, int, int *) __asm__("FUN_086bcd1c");
int g086bd280(char *, B086bd280 *) __asm__("FUN_086bd228");
void d086bd280(B086bd280 *) __asm__("FUN_086bcd44");
int f086bd280(char *self, int a) __asm__("FUN_086bd280");
int f086bd280(char *self, int a)
{
    B086bd280 b;
    b.z = 0;
    c086bd280(&b, a, &b.z);
    int r = g086bd280(self, &b);
    d086bd280(&b);
    return r;
}

struct B086ccca8 { int x, y, z; };
void c086ccca8(B086ccca8 *, int, int *) __asm__("FUN_086cc612");
int g086ccca8(char *, B086ccca8 *) __asm__("FUN_086ccc50");
void d086ccca8(B086ccca8 *) __asm__("FUN_086cc628");
int f086ccca8(char *self, int a) __asm__("FUN_086ccca8");
int f086ccca8(char *self, int a)
{
    B086ccca8 b;
    b.z = 0;
    c086ccca8(&b, a, &b.z);
    int r = g086ccca8(self, &b);
    d086ccca8(&b);
    return r;
}

struct B086f4648 { int x, y, z; };
void c086f4648(B086f4648 *, int, int *) __asm__("FUN_086f4476");
int g086f4648(char *, B086f4648 *) __asm__("FUN_086f45f0");
void d086f4648(B086f4648 *) __asm__("FUN_086f2ba6");
int f086f4648(char *self, int a) __asm__("FUN_086f4648");
int f086f4648(char *self, int a)
{
    B086f4648 b;
    b.z = 0;
    c086f4648(&b, a, &b.z);
    int r = g086f4648(self, &b);
    d086f4648(&b);
    return r;
}
