/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace08f8d0e8 __asm__("d_09d771b0");
extern const char mode08f8d0e8[] __asm__("s_0993dda0");
extern const char m1_08f8d0e8[] __asm__("s_0993dda4");
extern const char m2_08f8d0e8[] __asm__("s_0993ddd4");
extern const char m3_08f8d0e8[] __asm__("s_0993de14");
extern const char m4_08f8d0e8[] __asm__("s_0993de48");
extern const char m5_08f8d0e8[] __asm__("s_0993de78");

struct FILE;
extern "C" {
FILE *fopen08f8d0e8(const char *name, const char *mode) __asm__("FUN_0804b778");
int fseek08f8d0e8(FILE *f, long off, int whence) __asm__("FUN_0804ab8c");
long ftell08f8d0e8(FILE *f) __asm__("FUN_0804b8ac");
unsigned fread08f8d0e8(void *p, unsigned size, unsigned n, FILE *f) __asm__("FUN_0804b5d4");
int fclose08f8d0e8(FILE *f) __asm__("FUN_0804b98c");
}

struct S08f8d0e8 {
    int m_0;
    char *m_4;
    int m_8;
    int m_12;
    int m_16;
    CHBString m_20;
    void reset() __asm__("FUN_08f8d0b8");
    int load(int *len) __asm__("FUN_08f8d0e8");
};

int S08f8d0e8::load(int *len)
{
    CHBTrace trace(&trace08f8d0e8);
    int ok = 0;
    reset();
    FILE *f = fopen08f8d0e8(m_20.c_str(), mode08f8d0e8);
    if (f) {
        if (fseek08f8d0e8(f, 0, 2) == 0) {
            int n = ftell08f8d0e8(f);
            if (n != -1) {
                fseek08f8d0e8(f, 0, 0);
                m_4 = new char[n];
                if (m_4) {
                    if ((unsigned)n == fread08f8d0e8(m_4, 1, n, f)) {
                        *len = n;
                        ok = 1;
                    } else {
                        trace.info(m1_08f8d0e8);
                    }
                } else {
                    trace.warning(m2_08f8d0e8);
                }
            } else {
                trace.warning(m3_08f8d0e8, -1);
            }
        } else {
            trace.warning(m4_08f8d0e8);
        }
        fclose08f8d0e8(f);
    } else {
        trace.warning(m5_08f8d0e8, m_20.c_str());
    }
    return ok;
}


extern const CHBTraceInfo trace08f8d210 __asm__("d_09d771c8");
extern const char m_08f8d210[] __asm__("s_0993deb8");

struct B08f8d210 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct S08f8d210 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    B08f8d210 *m_20;
    int head(int *len) __asm__("FUN_08f8d0e8");
    int word(int pos) __asm__("FUN_08f8d02c");
    int open() __asm__("FUN_08f8d210");
};

int S08f8d210::open()
{
    CHBTrace trace(&trace08f8d210);
    int r = 0;
    if (m_20->m_12) {
        int len = 0;
        r = head(&len);
        if (r) {
            m_12 = word(m_4);
            m_16 = word(m_4 + 2);
            m_8 = len - 4;
        }
    } else {
        trace.warning(m_08f8d210);
    }
    return r;
}
