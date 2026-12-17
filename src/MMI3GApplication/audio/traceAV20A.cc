/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceA __asm__("d_09cd918c");
extern const char m0[] __asm__("s_094967f0");
extern const char m1[] __asm__("s_09496828");
extern const char m2[] __asm__("s_0949687c");
extern const char m3[] __asm__("s_094968b4");
extern const char m4[] __asm__("s_094968ec");
extern const char m5[] __asm__("s_09496940");

struct ShortBuf;
void setS(ShortBuf *b, unsigned i, short v) __asm__("FUN_08368b44");
void f08368b64(char *self, short *d, unsigned ch, unsigned n) __asm__("FUN_08368b64");
void f08368c18(char *self, short *d, unsigned ch, unsigned i) __asm__("FUN_08368c18");

void f08368b64(char *self, short *d, unsigned ch, unsigned n)
{
    CHBTrace trace(&traceA);
    if (d) {
        if (*(ShortBuf **)(self + 0x3dc + ch * 4)) {
            trace.info(m0, ch);
            for (unsigned i = 0; i < n; i++)
                setS(*(ShortBuf **)(self + 0x3dc + ch * 4), i, *d++);
        } else
            trace.info(m1);
    } else
        trace.error(m2);
}

void f08368c18(char *self, short *d, unsigned ch, unsigned i)
{
    CHBTrace trace(&traceA);
    if (d) {
        ShortBuf **s = (ShortBuf **)(self + 0x3dc + ch * 4);
        if (*s) {
            trace.info(m3, ch);
            setS(*s, i, d[i]);
        } else
            trace.info(m4);
    } else
        trace.error(m5);
}

extern const char m6[] __asm__("s_09496b00");
extern const char m7[] __asm__("s_09496b68");
extern const char m8[] __asm__("s_09496ba0");
extern const char m9[] __asm__("s_09496bc8");

unsigned countS(ShortBuf *b) __asm__("FUN_08368dd4");
struct Stream08368ec0 {
    char m_pad[16];
    int m_16;
    int m_20;
};
void readS(Stream08368ec0 *s, void *v) __asm__("FUN_0810f39c");
void f08368ec0(char *self, unsigned ch, Stream08368ec0 *in) __asm__("FUN_08368ec0");

void f08368ec0(char *self, unsigned ch, Stream08368ec0 *in)
{
    CHBTrace trace(&traceA);
    short ver = 0;
    short v = 0;
    in->m_20 = 0;
    readS(in, &ver);
    if (*(short *)(self + 0x46c) != ver) {
        trace.warning(m6, (unsigned short)*(short *)(self + 0x46c), (unsigned short)ver);
        return;
    }
    if (*(ShortBuf **)(self + 0x3dc + ch * 4)) {
        trace.info(m7, ch);
        if ((int)countS(*(ShortBuf **)(self + 0x3dc + ch * 4)) * 2 + 2 == in->m_16) {
            for (unsigned i = 0; i < countS(*(ShortBuf **)(self + 0x3dc + ch * 4)); i++) {
                readS(in, &v);
                setS(*(ShortBuf **)(self + 0x3dc + ch * 4), i, v);
                trace.info(m8, i, v);
            }
        } else
            trace.warning(m9, in->m_16, ch);
    }
}
