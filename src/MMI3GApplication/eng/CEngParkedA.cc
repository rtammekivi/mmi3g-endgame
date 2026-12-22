/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern "C" void base91a3(void *p) __asm__("FUN_08075388");
extern "C" void sub1_91a3(void *p) __asm__("FUN_080b44a4");
extern "C" void sub2_91a3(void *p) __asm__("FUN_0876c280");
extern "C" int create91a3(int a, void *b, int c) __asm__("FUN_084dff14");
extern "C" int proxy91a3(const char *n) __asm__("FUN_0876b654");
extern "C" void hbAssert91a3(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void send91a3(int p, unsigned id, void *q) __asm__("FUN_0876b728");

extern char vtA_91a3[] __asm__("d_096ca518");
extern char vtB_91a3[] __asm__("d_096ca550");
extern char vtC_91a3[] __asm__("d_096ca564");
extern const char name_91a3[] __asm__("s_096ca9e0");
extern const char file_91a3[] __asm__("s_096ca570");

struct C91a3 {
    char *vt0;
    char pad0[16];
    char *vt1;
    char pad1[12];
    char *vt2;
    char pad2[12];
    int m_34;
    int m_38;
    int m_3c;
    unsigned char m_40;
    unsigned char m_41;
    unsigned short m_42;
    int m_44;
};

extern "C" void FUN_0891a33c(C91a3 *p, int a) {
    base91a3(p);
    sub1_91a3(&p->vt1);
    sub2_91a3(&p->vt2);
    p->vt0 = vtA_91a3;
    p->m_34 = a;
    p->vt1 = vtB_91a3;
    p->vt2 = vtC_91a3;
    p->m_38 = create91a3(1, &p->vt1, 0);
    int r = proxy91a3(name_91a3);
    p->m_41 = 0;
    p->m_3c = r;
    p->m_44 = 0;
    if (!r)
        hbAssert91a3(75, file_91a3);
    send91a3(p->m_3c, 0xc0000008, &p->vt2);
}

extern const CHBTraceInfo tr_09d04114 __asm__("d_09d04114");
extern const char str_096cc760[] __asm__("s_096cc760");
extern const char str_096cc7a0[] __asm__("s_096cc7a0");

struct SCb91cf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void v22(const int &, const long long &, const int &);
};

struct C91cf {
    char pad0[40];
    SCb91cf *m_28;
    char pad1[56 - 44];
    int m_38;
    unsigned char m_3c;
    unsigned char m_3d;
    unsigned short m_3e;
};

extern "C" void FUN_0891cf34(C91cf *self, const long long &key, const unsigned int &val) {
    CHBTrace trace(&tr_09d04114);
    trace.info(str_096cc760, key, val);
    switch (key) {
    case 37:
        if (val & 0x00ff0000)
            self->m_38 = 1;
        else
            self->m_38 = 2;
        if (self->m_38 == 1) {
            self->m_3c = (unsigned char)(val >> 8);
            self->m_3e = (unsigned char)val + 0x2454;
        } else {
            self->m_3c = 0xff;
            self->m_3e = 0xffff;
        }
        break;
    default:
        trace.warning(str_096cc7a0);
        self->m_28->v22(3, key, 2);
        break;
    }
}

extern const CHBTraceInfo tr_09d04414 __asm__("d_09d04414");
extern const char str_096d1eb8[] __asm__("s_096d1eb8");
extern "C" void fn_088d2c08(void *p, int a) __asm__("FUN_088d2c08");
extern "C" void fn_088d2bcc(void *p, const int &a, int b) __asm__("FUN_088d2bcc");

struct C9264 {
    int pad0;
    SCb91cf *m_04;
    char pad1[64 - 8];
    int m_40;
    char pad2[120 - 68];
    void *m_78;
};

extern "C" void FUN_089264f4(C9264 *self, const long long &key, const int &val) {
    CHBTrace trace(&tr_09d04414);
    trace.info(str_096d1eb8, key, val);
    self->m_40 = 4;
    switch (key) {
    case 0x170004:
        switch (val) {
        case 0:
            fn_088d2c08(self->m_78, 0);
            self->m_40 = 0;
            break;
        case 1:
            fn_088d2bcc(self->m_78, 26, 0);
            self->m_40 = 0;
            break;
        case 2:
            fn_088d2bcc(self->m_78, 17, 0);
            self->m_40 = 0;
            break;
        case 3:
            fn_088d2bcc(self->m_78, 27, 0);
            self->m_40 = 0;
            break;
        case 4:
            fn_088d2bcc(self->m_78, 25, 0);
            self->m_40 = 0;
            break;
        default:
            break;
        }
        break;
    default:
        self->m_40 = 2;
        break;
    }
    self->m_04->v22(1, key, self->m_40);
}
