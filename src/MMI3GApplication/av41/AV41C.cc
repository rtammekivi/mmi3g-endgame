/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct K4274N {
    int m_type;
    int m_pad[3];
    const char **m_a;
    const char *m_b;
};
int scan4274(const char *s, const char *f, const char **out) __asm__("FUN_0804b874");
int cmp4274(const char *a, const char *b) __asm__("FUN_0804b60c");
int find4274(char *self, const char *s, K4274N **out) __asm__("FUN_089eafd8");
int rel4274(char *self, K4274N *n) __asm__("FUN_089eb074");
int hA4274(char *self) __asm__("FUN_08603618");
int hB4274(char *self) __asm__("FUN_086034b8");
int hC4274(char *self, K4274N *n, int a) __asm__("FUN_086027f4");
int hD4274(char *self, K4274N *n, int a) __asm__("FUN_08603dc4");
int hE4274(char *self, K4274N *n, int a) __asm__("FUN_08602da4");
int hF4274(char *self, K4274N *n, int a) __asm__("FUN_08602b88");
int hG4274(char *self, K4274N *n, int a) __asm__("FUN_086028bc");
int hH4274(char *self, int a) __asm__("FUN_08602a68");

extern const CHBTraceInfo ti08604274 __asm__("d_09ce2f5c");
extern const char s95a1984[] __asm__("s_095a1984");
extern const char s95a19b4[] __asm__("s_095a19b4");
extern const char s95a1a00[] __asm__("s_095a1a00");
extern const char s95a1a04[] __asm__("s_095a1a04");
extern const char s95a1a48[] __asm__("s_095a1a48");
extern const char s95a1588[] __asm__("s_095a1588");
extern const char s95a1aa0[] __asm__("s_095a1aa0");
extern const char s95a1ae8[] __asm__("s_095a1ae8");
extern const char s95a1530[] __asm__("s_095a1530");
extern const char s95a1b34[] __asm__("s_095a1b34");
extern const char s95a1478[] __asm__("s_095a1478");
extern const char s95a1b7c[] __asm__("s_095a1b7c");
extern const char s95a1590[] __asm__("s_095a1590");
extern const char s95a1bc8[] __asm__("s_095a1bc8");
extern const char s95a15c0[] __asm__("s_095a15c0");
extern const char s95a1c00[] __asm__("s_095a1c00");
extern const char s95a15a8[] __asm__("s_095a15a8");
extern const char s95a1c3c[] __asm__("s_095a1c3c");
extern const char s95a15d4[] __asm__("s_095a15d4");
extern const char s95a1c74[] __asm__("s_095a1c74");
extern const char s95a1cb4[] __asm__("s_095a1cb4");
extern const char s95a1ce8[] __asm__("s_095a1ce8");
extern const char s95a1d30[] __asm__("s_095a1d30");

int f08604274(char *self, int a, const char *b) __asm__("FUN_08604274");
int f08604274(char *self, int a, const char *b)
{
    register int z __asm__("r0") = 0;
    const char *s = (const char *)z;
    K4274N *n = (K4274N *)z;
    CHBTrace trace(&ti08604274);
    trace.info(s95a1984);
    int bad = a == 0 || b == 0;
    if (bad)
        trace.info(s95a19b4);
    else {
        int rc = scan4274(b, s95a1a00, &s);
        if (rc)
            trace.info(s95a1a04, rc);
        else if (s) {
            if (find4274(self, s, &n))
                trace.error(s95a1a48, s);
            if (n->m_type == 1 && *n->m_a && !cmp4274(*n->m_a, s95a1588)) {
                if (!hA4274(self))
                    trace.error(s95a1aa0);
                if (!hB4274(self))
                    trace.error(s95a1ae8);
            } else if (n->m_type == 1 && *n->m_a && !cmp4274(*n->m_a, s95a1530)) {
                if (!hC4274(self, n, a))
                    trace.error(s95a1b34);
            } else if (n->m_type == 5 && n->m_b && !cmp4274(n->m_b, s95a1478)) {
                if (!hD4274(self, n, a))
                    trace.error(s95a1b7c);
            } else if (n->m_type == 1 && *n->m_a && !cmp4274(*n->m_a, s95a1590)) {
                if (!hE4274(self, n, a))
                    trace.error(s95a1bc8);
            } else if (n->m_type == 1 && *n->m_a && !cmp4274(*n->m_a, s95a15c0)) {
                if (!hF4274(self, n, a))
                    trace.error(s95a1c00);
            } else if (n->m_type == 1 && *n->m_a && !cmp4274(*n->m_a, s95a15a8)) {
                if (!hG4274(self, n, a))
                    trace.error(s95a1c3c);
            } else if (n->m_type == 1 && *n->m_a && !cmp4274(*n->m_a, s95a15d4)) {
                if (!hH4274(self, a))
                    trace.error(s95a1c74);
            } else
                trace.info(s95a1cb4, s);
            if (rel4274(self, n))
                trace.error(s95a1ce8);
        } else
            trace.error(s95a1d30);
    }
    return 1;
}
