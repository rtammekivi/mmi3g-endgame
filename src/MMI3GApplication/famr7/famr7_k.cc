/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9X08fc3144C1Ei=0x08fd14c4 _ZN9X08fc3144nwEj=0x0807e738 _ZN9X08fc3884C1Ei=0x08fd14c4 _ZN9X08fc3884nwEj=0x0807e738 _ZN9X08fc3ba0C1Ei=0x08fd14c4 _ZN9X08fc3ba0nwEj=0x0807e738 _ZN9X08fc570cC1Ei=0x08fd14c4 _ZN9X08fc570cnwEj=0x0807e738 _ZN9X08fc8ac8C1Ei=0x08fd14c4 _ZN9X08fc8ac8nwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fc3144 __asm__("d_09d789f0");
extern const char m108fc3144[] __asm__("s_09964fc8");
extern const char m208fc3144[] __asm__("s_09965000");
struct X08fc3144 {
    int a, b;
    X08fc3144(int v);
    static void *operator new(unsigned) throw();
};
void f08fc3144(void *self, char **o, int v) __asm__("FUN_08fc3144");
void f08fc3144(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc3144);
    if (o) {
        if (!v)
            t.error(m108fc3144);
        else {
            char *vt = *o + 188;
            X08fc3144 *x = new X08fc3144(v);
            if (((int (*)(char **, X08fc3144 *))*(void **)(vt + 44))(o, x) != 1)
                t.error(m208fc3144);
        }
    }
}

extern const CHBTraceInfo ti08fc3884 __asm__("d_09d78798");
extern const char m108fc3884[] __asm__("s_09965444");
extern const char m208fc3884[] __asm__("s_09965474");
struct X08fc3884 {
    int a, b;
    X08fc3884(int v);
    static void *operator new(unsigned) throw();
};
void f08fc3884(void *self, char **o, int v) __asm__("FUN_08fc3884");
void f08fc3884(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc3884);
    if (o) {
        if (!v)
            t.error(m108fc3884);
        else {
            char *vt = *o + 188;
            X08fc3884 *x = new X08fc3884(v);
            if (((int (*)(char **, X08fc3884 *))*(void **)(vt + 20))(o, x) != 1)
                t.error(m208fc3884);
        }
    }
}

extern const CHBTraceInfo ti08fc3ba0 __asm__("d_09d78768");
extern const char m108fc3ba0[] __asm__("s_09965444");
extern const char m208fc3ba0[] __asm__("s_09965474");
struct X08fc3ba0 {
    int a, b;
    X08fc3ba0(int v);
    static void *operator new(unsigned) throw();
};
void f08fc3ba0(void *self, char **o, int v) __asm__("FUN_08fc3ba0");
void f08fc3ba0(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc3ba0);
    if (o) {
        if (!v)
            t.error(m108fc3ba0);
        else {
            char *vt = *o + 188;
            X08fc3ba0 *x = new X08fc3ba0(v);
            if (((int (*)(char **, X08fc3ba0 *))*(void **)(vt + 28))(o, x) != 1)
                t.error(m208fc3ba0);
        }
    }
}

extern const CHBTraceInfo ti08fc570c __asm__("d_09d7869c");
extern const char m108fc570c[] __asm__("s_099662bc");
extern const char m208fc570c[] __asm__("s_099662f0");
struct X08fc570c {
    int a, b;
    X08fc570c(int v);
    static void *operator new(unsigned) throw();
};
void f08fc570c(void *self, char **o, int v) __asm__("FUN_08fc570c");
void f08fc570c(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc570c);
    if (o) {
        if (!v)
            t.error(m108fc570c);
        else {
            char *vt = *o + 252;
            X08fc570c *x = new X08fc570c(v);
            if (((int (*)(char **, X08fc570c *))*(void **)(vt + 44))(o, x) != 1)
                t.error(m208fc570c);
        }
    }
}

extern const CHBTraceInfo ti08fc8ac8 __asm__("d_09d784b0");
extern const char m108fc8ac8[] __asm__("s_09967a4c");
extern const char m208fc8ac8[] __asm__("s_09967a88");
struct X08fc8ac8 {
    int a, b;
    X08fc8ac8(int v);
    static void *operator new(unsigned) throw();
};
void f08fc8ac8(void *self, char **o, int v) __asm__("FUN_08fc8ac8");
void f08fc8ac8(void *self, char **o, int v)
{
    CHBTrace t(&ti08fc8ac8);
    if (o) {
        if (!v)
            t.error(m108fc8ac8);
        else {
            char *vt = *o + 380;
            X08fc8ac8 *x = new X08fc8ac8(v);
            if (((int (*)(char **, X08fc8ac8 *))*(void **)(vt + 8))(o, x) != 1)
                t.error(m208fc8ac8);
        }
    }
}
