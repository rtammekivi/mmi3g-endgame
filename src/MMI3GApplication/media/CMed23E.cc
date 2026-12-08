/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2SLC1Ei=0x0806c468 _ZN2SLD1Ev=0x0804d4b0 */
#include "CHBString.h"
#include "CHBTrace.h"

struct SL {
    SL(int n);
    ~SL();
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int m_0[4];
};

extern const CHBTraceInfo t087bcccc __asm__("d_09cf9f04");
extern const char m087bcccca[] __asm__("s_09611360");
extern const char m087bccccb[] __asm__("s_09611384");
extern const char m087bccccc[] __asm__("s_09611418");
extern CHBString tbl087bccccA __asm__("d_09d76a94");
extern CHBString tbl087bccccB __asm__("d_09d76a90");
extern CHBString tbl087bccccC __asm__("d_09d76a8c");
extern CHBString tbl087bccccD __asm__("d_09d76aac");
extern CHBString tbl087bccccE __asm__("d_09d76ac8");

long long look087bcccc(char *self, const long long *k) __asm__("FUN_087ba524");
void post087bcccc(char *self, SL *l) __asm__("FUN_087ba9bc");

struct Ev087bcccc {
    char m_pad[28];
    unsigned m_28;
};

void fn087bcccc(char *self, Ev087bcccc *ev) __asm__("FUN_087bcccc");
void fn087bcccc(char *self, Ev087bcccc *ev)
{
    CHBTrace trace(&t087bcccc);
    trace.info(m087bcccca);
    switch (ev->m_28) {
    case 0xc0000004: {
        long long key = *(unsigned *)(self + 0x418);
        char *cur = self + 0x37c;
        __asm__("" : "+r"(cur));
        long long r = look087bcccc(self, &key);
        int ne = *(long long *)(cur + 20) != r;
        if (ne) {
            SL l(5);
            l.append(tbl087bccccA);
            l.append(tbl087bccccB);
            l.append(tbl087bccccC);
            l.append(tbl087bccccD);
            l.append(tbl087bccccE);
            post087bcccc(self, &l);
        }
        break;
    }
    case 0xc0000001: {
        char *o = *(char **)(self + 0x468);
        int x = *(int *)(o + 0xfc);
        int y = *(int *)(o + 0xd0);
        if ((x == 2) & (y == 1)) {
            trace.info(m087bccccb);
            char *zb = self + 0x3bc;
            __asm__("" : "+r"(zb));
            *(long long *)(zb + 24) = 0;
            *(long long *)(zb + 32) = 0;
            *(long long *)(zb + 40) = 0;
        }
        break;
    }
    default:
        trace.warning(m087bccccc);
    }
}
