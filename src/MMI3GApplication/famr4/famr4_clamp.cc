/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti0886eb88 __asm__("d_09cfef64");
extern const char m0886eb88[] __asm__("s_0967a35c");
void tr0886eb88(char *, int, const char *, int) __asm__("FUN_08872378");
void st0886eb88(char *, unsigned char) __asm__("FUN_0886e744");
char *ga0886eb88(int) __asm__("FUN_091e44ca");
int up0886eb88(char *, int, int) __asm__("FUN_08c5c738");
void f0886eb88(char *self, const int &v) __asm__("FUN_0886eb88");
void f0886eb88(char *self, const int &v)
{
    CHBTrace t(&ti0886eb88);
    tr0886eb88(self, 0, m0886eb88, *(int *)(self + 32));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        if (v > 9)
            st0886eb88(ga0886eb88(*(int *)(self + 24)), 9);
        else
            st0886eb88(ga0886eb88(*(int *)(self + 24)), v);
        up0886eb88(ga0886eb88(*(int *)(self + 24)), 0, 1);
    }
}

extern const CHBTraceInfo ti0886ec28 __asm__("d_09cfef58");
extern const char m0886ec28[] __asm__("s_0967a378");
void tr0886ec28(char *, int, const char *, int) __asm__("FUN_08872378");
void st0886ec28(char *, unsigned char) __asm__("FUN_0886e7f4");
char *ga0886ec28(int) __asm__("FUN_091e44ca");
int up0886ec28(char *, int, int) __asm__("FUN_08c5c738");
void f0886ec28(char *self, const int &v) __asm__("FUN_0886ec28");
void f0886ec28(char *self, const int &v)
{
    CHBTrace t(&ti0886ec28);
    tr0886ec28(self, 0, m0886ec28, *(int *)(self + 32));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        if (v > 9)
            st0886ec28(ga0886ec28(*(int *)(self + 24)), 9);
        else
            st0886ec28(ga0886ec28(*(int *)(self + 24)), v);
        up0886ec28(ga0886ec28(*(int *)(self + 24)), 0, 3);
    }
}

extern const CHBTraceInfo ti0886ecc8 __asm__("d_09cfef4c");
extern const char m0886ecc8[] __asm__("s_0967a39c");
void tr0886ecc8(char *, int, const char *, int) __asm__("FUN_08872378");
void st0886ecc8(char *, unsigned char) __asm__("FUN_0886e79c");
char *ga0886ecc8(int) __asm__("FUN_091e44ca");
int up0886ecc8(char *, int, int) __asm__("FUN_08c5c738");
void f0886ecc8(char *self, const int &v) __asm__("FUN_0886ecc8");
void f0886ecc8(char *self, const int &v)
{
    CHBTrace t(&ti0886ecc8);
    tr0886ecc8(self, 0, m0886ecc8, *(int *)(self + 32));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        if (v > 9)
            st0886ecc8(ga0886ecc8(*(int *)(self + 24)), 9);
        else
            st0886ecc8(ga0886ecc8(*(int *)(self + 24)), v);
        up0886ecc8(ga0886ecc8(*(int *)(self + 24)), 0, 2);
    }
}

extern const CHBTraceInfo ti0886ed68 __asm__("d_09cfef40");
extern const char m0886ed68[] __asm__("s_0967a3bc");
void tr0886ed68(char *, int, const char *, int) __asm__("FUN_08872378");
void st0886ed68(char *, unsigned char) __asm__("FUN_0886e84c");
char *ga0886ed68(int) __asm__("FUN_091e44ca");
int up0886ed68(char *, int, int) __asm__("FUN_08c5c738");
void f0886ed68(char *self, const int &v) __asm__("FUN_0886ed68");
void f0886ed68(char *self, const int &v)
{
    CHBTrace t(&ti0886ed68);
    tr0886ed68(self, 0, m0886ed68, *(int *)(self + 32));
    if (*(int *)(self + 20) == 1 && *(int *)(self + 32) == 1) {
        if (v > 9)
            st0886ed68(ga0886ed68(*(int *)(self + 24)), 9);
        else
            st0886ed68(ga0886ed68(*(int *)(self + 24)), v);
        up0886ed68(ga0886ed68(*(int *)(self + 24)), 0, 4);
    }
}
