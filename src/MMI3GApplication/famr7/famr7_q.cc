/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9X08fc5334C1Ei=0x08fd14c4 _ZN9X08fc5334nwEj=0x0807e738 _ZN9X08fc58e0C1Ei=0x08fd14c4 _ZN9X08fc58e0nwEj=0x0807e738 _ZN9X08fc5a34C1Ei=0x08fd14c4 _ZN9X08fc5a34nwEj=0x0807e738 _ZN9X08fc7624C1Ei=0x08fd14c4 _ZN9X08fc7624nwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fc5334 __asm__("d_09d786b4");
extern const char m108fc5334[] __asm__("s_0996608c");
extern const char m208fc5334[] __asm__("s_099637ec");
extern const char m308fc5334[] __asm__("s_09965b2c");
extern const char m408fc5334[] __asm__("s_099660c0");
extern const char m508fc5334[] __asm__("s_099660fc");
int look108fc5334(int, const char *, int **) __asm__("FUN_0804beb0");
int look208fc5334(int, const char *, int **) __asm__("FUN_0804cd3c");
int cvt08fc5334(int, int *) __asm__("FUN_08fbd900");
struct X08fc5334 {
    int a, b;
    X08fc5334(int v);
    static void *operator new(unsigned) throw();
};
void f08fc5334(void *self, char **o, int v) __asm__("FUN_08fc5334");
void f08fc5334(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc5334);
    if (o) {
        if (!v)
            t.error(m108fc5334);
        else {
            int *h1 = 0;
            int *h2 = 0;
            if (look108fc5334(v, m208fc5334, &h1) != 0 || look208fc5334(v, m308fc5334, &h2) != 0)
                t.error(m408fc5334);
            else {
                char *vt = *o + 252;
                int r = cvt08fc5334(0x996dbac, h1);
                int *p = h2;
                X08fc5334 *x = new X08fc5334(v);
                if (((int (*)(char **, int, int, X08fc5334 *))*(void **)(vt + 40))(o, r, *p, x) != 1)
                    t.error(m508fc5334);
            }
        }
    }
}

extern const CHBTraceInfo ti08fc58e0 __asm__("d_09d78684");
extern const char m108fc58e0[] __asm__("s_099663f8");
extern const char m208fc58e0[] __asm__("s_09966428");
extern const char m308fc58e0[] __asm__("s_09966434");
extern const char m408fc58e0[] __asm__("s_09966440");
extern const char m508fc58e0[] __asm__("s_09966478");
int look108fc58e0(int, const char *, int **) __asm__("FUN_0804beb0");
int look208fc58e0(int, const char *, int **) __asm__("FUN_0804cd3c");
int cvt08fc58e0(int, int *) __asm__("FUN_08fbd900");
struct X08fc58e0 {
    int a, b;
    X08fc58e0(int v);
    static void *operator new(unsigned) throw();
};
void f08fc58e0(void *self, char **o, int v) __asm__("FUN_08fc58e0");
void f08fc58e0(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc58e0);
    if (o) {
        if (!v)
            t.error(m108fc58e0);
        else {
            int *h1 = 0;
            int *h2 = 0;
            if (look108fc58e0(v, m208fc58e0, &h1) != 0 || look208fc58e0(v, m308fc58e0, &h2) != 0)
                t.error(m408fc58e0);
            else {
                char *vt = *o + 252;
                int r = cvt08fc58e0(0x996da5c, h1);
                int *p = h2;
                X08fc58e0 *x = new X08fc58e0(v);
                if (((int (*)(char **, int, int, X08fc58e0 *))*(void **)(vt + 48))(o, r, *p, x) != 1)
                    t.error(m508fc58e0);
            }
        }
    }
}

extern const CHBTraceInfo ti08fc5a34 __asm__("d_09d78654");
extern const char m108fc5a34[] __asm__("s_099664b8");
extern const char m208fc5a34[] __asm__("s_09966428");
extern const char m308fc5a34[] __asm__("s_09966434");
extern const char m408fc5a34[] __asm__("s_099664f4");
extern const char m508fc5a34[] __asm__("s_09966538");
int look108fc5a34(int, const char *, int **) __asm__("FUN_0804beb0");
int look208fc5a34(int, const char *, int **) __asm__("FUN_0804cd3c");
int cvt08fc5a34(int, int *) __asm__("FUN_08fbd900");
struct X08fc5a34 {
    int a, b;
    X08fc5a34(int v);
    static void *operator new(unsigned) throw();
};
void f08fc5a34(void *self, char **o, int v) __asm__("FUN_08fc5a34");
void f08fc5a34(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc5a34);
    if (o) {
        if (!v)
            t.error(m108fc5a34);
        else {
            int *h1 = 0;
            int *h2 = 0;
            if (look108fc5a34(v, m208fc5a34, &h1) != 0 || look208fc5a34(v, m308fc5a34, &h2) != 0)
                t.error(m408fc5a34);
            else {
                char *vt = *o + 252;
                int r = cvt08fc5a34(0x996da5c, h1);
                int *p = h2;
                X08fc5a34 *x = new X08fc5a34(v);
                if (((int (*)(char **, int, int, X08fc5a34 *))*(void **)(vt + 52))(o, r, *p, x) != 1)
                    t.error(m508fc5a34);
            }
        }
    }
}

extern const CHBTraceInfo ti08fc7624 __asm__("d_09d785dc");
extern const char m108fc7624[] __asm__("s_09966e7c");
extern const char m208fc7624[] __asm__("s_09966428");
extern const char m308fc7624[] __asm__("s_099665e4");
extern const char m408fc7624[] __asm__("s_09966eb0");
extern const char m508fc7624[] __asm__("s_09966ee8");
int look108fc7624(int, const char *, int **) __asm__("FUN_0804beb0");
int look208fc7624(int, const char *, int **) __asm__("FUN_0804cd3c");
int cvt08fc7624(int, int *) __asm__("FUN_08fbd900");
struct X08fc7624 {
    int a, b;
    X08fc7624(int v);
    static void *operator new(unsigned) throw();
};
void f08fc7624(void *self, char **o, int v) __asm__("FUN_08fc7624");
void f08fc7624(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc7624);
    if (o) {
        if (!v)
            t.error(m108fc7624);
        else {
            int *h1 = 0;
            int *h2 = 0;
            if (look108fc7624(v, m208fc7624, &h1) != 0 || look208fc7624(v, m308fc7624, &h2) != 0)
                t.error(m408fc7624);
            else {
                char *vt = *o + 316;
                int r = cvt08fc7624(0x996da5c, h1);
                int *p = h2;
                X08fc7624 *x = new X08fc7624(v);
                if (((int (*)(char **, int, int, X08fc7624 *))*(void **)(vt + 12))(o, r, *p, x) != 1)
                    t.error(m508fc7624);
            }
        }
    }
}
