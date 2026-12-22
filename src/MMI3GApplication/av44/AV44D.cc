/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4KbbLC1ERKS_=0x080bbb08 _ZN4KbbLD1Ev=0x0804d504 */
#include "CHBTrace.h"

struct KbbL {
    KbbL(const KbbL &o);
    ~KbbL();
    int &operator[](int i) __asm__("FUN_0806baf8");
    int indexOf(const int &v) __asm__("FUN_08073e94");
    void remove(int a, int b) __asm__("FUN_080dda68");
    int m_count;
    int m_data[3];
};

void put0bb788(char *, int *, int *) __asm__("FUN_089baad8");

extern const CHBTraceInfo ti089bb788 __asm__("d_09d08a58");
extern const char i_089bb788[] __asm__("s_0971ade0");
extern const char FUN_089bb788[] __asm__("s_0971ae20");

void f089bb788(char *self, KbbL *src, int *p) __asm__("FUN_089bb788");
void f089bb788(char *self, KbbL *src, int *p)
{
    CHBTrace t(&ti089bb788);
    int flag = 0;
    KbbL l(*src);
    int i = 0;
    int a;
    int b;
    int c;
    for (i = 0; i < l.m_count; i++) {
        if (*p == 0) {
            int *d = &l[i];
            *d = ((KbbL *)(self + 0x10c))->indexOf(l[i]);
            if (l[i] == -1) {
                t.info(i_089bb788);
                l.remove(i, i);
                i--;
            }
        } else {
            if (l[i] == 0x118)
                flag = 1;
            if ((unsigned)l[i] > 0x118) {
                if (t.isEnabled(64))
                    t.debug(FUN_089bb788, l[i]);
                l.remove(i, i);
                i--;
            }
        }
    }
    if (l.m_count == 0) {
        char *o = self + 0x88;
        char *vp = *(char **)o;
        int z = l.m_count;
        (*(void (**)(char *, int *))(vp + 64 + 4))(o, &z);
    } else {
        char *o = self + 0x88;
        char *vp = *(char **)o;
        int one = 1;
        (*(void (**)(char *, int *))(vp + 64 + 4))(o, &one);
    }
    if (flag == 1) {
        for (i = 0; i <= 0x116; i++) {
            a = i;
            b = 3;
            put0bb788(self, &a, &b);
        }
    } else {
        for (i = 0; i < l.m_count;) {
            int *e = &l[i++];
            c = 3;
            put0bb788(self, e, &c);
        }
    }
}
