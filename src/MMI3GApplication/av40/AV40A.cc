/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN5L620CC1Eii=0x08084d62 _ZN5L620CD1Ev=0x08084da2 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CDiagnoseSpeechServiceImpl.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo ti086076ec __asm__("d_09ce305c");
extern const char err086076ec[] __asm__("s_095a47c0");
extern const char dbg086076ec[] __asm__("s_095a47fc");
extern const char inf086076ec[] __asm__("s_095a4834");
CHBString *at086076ec(void *list, int i) __asm__("FUN_0806c590");
void lock086076ec(char *) __asm__("FUN_0807a1cc");
void f086076ec(char *self, void *list, const int &msg) __asm__("FUN_086076ec");

void f086076ec(char *self, void *list, const int &msg)
{
    CHBString x;
    CHBTrace trace(&ti086076ec);
    if (msg != 2) {
        trace.error(err086076ec, (int)msg);
    } else {
        int i = 0;
        do {
            x = *at086076ec(list, i);
            if (trace.isEnabled(64))
                trace.debug(dbg086076ec, x.c_str(), i);
            int k = 10 - i;
            if (k == 1) {
                char *m = self + 0x17c;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 2) {
                char *m = self + 0x194;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 3) {
                char *m = self + 0x1ac;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 4) {
                char *m = self + 0x1c4;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 5) {
                char *m = self + 0x1dc;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 6) {
                char *m = self + 0x1f4;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 7) {
                char *m = self + 0x20c;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 8) {
                char *m = self + 0x224;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 9) {
                char *m = self + 0x23c;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            }             else if (k == 10) {
                char *m = self + 0x254;
                lock086076ec(m);
                (*(int (**)(char *, const char *, int))(*(char **)(m + 4) + 20))(m + 4, x.c_str(), x.length());
            } else
                trace.info(inf086076ec, 10);
            i++;
        } while (i <= 9);
    }
}


struct L620C {
    L620C(int a, int b);
    ~L620C();
    char m_d[8];
};

extern const CHBTraceInfo ti0860620c __asm__("d_09ce308c");
extern const char i0_0860620c[] __asm__("s_095a3848");
extern const char e0_0860620c[] __asm__("s_095a3884");
extern const char z0_0860620c[] __asm__("s_095a38d0");
extern const char i1_0860620c[] __asm__("s_095a3914");
extern const char e1_0860620c[] __asm__("s_095a3950");
extern const char z1_0860620c[] __asm__("s_095a39a0");
extern const char i2_0860620c[] __asm__("s_095a39e8");
extern const char e2_0860620c[] __asm__("s_095a3a28");
extern const char z2_0860620c[] __asm__("s_095a3a78");
extern const char i3_0860620c[] __asm__("s_095a3ac4");
extern const char e3_0860620c[] __asm__("s_095a3b00");
extern const char z3_0860620c[] __asm__("s_095a3b4c");
extern const char i4_0860620c[] __asm__("s_095a3b90");
extern const char e4_0860620c[] __asm__("s_095a3bcc");
extern const char z4_0860620c[] __asm__("s_095a3c18");
extern const char i5_0860620c[] __asm__("s_095a3c5c");
extern const char e5_0860620c[] __asm__("s_095a3c98");
extern const char z5_0860620c[] __asm__("s_095a3ce4");
extern const char i6_0860620c[] __asm__("s_095a3d28");
extern const char e6_0860620c[] __asm__("s_095a3d64");
extern const char z6_0860620c[] __asm__("s_095a3db0");
extern const char i7_0860620c[] __asm__("s_095a3df4");
extern const char e7_0860620c[] __asm__("s_095a3e30");
extern const char z7_0860620c[] __asm__("s_095a3e7c");
extern const char i8_0860620c[] __asm__("s_095a3ec0");
extern const char e8_0860620c[] __asm__("s_095a3efc");
extern const char z8_0860620c[] __asm__("s_095a3f48");
extern const char i9_0860620c[] __asm__("s_095a3f8c");
extern const char e9_0860620c[] __asm__("s_095a3fc8");
extern const char z9_0860620c[] __asm__("s_095a4014");
extern const char i10_0860620c[] __asm__("s_095a4058");
extern const char e10_0860620c[] __asm__("s_095a4094");
extern const char z10_0860620c[] __asm__("s_095a40e0");
extern const char i11_0860620c[] __asm__("s_095a4124");
extern const char e11_0860620c[] __asm__("s_095a4160");
extern const char z11_0860620c[] __asm__("s_095a41ac");
extern const char i12_0860620c[] __asm__("s_095a41f0");
extern const char e12_0860620c[] __asm__("s_095a422c");
extern const char z12_0860620c[] __asm__("s_095a4278");
extern const char i13_0860620c[] __asm__("s_095a42c0");
extern const char e13_0860620c[] __asm__("s_095a4304");
extern const char z13_0860620c[] __asm__("s_095a4358");
int req0860620c(char *obj, C_095a32cc_264 *base, const CHBString &s, int n, const L620C &l, char *item, const int &a, const int &b) __asm__("FUN_08529710");
void done0860620c(char *item) __asm__("FUN_08605e08");

void f0860620c(CDiagnoseSpeechServiceImpl *p) __asm__("FUN_0860620c");

void f0860620c(CDiagnoseSpeechServiceImpl *p)
{
    char *self = (char *)p;
    CHBTrace trace(&ti0860620c);
    if (*(unsigned *)(self + 0x144)) {
        if (*(unsigned *)(self + 0x144) <= 0x190) {
            trace.info(i0_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 1, L620C(1, 0), self + 0x134, 1, 3);
            done0860620c(self + 0x134);
        } else {
            trace.error(e0_0860620c);
        }
    } else {
        trace.info(z0_0860620c);
    }
    if (*(unsigned *)(self + 0x15c)) {
        if (*(unsigned *)(self + 0x15c) <= 40) {
            trace.info(i1_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 2, L620C(1, 0), self + 0x14c, 1, 3);
            done0860620c(self + 0x14c);
        } else {
            trace.error(e1_0860620c);
        }
    } else {
        trace.info(z1_0860620c);
    }
    if (*(unsigned *)(self + 0x174)) {
        if (*(unsigned *)(self + 0x174) <= 40) {
            trace.info(i2_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 3, L620C(1, 0), self + 0x164, 1, 3);
            done0860620c(self + 0x164);
        } else {
            trace.error(e2_0860620c);
        }
    } else {
        trace.info(z2_0860620c);
    }
    if (*(unsigned *)(self + 0x18c)) {
        if (*(unsigned *)(self + 0x18c) <= 40) {
            trace.info(i3_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 4, L620C(1, 0), self + 0x17c, 1, 3);
            done0860620c(self + 0x17c);
        } else {
            trace.error(e3_0860620c);
        }
    } else {
        trace.info(z3_0860620c);
    }
    if (*(unsigned *)(self + 0x1a4)) {
        if (*(unsigned *)(self + 0x1a4) <= 40) {
            trace.info(i4_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 5, L620C(1, 0), self + 0x194, 1, 3);
            done0860620c(self + 0x194);
        } else {
            trace.error(e4_0860620c);
        }
    } else {
        trace.info(z4_0860620c);
    }
    if (*(unsigned *)(self + 0x1bc)) {
        if (*(unsigned *)(self + 0x1bc) <= 40) {
            trace.info(i5_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 6, L620C(1, 0), self + 0x1ac, 1, 3);
            done0860620c(self + 0x1ac);
        } else {
            trace.error(e5_0860620c);
        }
    } else {
        trace.info(z5_0860620c);
    }
    if (*(unsigned *)(self + 0x1d4)) {
        if (*(unsigned *)(self + 0x1d4) <= 40) {
            trace.info(i6_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 7, L620C(1, 0), self + 0x1c4, 1, 3);
            done0860620c(self + 0x1c4);
        } else {
            trace.error(e6_0860620c);
        }
    } else {
        trace.info(z6_0860620c);
    }
    if (*(unsigned *)(self + 0x1ec)) {
        if (*(unsigned *)(self + 0x1ec) <= 40) {
            trace.info(i7_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 8, L620C(1, 0), self + 0x1dc, 1, 3);
            done0860620c(self + 0x1dc);
        } else {
            trace.error(e7_0860620c);
        }
    } else {
        trace.info(z7_0860620c);
    }
    if (*(unsigned *)(self + 0x204)) {
        if (*(unsigned *)(self + 0x204) <= 40) {
            trace.info(i8_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 9, L620C(1, 0), self + 0x1f4, 1, 3);
            done0860620c(self + 0x1f4);
        } else {
            trace.error(e8_0860620c);
        }
    } else {
        trace.info(z8_0860620c);
    }
    if (*(unsigned *)(self + 0x21c)) {
        if (*(unsigned *)(self + 0x21c) <= 40) {
            trace.info(i9_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 10, L620C(1, 0), self + 0x20c, 1, 3);
            done0860620c(self + 0x20c);
        } else {
            trace.error(e9_0860620c);
        }
    } else {
        trace.info(z9_0860620c);
    }
    if (*(unsigned *)(self + 0x234)) {
        if (*(unsigned *)(self + 0x234) <= 40) {
            trace.info(i10_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 11, L620C(1, 0), self + 0x224, 1, 3);
            done0860620c(self + 0x224);
        } else {
            trace.error(e10_0860620c);
        }
    } else {
        trace.info(z10_0860620c);
    }
    if (*(unsigned *)(self + 0x24c)) {
        if (*(unsigned *)(self + 0x24c) <= 40) {
            trace.info(i11_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 12, L620C(1, 0), self + 0x23c, 1, 3);
            done0860620c(self + 0x23c);
        } else {
            trace.error(e11_0860620c);
        }
    } else {
        trace.info(z11_0860620c);
    }
    if (*(unsigned *)(self + 0x264)) {
        if (*(unsigned *)(self + 0x264) <= 40) {
            trace.info(i12_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 13, L620C(1, 0), self + 0x254, 1, 3);
            done0860620c(self + 0x254);
        } else {
            trace.error(e12_0860620c);
        }
    } else {
        trace.info(z12_0860620c);
    }
    if (*(unsigned *)(self + 0x27c)) {
        if (*(unsigned *)(self + 0x27c) <= 40) {
            trace.info(i13_0860620c);
            C_095a32cc_264 *b = p;
            char *o = *(char **)(self + 0x118);
            req0860620c(o, b, CHBString(*(const char **)(self + 0x11c)), 14, L620C(1, 0), self + 0x26c, 1, 3);
            done0860620c(self + 0x26c);
        } else {
            trace.error(e13_0860620c);
        }
    } else {
        trace.info(z13_0860620c);
    }
    {
        C_0954edf8 *q = (C_0954edf8 *)(self + 0x9c);
        CHBString s(*(const char **)(self + 0x11c));
        q->C_0954edf8::vf8_0954edf8(s);
    }
}
