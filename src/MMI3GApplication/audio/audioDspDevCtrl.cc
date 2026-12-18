/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9Msg0835bcC1Ev=0x08f6c4ce _ZN12EqData0835caC1ERKh=0x08f6c8f4 */
#include "CHBTrace.h"

void errLogDsp(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");
int getValDsp(int *) __asm__("FUN_0809d03c");
int getValDsp2(int *) __asm__("FUN_0809e6ec");
int getValDsp3(int *) __asm__("FUN_0809d2a8");
int getValDsp4(int *) __asm__("FUN_0809d514");

struct ObjDspA { char pad[0x1a8]; int m_1a8; char pad2[0x1c0 - 0x1ac]; int m_1c0; };

struct M8_36241c { char pad[0x120]; int m_120; };
struct M12_36241c {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual void v5(const int &);
};
struct M16_36241c {
    ObjDspA *getA() __asm__("FUN_084ec79c");
    ObjDspA *getB() __asm__("FUN_084ec254");
};
struct C0836241c {
    char pad[8];
    M8_36241c *m_8;
    M12_36241c *m_12;
    M16_36241c *m_16;
    char pad2[12];
    int m_32;
    inline int hasFlag() const { return m_32 != 0; }
    void f() __asm__("FUN_0836241c");
};
void C0836241c::f() {
    if (m_8->m_120) {
        if (hasFlag() ? (getValDsp(&m_16->getA()->m_1a8) == 33) : (getValDsp(&m_16->getB()->m_1a8) == 33))
            m_12->v5(2);
        else
            m_12->v5(1);
    }
}

struct Sub0835b6e0 {
    int setA(int) __asm__("FUN_0835a448");
    int setB(unsigned char) __asm__("FUN_0835a3f4");
    int setC() __asm__("FUN_084e8a38");
    int commit() __asm__("FUN_08c6d43a");
};
struct M20_b6e0 { Sub0835b6e0 *get() __asm__("FUN_084ec650"); };
struct C0835b6e0 {
    char pad[20];
    M20_b6e0 *m_20;
    void f(const int &mode, const unsigned char &b, const int &c) __asm__("FUN_0835b6e0");
};
void C0835b6e0::f(const int &mode, const unsigned char &b, const int &c) {
    if (mode == 2) {
        m_20->get()->setA(c);
        m_20->get()->setB(b);
        m_20->get()->commit();
    }
    m_20->get()->setB(b);
    m_20->get()->setC();
    m_20->get()->commit();
}

extern const char f0835b814[] __asm__("d_09492bf4");
extern const char m0835b814[] __asm__("d_09492d08");
struct Sub0835b814 {
    int setA(int) __asm__("FUN_0835a5ac");
    int setB() __asm__("FUN_084eb19c");
    int commit() __asm__("FUN_08c6d43a");
};
struct M20_b814 { Sub0835b814 *get() __asm__("FUN_084ec76c"); };
struct C0835b814 {
    char pad[20];
    M20_b814 *m_20;
    void f(const int &mode, const char &v) __asm__("FUN_0835b814");
};
void C0835b814::f(const int &mode, const char &v) {
    if (mode == 2) {
        char c = v;
        if (c == 1 || c == 2) {
            int x = (c != 1);
            m_20->get()->setA(x);
        } else {
            errLogDsp(0x23c, f0835b814, m0835b814);
        }
    }
    m_20->get()->setB();
    m_20->get()->commit();
}

struct Msg0835bc { char d[32]; Msg0835bc(); };
struct M16_bc0c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(const Msg0835bc &);
};
struct Sub0835bc0c {
    int on() __asm__("FUN_08c5d65c");
    int off() __asm__("FUN_08c5d4d0");
};
struct M20_bc0c { Sub0835bc0c *get() __asm__("FUN_084ec6c8"); };
struct C0835bc0c {
    char pad[16];
    M16_bc0c *m_16;
    M20_bc0c *m_20;
    int m_24;
    unsigned char m_28;
    void f(const unsigned char &v) __asm__("FUN_0835bc0c");
};
void C0835bc0c::f(const unsigned char &v) {
    if (v & 1) {
        if (!(m_28 & 1))
            m_20->get()->on();
    } else if (m_28 & 1) {
        m_20->get()->off();
        m_16->v4(Msg0835bc());
    }
    m_28 = v;
}

struct M12_c4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(int); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void v29(const unsigned char &);
    virtual void v30(const int &);
    virtual void v31(const unsigned char &, const unsigned char &);
    virtual void v32(const unsigned char &, const unsigned char &);
    virtual void v33(const unsigned char &, const int &);
    virtual void v34();
    virtual void v35(const unsigned char &, const int &);
    virtual void v36(const unsigned char &);
    virtual void v37(const struct EqData0835ca &);
};

struct M20_c4d0 { ObjDspA *get() __asm__("FUN_084ec63c"); };
struct C0835c4d0 {
    char pad[12]; M12_c4 *m_12; int m_16; M20_c4d0 *m_20;
    void f(const int &flag) __asm__("FUN_0835c4d0");
};
void C0835c4d0::f(const int &flag) {
    if (flag) {
        unsigned char b = (unsigned char)getValDsp(&m_20->get()->m_1c0);
        unsigned char a = (unsigned char)getValDsp(&m_20->get()->m_1a8);
        m_12->v31(a, b);
    } else {
        m_12->v31(255, 0);
    }
}

struct M20_c558 { ObjDspA *get() __asm__("FUN_084ec650"); };
struct C0835c558 {
    char pad[12]; M12_c4 *m_12; int m_16; M20_c558 *m_20;
    void f(const int &flag) __asm__("FUN_0835c558");
};
void C0835c558::f(const int &flag) {
    if (flag) {
        unsigned char a = (unsigned char)getValDsp(&m_20->get()->m_1a8);
        int b = getValDsp4(&m_20->get()->m_1c0);
        m_12->v33(a, b);
    } else {
        m_12->v33(255, 0);
    }
}

struct M20_c5d8 { ObjDspA *get() __asm__("FUN_084ec664"); };
struct C0835c5d8 {
    char pad[12]; M12_c4 *m_12; int m_16; M20_c5d8 *m_20;
    void f(const int &flag) __asm__("FUN_0835c5d8");
};
void C0835c5d8::f(const int &flag) {
    if (flag) {
        ObjDspA *o = m_20->get();
        unsigned char a = (unsigned char)getValDsp(&o->m_1a8);
        int b = getValDsp(&o->m_1c0);
        const unsigned char &rb = b;
        m_12->v32(a, rb);
    } else {
        m_12->v32(255, 0);
    }
}

struct M20_c910 { ObjDspA *get() __asm__("FUN_084ec6a0"); };
struct C0835c910 {
    char pad[12]; M12_c4 *m_12; int m_16; M20_c910 *m_20;
    void f(const int &flag) __asm__("FUN_0835c910");
};
void C0835c910::f(const int &flag) {
    if (flag) {
        unsigned char a = (unsigned char)(getValDsp(&m_20->get()->m_1a8) - 1);
        int b = (getValDsp(&m_20->get()->m_1c0) == 1);
        m_12->v35(a, b);
    } else {
        m_12->v35(255, 0);
    }
}

extern const char m0835c994[] __asm__("d_09492ea4");
struct M20_c994 { ObjDspA *get() __asm__("FUN_084ec76c"); };
struct C0835c994 {
    char pad[12]; M12_c4 *m_12; int m_16; M20_c994 *m_20;
    void f(const int &flag) __asm__("FUN_0835c994");
};
void C0835c994::f(const int &flag) {
    if (flag) {
        int v = getValDsp(&m_20->get()->m_1a8);
        if (v == 0)
            m_12->v36(1);
        else if (v == 1)
            m_12->v36(2);
        else
            errLogDsp(0x470, f0835b814, m0835c994);
    } else {
        m_12->v36(255);
    }
}

extern const CHBTraceInfo ti0835be74 __asm__("d_09cd8f54");
extern const char s_be74_dflt[] __asm__("d_09492de8");
extern const char s_be74_1[] __asm__("d_09492d7c");
extern const char s_be74_2[] __asm__("d_09492d88");
extern const char s_be74_3[] __asm__("d_09492d94");
extern const char s_be74_4[] __asm__("d_09492da0");
extern const char s_be74_5[] __asm__("d_09492dac");
extern const char s_be74_6[] __asm__("d_09492db8");
extern const char s_be74_7[] __asm__("d_09492dc4");
extern const char s_be74_8[] __asm__("d_09492dd0");
extern const char s_be74_9[] __asm__("d_09492ddc");
struct M20_be74 { ObjDspA *get() __asm__("FUN_084ec40c"); };
struct C0835be74 {
    char pad[20]; M20_be74 *m_20;
    int f() __asm__("FUN_0835be74");
};
int C0835be74::f() {
    CHBTrace trace(&ti0835be74);
    int ret = 0;
    switch (getValDsp(&m_20->get()->m_1a8)) {
    case 65: trace.info(s_be74_1); ret = 1; break;
    case 66: trace.info(s_be74_2); ret = 2; break;
    case 67: trace.info(s_be74_3); ret = 3; break;
    case 68: trace.info(s_be74_4); ret = 4; break;
    case 69: trace.info(s_be74_5); ret = 5; break;
    case 70: trace.info(s_be74_6); ret = 6; break;
    case 77: trace.info(s_be74_7); ret = 7; break;
    case 86: trace.info(s_be74_8); ret = 8; break;
    case 88: trace.info(s_be74_9); ret = 9; break;
    default: trace.info(s_be74_dflt); break;
    }
    return ret;
}

extern const CHBTraceInfo ti0835c2c0 __asm__("d_09cd8fb4");
extern const char m_c2c0_1[] __asm__("d_09492dfc");
extern const char m_c2c0_2[] __asm__("d_09492e24");
extern const char m_c2c0_3[] __asm__("d_09492e38");
extern const char m_c2c0_4[] __asm__("d_09492e68");
struct M8_14c { char pad[0x148]; int m_148; int m_14c; };
struct M20_c2c0 { ObjDspA *get() __asm__("FUN_084ec538"); };
struct C0835c2c0 {
    char pad[8]; M8_14c *m_8; M12_c4 *m_12; int m_16; M20_c2c0 *m_20;
    int hasX() __asm__("FUN_0835be64");
    int getA() __asm__("FUN_0835adfc");
    int getB() __asm__("FUN_0835aef0");
    void f(const int &flag) __asm__("FUN_0835c2c0");
};
void C0835c2c0::f(const int &flag) {
    CHBTrace trace(&ti0835c2c0);
    if (flag) {
        if (hasX()) {
            trace.info(m_c2c0_1);
            m_12->v5(1);
        }
        if (m_8->m_14c) {
            int t;
            if (getValDsp2(&m_20->get()->m_1a8) != 0)
                t = 1;
            else
                t = 0;
            unsigned char v = (unsigned char)t;
            trace.info(m_c2c0_2, v);
            m_12->v29(v);
        } else {
            int a = getA();
            int b = getB();
            trace.info(m_c2c0_3, a, b);
            m_12->v29((unsigned char)getB());
        }
    } else {
        trace.info(m_c2c0_4);
        m_12->v29(255);
    }
}

extern const CHBTraceInfo ti0835c3e0 __asm__("d_09cd8fa8");
extern const char m_c3e0_1[] __asm__("d_09492e70");
struct M20_c3e0 {
    ObjDspA *getA() __asm__("FUN_084ec498");
    ObjDspA *getB() __asm__("FUN_084ec510");
};
struct C0835c3e0 {
    char pad[8]; M8_14c *m_8; M12_c4 *m_12; int m_16; M20_c3e0 *m_20;
    void f(const int &flag) __asm__("FUN_0835c3e0");
};
void C0835c3e0::f(const int &flag) {
    CHBTrace trace(&ti0835c3e0);
    if (flag) {
        int res;
        if (m_8->m_14c) {
            if (getValDsp(&m_20->getA()->m_1a8) == 1)
                res = 4;
            else
                res = 5;
        } else {
            switch (getValDsp(&m_20->getB()->m_1a8)) {
            case 1: res = 1; break;
            case 2: res = 2; break;
            case 3: res = 3; break;
            default: res = 0; break;
            }
        }
        m_12->v30(res);
        trace.info(m_c3e0_1, res);
    } else {
        trace.info(m_c2c0_4);
        m_12->v30(0);
    }
}

struct Obj0835c1ac {
    char pad0[0x1a8]; int m_1a8;
    char pad1[0x1c0 - 0x1ac]; int m_1c0;
    char pad2[0x1d4 - 0x1c4]; int m_1d4;
    char pad3[0x1e8 - 0x1d8]; int m_1e8;
    char pad4[0x1fc - 0x1ec]; int m_1fc;
    char pad5[0x210 - 0x200]; int m_210;
    char pad6[0x228 - 0x214]; int m_228;
    char pad7[0x240 - 0x22c]; int m_240;
    char pad8[0x258 - 0x244]; int m_258;
};
struct M20_c1ac { Obj0835c1ac *get() __asm__("FUN_084ec6c8"); };
struct Data0835c1ac {
    int m_0; unsigned char m_4; char pad[3];
    int m_8; int m_12; int m_16; int m_20;
    unsigned char m_24; unsigned char m_25; unsigned char m_26; char pad2; short m_28;
};
struct M16_c1ac {
    char pad[108]; Data0835c1ac d;
    void notify(unsigned) __asm__("FUN_08442424");
};
struct C0835c1ac {
    char pad[16]; M16_c1ac *m_16; M20_c1ac *m_20; int m_24; unsigned char m_28;
    void f(const unsigned char &v) __asm__("FUN_0835c1ac");
};
void C0835c1ac::f(const unsigned char &v) {
    if ((v & 1) && (m_28 & 1)) {
        Data0835c1ac *d = &m_16->d;
        d->m_0 = 1;
        d->m_4 = (unsigned char)getValDsp(&m_20->get()->m_1a8);
        d->m_8 = getValDsp2(&m_20->get()->m_1c0);
        d->m_12 = getValDsp2(&m_20->get()->m_1d4);
        d->m_16 = getValDsp2(&m_20->get()->m_1e8);
        d->m_20 = getValDsp2(&m_20->get()->m_1fc);
        d->m_24 = (unsigned char)getValDsp(&m_20->get()->m_210);
        d->m_25 = (unsigned char)getValDsp(&m_20->get()->m_228);
        d->m_26 = (unsigned char)getValDsp(&m_20->get()->m_240);
        d->m_28 = (short)getValDsp3(&m_20->get()->m_258);
        m_16->notify(0xc0000000U);
    }
}

extern const char m_c6e4[] __asm__("d_09492e84");
struct Sub0835c6e4 {
    int setA(int) __asm__("FUN_08359b38");
    int setB() __asm__("FUN_084e35a4");
    int commit() __asm__("FUN_08c6d43a");
};
struct M20_c6e4 { Sub0835c6e4 *get() __asm__("FUN_084ec380"); };
struct C0835c6e4 {
    char pad[8]; M8_14c *m_8; char pad2[8]; M20_c6e4 *m_20;
    void alt(const int &) __asm__("FUN_0835c658");
    void f(const int &mode, const int &val) __asm__("FUN_0835c6e4");
};
void C0835c6e4::f(const int &mode, const int &val) {
    if (mode == 1) {
        if (m_8->m_148) {
            alt(val);
            return;
        }
        int x = 0;
        switch (val) {
        case 1: x = 0; break;
        case 2: x = 1; break;
        case 3: x = 2; break;
        case 4: x = 4; break;
        case 5: x = 5; break;
        case 6: x = 6; break;
        case 7: x = 7; break;
        case 8: x = 8; break;
        case 9: x = 9; break;
        case 10: x = 10; break;
        case 11: x = 11; break;
        }
        m_20->get()->setA(x);
        m_20->get()->commit();
    } else if (mode == 0) {
        m_20->get()->setB();
        m_20->get()->commit();
    } else {
        errLogDsp(0x21e, f0835b814, m_c6e4);
    }
}

extern const CHBTraceInfo ti0835bae8 __asm__("d_09cd8f3c");
extern const char m_bae8_1[] __asm__("d_09492d60");
extern const char m_bae8_2[] __asm__("d_09492c14");
struct M8_bae8 {
    int find(const unsigned short &) __asm__("FUN_08349b84");
    void reg(const unsigned short &, const unsigned short &) __asm__("FUN_08349c00");
};
struct Sub0835bae8 {
    int stop(int) __asm__("FUN_084e6b04");
    int commit(int) __asm__("FUN_08c68130");
    int alloc() __asm__("FUN_08c68b04");
    int set(int, unsigned char) __asm__("FUN_084e6b30");
    int start(int) __asm__("FUN_08c67a48");
};
struct M20_bae8 { Sub0835bae8 *get() __asm__("FUN_084ec54c"); };
struct C0835bae8 {
    char pad[8]; M8_bae8 *m_8; char pad2[8]; M20_bae8 *m_20;
    void f(const int &flag, const unsigned char &v) __asm__("FUN_0835bae8");
};
void C0835bae8::f(const int &flag, const unsigned char &v) {
    CHBTrace trace(&ti0835bae8);
    int id = m_8->find(0xcb3);
    if (flag) {
        if (id != 0xffff) {
            m_20->get()->stop(id);
            m_20->get()->commit(id);
        } else {
            trace.info(m_bae8_1);
        }
    } else {
        if (id == 0xffff) {
            unsigned short nid = (unsigned short)m_20->get()->alloc();
            m_8->reg(0xcb3, nid);
            m_20->get()->set(nid, v);
            m_20->get()->start(nid);
            m_20->get()->commit(nid);
        } else {
            trace.warning(m_bae8_2);
        }
    }
}

struct EqData0835ca {
    unsigned char m[12];
    EqData0835ca(const unsigned char &);
};
struct Obj0835ca34 {
    char pad0[0x1b8];
    int m_1b8; char p1[12];
    int m_1c8; char p2[12];
    int m_1d8; char p3[12];
    int m_1e8; char p4[12];
    int m_1f8; char p5[12];
    int m_208; char p6[12];
    int m_218; char p7[12];
    int m_228;
    int get(int *, int) __asm__("FUN_08c625b0");
};
struct M20_ca34 { Obj0835ca34 *get() __asm__("FUN_084ec784"); };
struct C0835ca34 {
    char pad[12]; M12_c4 *m_12; int m_16; M20_ca34 *m_20;
    void f(const int &flag, const int &band) __asm__("FUN_0835ca34");
};
void C0835ca34::f(const int &flag, const int &band) {
    if (flag) {
        EqData0835ca eq(255);
        Obj0835ca34 *o = m_20->get();
        eq.m[0] = (unsigned char)(band + 1);
        eq.m[1] = (unsigned char)o->get(&o->m_1b8, band);
        eq.m[2] = (unsigned char)o->get(&o->m_1c8, band);
        eq.m[3] = (unsigned char)o->get(&o->m_1d8, band);
        eq.m[4] = (unsigned char)o->get(&o->m_1e8, band);
        eq.m[5] = (unsigned char)o->get(&o->m_1f8, band);
        eq.m[6] = (unsigned char)o->get(&o->m_208, band);
        eq.m[7] = (unsigned char)o->get(&o->m_218, band);
        eq.m[8] = (unsigned char)o->get(&o->m_228, band);
        m_12->v37(eq);
    } else {
        m_12->v37(EqData0835ca(255));
    }
}

extern const CHBTraceInfo ti0835d550 __asm__("d_09cd8fe8");
extern const char msg0835d550[] __asm__("d_09493278");
extern const CHBTraceInfo ti0835dbd8 __asm__("d_09cd901c");
extern const char msg0835dbd8[] __asm__("d_09493498");
struct M12_d550 { ObjDspA *get() __asm__("FUN_084ec308"); };
struct M12_dbd8 { ObjDspA *get() __asm__("FUN_084ec31c"); };
struct Sub44_d5 {
    char pad[28];
    int m_1c;
    inline int curId() const { return m_1c; }
    char pad2[8];
    int m_28;
    int getId() __asm__("FUN_0834ba1a");
};
struct Sub654_d5 {
    void send(const int &, const int &) __asm__("FUN_08390af4");
};
struct Sub90c_d5 {
    char pad[88];
    int m_58;
    inline void setFlag(int f) { m_58 = f; }
};
struct Dev_d5 {
    char pad0[68];
    Sub44_d5 m_44;
    inline Sub44_d5 *get44() { return &m_44; }
    char pad1[0x654 - 68 - 44];
    Sub654_d5 *m_654;
    char pad2[0x90c - 0x658];
    Sub90c_d5 m_90c;
    inline Sub90c_d5 *get90c() { return &m_90c; }
};
struct M8_d5 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(unsigned char);
    char pad[0xe8 - 4];
    unsigned char m_e8;
};
struct List_d5 {
    int m_cnt;
    inline int count() const { return m_cnt; }
    int *at(int) __asm__("FUN_08073230");
    void remove(int, int) __asm__("FUN_08080b58");
};
struct C0835d550 {
    int m_0; Dev_d5 *m_4; M8_d5 *m_8; M12_d550 *m_12; List_d5 m_list;
    void f(const int &flag) __asm__("FUN_0835d550");
};
void C0835d550::f(const int &flag) {
    CHBTrace trace(&ti0835d550);
    int v = getValDsp2(&m_12->get()->m_1a8);
    Sub90c_d5 *s9 = m_4->get90c();
    int f = 0;
    if (flag) goto set1;
    if (v) { set1: f = 1; }
    s9->setFlag(f);
    if (flag) {
        m_8->v9(m_8->m_e8 | 2);
    } else {
        if (m_4->get44()->m_28) {
            if (m_4->get44()->getId() != m_4->get44()->m_1c || !getValDsp2(&m_12->get()->m_1a8)) {
                int i = 0;
                while (m_list.count()) {
                    trace.info(msg0835d550, *m_list.at(i));
                    Sub654_d5 *p = m_4->m_654;
                    int cid = m_4->get44()->getId();
                    p->send(cid, *m_list.at(i));
                    m_list.remove(i, i);
                    i++;
                }
            }
        }
        m_8->v9(m_8->m_e8 & 0xfd);
    }
}
struct C0835dbd8 {
    int m_0; Dev_d5 *m_4; M8_d5 *m_8; M12_dbd8 *m_12; List_d5 m_list;
    void f(const int &flag) __asm__("FUN_0835dbd8");
};
void C0835dbd8::f(const int &flag) {
    CHBTrace trace(&ti0835dbd8);
    Sub90c_d5 *s9 = m_4->get90c();
    int f = 0;
    if (flag || getValDsp2(&m_12->get()->m_1a8))
        f = 1;
    s9->setFlag(f);
    if (flag) {
        m_8->v9(m_8->m_e8 | 1);
    } else {
        if (m_4->get44()->m_28) {
            if (m_4->get44()->getId() != m_4->get44()->m_1c || !getValDsp2(&m_12->get()->m_1a8)) {
                int i = 0;
                while (m_list.count()) {
                    trace.info(msg0835dbd8, *m_list.at(i));
                    Sub654_d5 *p = m_4->m_654;
                    int cid = m_4->get44()->curId();
                    p->send(cid, *m_list.at(i));
                    m_list.remove(i, i);
                    i++;
                }
            }
        }
        m_8->v9(m_8->m_e8 & 0xfe);
    }
}

extern const CHBTraceInfo ti0835b554 __asm__("d_09cd8f6c");
struct Sub0835b554 {
    int setMode(int) __asm__("FUN_08359b90");
    int setB(unsigned char) __asm__("FUN_08359bd4");
    int setC(int) __asm__("FUN_08359c14");
    int setD(int) __asm__("FUN_08359c54");
    int commit() __asm__("FUN_08c6d43a");
};
struct M20_b554 { Sub0835b554 *get() __asm__("FUN_084ec3f8"); };
struct C0835b554 {
    char pad[20];
    M20_b554 *m_20;
    void f(const int &mode, const unsigned char &v) __asm__("FUN_0835b554");
};
void C0835b554::f(const int &mode, const unsigned char &v) {
    CHBTrace trace(&ti0835b554);
    switch (mode) {
    case 0: m_20->get()->setMode(0); break;
    case 1: m_20->get()->setMode(65); break;
    case 2: m_20->get()->setMode(66); break;
    case 3: m_20->get()->setMode(67); break;
    case 4: m_20->get()->setMode(68); break;
    case 5: m_20->get()->setMode(69); break;
    case 6: m_20->get()->setMode(70); break;
    case 7: m_20->get()->setMode(77); break;
    case 8: m_20->get()->setMode(86); break;
    case 9: m_20->get()->setMode(88); break;
    }
    m_20->get()->setB(v);
    m_20->get()->setC(0);
    m_20->get()->setD(0);
    m_20->get()->commit();
}

struct Obj0835c7e8 { char pad[0x1a8]; int m_1a8; int m_1ac; };
struct M20_c7e8 {
    Obj0835c7e8 *getA() __asm__("FUN_084ec36c");
    Obj0835c7e8 *getB() __asm__("FUN_084ec380");
};
struct M12_c7e8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual void v34(const int &);
};
struct C0835c7e8 {
    char pad[8]; M8_14c *m_8; M12_c7e8 *m_12; int m_16; M20_c7e8 *m_20;
    void f(const int &flag) __asm__("FUN_0835c7e8");
};
void C0835c7e8::f(const int &flag) {
    if (flag) {
        int res;
        if (!m_8->m_14c || getValDsp(&m_20->getA()->m_1a8) == 3) {
            switch (getValDsp(&m_20->getB()->m_1ac)) {
            case 0: res = 1; break;
            case 1: res = 2; break;
            case 2: res = 3; break;
            case 4: res = 4; break;
            case 5: res = 5; break;
            case 6: res = 6; break;
            case 7: res = 7; break;
            case 8: res = 8; break;
            case 9: res = 9; break;
            case 10: res = 10; break;
            case 11: res = 11; break;
            default: res = 0; break;
            }
        } else {
            switch (getValDsp(&m_20->getA()->m_1a8)) {
            case 0: res = 1; break;
            case 1: res = 2; break;
            case 2: res = 3; break;
            default: res = 0; break;
            }
        }
        m_12->v34(res);
    } else {
        m_12->v34(0);
    }
}
