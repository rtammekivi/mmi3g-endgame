/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

struct E0890e3e0 { char pad[0x11c]; void *p[1]; };
void rel0890e3e0(void *) __asm__("FUN_08094a38");
void g0890e3e0(E0890e3e0 *s, int i) __asm__("FUN_0890e3e0");
void g0890e3e0(E0890e3e0 *s, int i) { void *p = s->p[i]; if (p) rel0890e3e0(p); }

void relx0890e3a4(void *, int, int) __asm__("FUN_08094afc");
void g0890e3a4(E0890e3e0 *s, int i, int b) __asm__("FUN_0890e3a4");
void g0890e3a4(E0890e3e0 *s, int i, int b)
{
    void *p = s->p[i];
    int c = (p != 0) & (b != 0);
    if (c)
        relx0890e3a4(p, b, -1);
}

struct E08902134 { int v; };
void bsctor08902134(E08902134 *) __asm__("FUN_08955010");
extern const CHBTraceInfo i08902134 __asm__("d_09d03448");
extern const char s08902134[] __asm__("s_096bc6e0");
void g08902134(E08902134 *self, int x) __asm__("FUN_08902134");
void g08902134(E08902134 *self, int x)
{
    bsctor08902134(self);
    self->v = x;
    CHBTrace t(&i08902134);
    t.info(s08902134);
}

struct L0890a8b8 { int n; int pad; char *items; };
int eq0890a8b8(void *, char *) __asm__("FUN_09078d34");
int g0890a8b8(L0890a8b8 *s, void *key) __asm__("FUN_0890a8b8");
int g0890a8b8(L0890a8b8 *s, void *key)
{
    int i = -1;
    if (s->n > 0) {
        i = s->n;
        do {
            i--;
            if (i == -1)
                break;
        } while (!eq0890a8b8(key, s->items + i * 40));
    }
    return i;
}

int g08921a0c(void *, const unsigned long long *a, const unsigned long long *b) __asm__("FUN_08921a0c");
int g08921a0c(void *, const unsigned long long *a, const unsigned long long *b)
{
    if (*a > *b)
        return -1;
    return *b > *a;
}

struct S08921b14 { int n; char pad[32]; int sub; };
int idx08921b14(S08921b14 *) __asm__("FUN_08921ac0");
int get08921b14(S08921b14 *, int) __asm__("FUN_08921984");
int cmp08921b14(void *, int, int) __asm__("FUN_08921a0c");
int g08921b14(S08921b14 *s, int key) __asm__("FUN_08921b14");
int g08921b14(S08921b14 *s, int key)
{
    int r = idx08921b14(s);
    if (r >= s->n || cmp08921b14(&s->sub, get08921b14(s, r), key))
        r = -1;
    return r;
}
void operator delete(void *);

extern char vt089230cc[] __asm__("d_096d007c");
void p089230cc_a(void *) __asm__("FUN_08923084");
void p089230cc_b(const char *) __asm__("FUN_085f35b4");
extern const char sa089230cc[] __asm__("s_096d00f0");
extern const char sb089230cc[] __asm__("s_096d0104");
extern const char sc089230cc[] __asm__("s_096d0118");
void p089230cc_c(void *) __asm__("FUN_085f3cd0");
void p089230cc_d(void *) __asm__("FUN_08953a78");
void d089230cc(char *self) __asm__("FUN_089230cc");
void d089230cc(char *self)
{
    char *b = self + 100;
    *(char **)self = vt089230cc;
    *(char **)b = vt089230cc + 60;
    p089230cc_a(self);
    p089230cc_b(sa089230cc);
    p089230cc_b(sb089230cc);
    p089230cc_b(sc089230cc);
    p089230cc_c(b);
    p089230cc_d(self);
    operator delete(self);
}

extern char vt08926418[] __asm__("d_096d1dc4");
void p08926418_a(void *) __asm__("FUN_089263f0");
void p08926418_b(const char *) __asm__("FUN_0847dc4c");
void p08926418_c(const char *) __asm__("FUN_088d2b34");
extern const char sa08926418[] __asm__("s_096d1e08");
extern const char sb08926418[] __asm__("s_096d1e20");
void p08926418_d(void *) __asm__("FUN_0847e96c");
void p08926418_e(void *) __asm__("FUN_08953a78");
void d08926418(char *self) __asm__("FUN_08926418");
void d08926418(char *self)
{
    char *b = self + 100;
    *(char **)self = vt08926418;
    *(char **)b = vt08926418 + 56;
    p08926418_a(self);
    p08926418_b(sa08926418);
    p08926418_c(sb08926418);
    p08926418_d(b);
    p08926418_e(self);
    operator delete(self);
}

extern char vt0891f4b0[] __asm__("d_096cdfc4");
extern char vtb0891f4b0[] __asm__("d_096ce000");
extern int g0891f4b0 __asm__("d_09a5034c");
void p0891f4b0_a(void *) __asm__("FUN_0891f478");
void p0891f4b0_b(int) __asm__("FUN_091bdb58");
void p0891f4b0_c(void *) __asm__("FUN_091be204");
void p0891f4b0_d(void *) __asm__("FUN_08953a78");
void d0891f4b0(char *self) __asm__("FUN_0891f4b0");
void d0891f4b0(char *self)
{
    char *b = self + 100;
    *(char **)self = vt0891f4b0;
    *(char **)b = vtb0891f4b0;
    p0891f4b0_a(self);
    if (*(int *)(self + 64 + 52))
        p0891f4b0_b(g0891f4b0);
    p0891f4b0_c(b);
    p0891f4b0_d(self);
    operator delete(self);
}
void operator delete(void *);

extern char vt0892a0cc[] __asm__("d_096d4c50");
void p0892a0cc_a(void *) __asm__("FUN_0892a098");
void p0892a0cc_b(const char *) __asm__("FUN_0808a01c");
void p0892a0cc_c(const char *) __asm__("FUN_08de7ba4");
extern const char sa0892a0cc[] __asm__("s_096d4da8");
extern const char sb0892a0cc[] __asm__("s_096d4dbc");
void p0892a0cc_d(void *) __asm__("FUN_08de84dc");
void p0892a0cc_e(void *) __asm__("FUN_0808addc");
void p0892a0cc_f(void *) __asm__("FUN_08953a78");
void d0892a0cc(char *self) __asm__("FUN_0892a0cc");
void d0892a0cc(char *self)
{
    char *b = self + 100;
    char *c = self + 116;
    *(char **)self = vt0892a0cc;
    *(char **)b = vt0892a0cc + 64;
    *(char **)c = vt0892a0cc + 84;
    p0892a0cc_a(self);
    p0892a0cc_b(sa0892a0cc);
    p0892a0cc_c(sb0892a0cc);
    p0892a0cc_d(c);
    p0892a0cc_e(b);
    p0892a0cc_f(self);
    operator delete(self);
}

extern const CHBTraceInfo i0890fca8 __asm__("d_09d03b8c");
extern const char sa0890fca8[] __asm__("s_096c5210");
extern const char sb0890fca8[] __asm__("s_096c5220");
int find0890fca8(void *, int) __asm__("FUN_0890a8b8");
void add0890fca8(void *, int) __asm__("FUN_08906850");
void g0890fca8(char *self, int key) __asm__("FUN_0890fca8");
void g0890fca8(char *self, int key)
{
    CHBTrace t(&i0890fca8);
    char *list = self + 168;
    if (find0890fca8(list, key) == -1) {
        t.warning(sa0890fca8);
        add0890fca8(list, key);
    } else
        t.info(sb0890fca8);
}

extern const CHBTraceInfo i0890a9cc __asm__("d_09d0394c");
extern const char sa0890a9cc[] __asm__("s_096c18b8");
extern const char sb0890a9cc[] __asm__("s_096c18e0");
void g0890a9cc(char *self, int key) __asm__("FUN_0890a9cc");
void g0890a9cc(char *self, int key)
{
    char *list = self + 72;
    CHBTrace t(&i0890a9cc);
    if (find0890fca8(list, key) == -1) {
        t.info(sa0890a9cc);
        add0890fca8(list, key);
    } else
        t.info(sb0890a9cc);
}

extern const CHBTraceInfo i08918a08 __asm__("d_09d03dfc");
extern const char sa08918a08[] __asm__("s_096c9a78");
extern const char sb08918a08[] __asm__("s_096c9ab0");
extern int ga08918a08 __asm__("d_09a50338");
extern int gb08918a08 __asm__("d_09a50334");
void g08918a08(char *self, int key) __asm__("FUN_08918a08");
void g08918a08(char *self, int key)
{
    char *list = self + 56;
    CHBTrace t(&i08918a08);
    if (find0890fca8(list, key) == -1) {
        t.info(sa08918a08, ga08918a08);
        add0890fca8(list, key);
    } else
        t.info(sb08918a08, ga08918a08, gb08918a08);
}

void h0891f374(char *, unsigned, char *) __asm__("FUN_091bdbb8");
void f0891f374(char *self) __asm__("FUN_0891f374");
void f0891f374(char *self)
{
    char *c = self + 64;
    if (*(char **)(c + 52)) {
        char *b = self + 100;
        h0891f374(*(char **)(c + 52), 0xc0000000, b);
        h0891f374(*(char **)(c + 52), 0xc0000001, b);
        h0891f374(*(char **)(c + 52), 0xc0000002, b);
        h0891f374(*(char **)(c + 52), 0xc0000003, b);
    }
}
