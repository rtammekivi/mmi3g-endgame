/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9X08fbfd48C1Ei=0x08fd14c4 _ZN9X08fbfd48nwEj=0x0807e738 _ZN9X08fc1bccC1Ei=0x08fd14c4 _ZN9X08fc1bccnwEj=0x0807e738 _ZN9X08fc9c64C1Ei=0x08fd14c4 _ZN9X08fc9c64nwEj=0x0807e738 _ZN9X08fca918C1Ei=0x08fd14c4 _ZN9X08fca918nwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fbfd48 __asm__("d_09d788d0");
extern const char m108fbfd48[] __asm__("s_09963390");
extern const char m208fbfd48[] __asm__("s_099633c4");
extern const char m308fbfd48[] __asm__("s_099633cc");
extern const char m408fbfd48[] __asm__("s_0996340c");
int look08fbfd48(int, const char *, int **) __asm__("FUN_0804cd3c");
struct X08fbfd48 {
    int a, b;
    X08fbfd48(int v);
    static void *operator new(unsigned) throw();
};
void f08fbfd48(void *self, char **o, int v) __asm__("FUN_08fbfd48");
void f08fbfd48(void *self, char **o, int v)
{
    int *h;
    CHBTrace t(&ti08fbfd48);
    h = 0;
    if (o) {
        if (!v)
            t.error(m108fbfd48);
        if (look08fbfd48(v, m208fbfd48, &h) != 0)
            t.error(m308fbfd48);
        else {
            char *vt = *o + 124;
            int *p = h;
            X08fbfd48 *x = new X08fbfd48(v);
            if (((int (*)(char **, int, X08fbfd48 *))*(void **)(vt + 16))(o, *p, x) != 1)
                t.error(m408fbfd48);
        }
    }
}

extern const CHBTraceInfo ti08fc1bcc __asm__("d_09d78cb4");
extern const char m108fc1bcc[] __asm__("s_099647e0");
extern const char m208fc1bcc[] __asm__("s_09964818");
extern const char m308fc1bcc[] __asm__("s_09964820");
extern const char m408fc1bcc[] __asm__("s_09964864");
int look08fc1bcc(int, const char *, int **) __asm__("FUN_0804cd3c");
struct X08fc1bcc {
    int a, b;
    X08fc1bcc(int v);
    static void *operator new(unsigned) throw();
};
void f08fc1bcc(void *self, char **o, int v) __asm__("FUN_08fc1bcc");
void f08fc1bcc(void *self, char **o, int v)
{
    int *h;
    CHBTrace t(&ti08fc1bcc);
    h = 0;
    if (o) {
        if (!v)
            t.error(m108fc1bcc);
        if (look08fc1bcc(v, m208fc1bcc, &h) != 0)
            t.error(m308fc1bcc);
        else {
            char *vt = *o + 64;
            int *p = h;
            X08fc1bcc *x = new X08fc1bcc(v);
            if (((int (*)(char **, int, X08fc1bcc *))*(void **)(vt + 56))(o, *p, x) != 1)
                t.error(m408fc1bcc);
        }
    }
}

extern const CHBTraceInfo ti08fc9c64 __asm__("d_09d78a74");
extern const char m108fc9c64[] __asm__("s_099683ec");
extern const char m208fc9c64[] __asm__("s_09964818");
extern const char m308fc9c64[] __asm__("s_09968424");
extern const char m408fc9c64[] __asm__("s_09968468");
int look08fc9c64(int, const char *, int **) __asm__("FUN_0804cd3c");
struct X08fc9c64 {
    int a, b;
    X08fc9c64(int v);
    static void *operator new(unsigned) throw();
};
void f08fc9c64(void *self, char **o, int v) __asm__("FUN_08fc9c64");
void f08fc9c64(void *self, char **o, int v)
{
    int *h;
    CHBTrace t(&ti08fc9c64);
    h = 0;
    if (o) {
        if (!v)
            t.error(m108fc9c64);
        if (look08fc9c64(v, m208fc9c64, &h) != 0)
            t.error(m308fc9c64);
        else {
            char *vt = *o + 124;
            int *p = h;
            X08fc9c64 *x = new X08fc9c64(v);
            if (((int (*)(char **, int, X08fc9c64 *))*(void **)(vt + 4))(o, *p, x) != 1)
                t.error(m408fc9c64);
        }
    }
}

extern const CHBTraceInfo ti08fca918 __asm__("d_09d783cc");
extern const char m108fca918[] __asm__("s_09968b60");
extern const char m208fca918[] __asm__("s_09968adc");
extern const char m308fca918[] __asm__("s_09968b94");
extern const char m408fca918[] __asm__("s_09968468");
int look08fca918(int, const char *, int **) __asm__("FUN_0804cd3c");
struct X08fca918 {
    int a, b;
    X08fca918(int v);
    static void *operator new(unsigned) throw();
};
void f08fca918(void *self, char **o, int v) __asm__("FUN_08fca918");
void f08fca918(void *self, char **o, int v)
{
    int *h;
    CHBTrace t(&ti08fca918);
    h = 0;
    if (o) {
        if (!v)
            t.error(m108fca918);
        if (look08fca918(v, m208fca918, &h) != 0)
            t.error(m308fca918);
        else {
            char *vt = *o + 124;
            int *p = h;
            X08fca918 *x = new X08fca918(v);
            if (((int (*)(char **, int, X08fca918 *))*(void **)(vt + 12))(o, *p, x) != 1)
                t.error(m408fca918);
        }
    }
}
