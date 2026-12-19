/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M0887b1ecC1EPcii=0x0887a0d4 _ZN9M0887b360C1EPcii=0x0887a0f8 _ZN9M0887b774C1EPcii=0x0887a30c _ZN9M0887b89cC1EPcii=0x0887a330 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti0887b1ec __asm__("d_09cff570");
extern const char m0887b1ec[] __asm__("s_09680c34");
const char *nm0887b1ec(const int &) __asm__("FUN_0887b188");
struct M0887b1ec {
    char m[20];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0887b1ec(char *owner, int a, int b);
};
void add0887b1ec(char *, M0887b1ec *) __asm__("FUN_08883278");
void f0887b1ec(char *self, const int &a, const int &b) __asm__("FUN_0887b1ec");
void f0887b1ec(char *self, const int &a, const int &b)
{
    CHBTrace t(&ti0887b1ec);
    if (t.isEnabled(64))
        t.debug(m0887b1ec, nm0887b1ec(a), b);
    add0887b1ec(self + 1392, new M0887b1ec(self, a, b));
}

extern const CHBTraceInfo ti0887b360 __asm__("d_09cff564");
extern const char m0887b360[] __asm__("s_09680c68");
const char *nm0887b360(const int &) __asm__("FUN_0887b188");
struct M0887b360 {
    char m[20];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0887b360(char *owner, int a, int b);
};
void add0887b360(char *, M0887b360 *) __asm__("FUN_08883278");
void f0887b360(char *self, const int &a, const int &b) __asm__("FUN_0887b360");
void f0887b360(char *self, const int &a, const int &b)
{
    CHBTrace t(&ti0887b360);
    if (t.isEnabled(64))
        t.debug(m0887b360, nm0887b360(a), b);
    add0887b360(self + 1392, new M0887b360(self, a, b));
}

extern const CHBTraceInfo ti0887b774 __asm__("d_09cff540");
extern const char m0887b774[] __asm__("s_09680d74");
const char *nm0887b774(const int &) __asm__("FUN_0887b188");
struct M0887b774 {
    char m[20];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0887b774(char *owner, int a, int b);
};
void add0887b774(char *, M0887b774 *) __asm__("FUN_08883278");
void f0887b774(char *self, const int &a, const int &b) __asm__("FUN_0887b774");
void f0887b774(char *self, const int &a, const int &b)
{
    CHBTrace t(&ti0887b774);
    if (t.isEnabled(64))
        t.debug(m0887b774, nm0887b774(a), b);
    add0887b774(self + 1392, new M0887b774(self, a, b));
}

extern const CHBTraceInfo ti0887b89c __asm__("d_09cff534");
extern const char m0887b89c[] __asm__("s_09680dac");
const char *nm0887b89c(const int &) __asm__("FUN_0887b188");
struct M0887b89c {
    char m[20];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0887b89c(char *owner, int a, int b);
};
void add0887b89c(char *, M0887b89c *) __asm__("FUN_08883278");
void f0887b89c(char *self, const int &a, const int &b) __asm__("FUN_0887b89c");
void f0887b89c(char *self, const int &a, const int &b)
{
    CHBTrace t(&ti0887b89c);
    if (t.isEnabled(64))
        t.debug(m0887b89c, nm0887b89c(a), b);
    add0887b89c(self + 1392, new M0887b89c(self, a, b));
}
