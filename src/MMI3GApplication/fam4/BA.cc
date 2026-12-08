/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
int h086865d4(char *, int) __asm__("FUN_08609dd0");
void f086865d4(char *self, int a) __asm__("FUN_086865d4");
void f086865d4(char *self, int a)
{
    char *q = self + 124;
    __asm__("" : "+r"(q));
    G g(*(const void **)(q + 8));
    h086865d4(self + 88, a);
}

int h086d7f14(char *, int) __asm__("FUN_08609dd0");
void f086d7f14(char *self, int a) __asm__("FUN_086d7f14");
void f086d7f14(char *self, int a)
{
    char *q = self + 64;
    __asm__("" : "+r"(q));
    G g(*(const void **)(q + 12));
    h086d7f14(self + 56, a);
}

int h086d828c(char *, int) __asm__("FUN_08609dd0");
void f086d828c(char *self, int a) __asm__("FUN_086d828c");
void f086d828c(char *self, int a)
{
    char *q = self + 64;
    __asm__("" : "+r"(q));
    G g(*(const void **)(q + 12));
    h086d828c(self + 32, a);
}
