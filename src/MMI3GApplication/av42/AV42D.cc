/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08423870 __asm__("d_09cdb67c");
extern const char fmt1_08423870[] __asm__("s_0950ec7c");
extern const char fmt2_08423870[] __asm__("s_0950ecd4");
extern const char fmt3_08423870[] __asm__("s_0950ecf8");
extern const char loc_08423870[] __asm__("s_0950ec64");
extern const char l1_08423870[] __asm__("s_0950ec90");
extern const char l2_08423870[] __asm__("s_0950ecb4");
extern const char l3_08423870[] __asm__("s_0950ed1c");

struct M08423870 {
    int m_0;
    int m_4;
};

struct R08423870 {
    int a;
    int b;
    short c;
};

int kind08423870(M08423870 *) __asm__("FUN_08424b54");
char *obj08423870(char *) __asm__("FUN_0850a19c");
int get08423870(char *, char *, int) __asm__("FUN_08c625b0");
void log08423870(int, const char *, const char *) __asm__("FUN_0807eea8");
void add08423870(char *, R08423870 *) __asm__("FUN_08423854");
void fin08423870(char *, unsigned) __asm__("FUN_08469f64");

struct S08423870 {
    int m_0;
    int m_4;
    char *m_8;
    char *m_12;
};

void f08423870(S08423870 *self, int a, M08423870 *msg) __asm__("FUN_08423870");
void f08423870(S08423870 *self, int a, M08423870 *msg)
{
    CHBTrace t(&ti08423870);
    t.info(fmt1_08423870, a);
    int p = msg->m_4;
    if (p == 0) {
        if (kind08423870(msg) == 2) {
            int i = 0;
            int n = (unsigned char)*(obj08423870(self->m_8) + 0x1b2);
            char *d = self->m_12 + 108;
            for (; i < n; i++) {
                R08423870 r;
                char *o = obj08423870(self->m_8);
                int v = get08423870(o, o + 0x1c8, i);
                switch (v) {
                case 0:
                    r.b = v;
                    break;
                case 1:
                    r.b = v;
                    break;
                default:
                    log08423870(71, loc_08423870, l1_08423870);
                    r.b = 0;
                }
                o = obj08423870(self->m_8);
                int w = get08423870(o, o + 0x1d8, i);
                switch (w) {
                case 0: r.a = 0; break;
                case 1: r.a = 1; break;
                case 2: r.a = 2; break;
                case 3: r.a = 3; break;
                case 4: r.a = 4; break;
                case 5: r.a = 5; break;
                case 6: r.a = 6; break;
                case 7: r.a = 7; break;
                default:
                    log08423870(102, loc_08423870, l2_08423870);
                    r.a = 0;
                }
                o = obj08423870(self->m_8);
                r.c = (unsigned char)get08423870(o, o + 0x1b8, i);
                add08423870(d, &r);
            }
            fin08423870(self->m_12, 0xc0000000);
        } else {
            t.error(fmt2_08423870);
            log08423870(121, loc_08423870, fmt2_08423870);
        }
    } else {
        t.error(fmt3_08423870, p);
        log08423870(128, loc_08423870, l3_08423870);
    }
}
