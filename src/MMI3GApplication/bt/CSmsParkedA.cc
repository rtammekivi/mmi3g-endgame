/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10CList88080C1Ev=0x080642b0 _ZN10CBase88080C2EPKc=0x09122888 _ZN9C08988080C1EPv=0x08988080 _ZTV9C08988080=0x096fc504 _ZN10CBase8cd2cC2Ev=0x08f7fd94 _ZN9C0898cd2cC1Ev=0x0898cd2c _ZTV9C0898cd2c=0x096fe7a0 _ZN11CBaseA7e3ecD2Ev=0x091c7c5c _ZN11CBaseB7e3ecD2Ev=0x08fddbb0 _ZN11CBaseC7e3ecD2Ev=0x091333b8 _ZN10CMemA7e3ecD1Ev=0x080728e0 _ZN9C0897e3ecD1Ev=0x0897e3ec _ZTV9C0897e3ec=0x0970a3cc */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" int *F084ab2b8(void *, int) __asm__("FUN_084ab2b8");
extern "C" int *F084ab284(void *, int) __asm__("FUN_084ab284");

struct InnerDa68 {
    char m_0[16];
    int m_cnt16;
    char m_14[12];
    int m_cnt32;
};

struct StateDa68 {
    char m_0[0x9c];
    InnerDa68 m_9c;
    char m_c0[0x194 - 0xc0];
    int m_194;
};

struct HolderDa68 {
    char m_0[20];
    StateDa68 *m_14;
};

struct ObjDa68 {
    char m_0[0x4e4];
    HolderDa68 *m_4e4;
};

int f0898da68(ObjDa68 *self) __asm__("FUN_0898da68");
int f0898da68(ObjDa68 *self)
{
    StateDa68 *st = self->m_4e4->m_14;
    InnerDa68 *in = &st->m_9c;
    if (st->m_194 != 2)
        return 0;
    goto enter;
ret1:
    return 1;
enter:
    for (int i = 0; i < in->m_cnt32; i++) {
        if (*F084ab2b8(&in->m_cnt32, i) == 2)
            goto ret1;
    }
    return 0;
}

int f0897e8a8(ObjDa68 *self) __asm__("FUN_0897e8a8");
int f0897e8a8(ObjDa68 *self)
{
    StateDa68 *st = self->m_4e4->m_14;
    register unsigned long ip __asm__("r9") = 0x9c;
    __asm__("" : "+r"(ip));
    ip += (unsigned long)st;
    InnerDa68 *in = (InnerDa68 *)ip;
    if (st->m_194 != 2)
        return 0;
    int cnt = 0;
    for (int i = 0; i < in->m_cnt16; i++) {
        if (*F084ab284(&in->m_cnt16, i) != 0)
            cnt++;
    }
    return cnt;
}

class CBase88080Prim {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    char m_0[12];
};

class CBase88080Sub {
public:
    virtual void s0();
    char m_s[8];
};

class CBase88080 : public CBase88080Prim, public CBase88080Sub {
public:
    virtual void v0();
    CBase88080(const char *name);
};

struct CList88080 {
    int m_d[4];
    CList88080();
    void clear() __asm__("FUN_0806e1c4");
};

extern const char msg_88080[] __asm__("s_096fc750");
extern const CHBTraceInfo trace_88080 __asm__("d_09d06a50");
extern "C" void F09122a70(void *, unsigned int, int) __asm__("FUN_09122a70");

class C08988080 : public CBase88080 {
public:
    virtual void v0();
    C08988080(void *arg);
    void *m_1c;
    int m_20;
    CList88080 m_24;
    CList88080 m_34;
};

C08988080::C08988080(void *arg)
    : CBase88080(msg_88080), m_1c(arg), m_20(0), m_24(), m_34()
{
    CHBTrace trace(&trace_88080);
    F09122a70(this, 0x80000007U, 1);
    m_24.clear();
    m_34.clear();
}

class CSub8cd2cA { public: virtual void a0(); virtual void a1(); virtual void a2(); char m[12]; };
class CSub8cd2cB { public: virtual void b0(); virtual void b1(); virtual void b2(); char m[12]; };
class CSub8cd2cC { public: virtual void c0(); virtual void c1(); virtual void c2(); char m[12]; };
class CSub8cd2c0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    char m[12];
};

class CBase8cd2c : public CSub8cd2c0, public CSub8cd2cA, public CSub8cd2cB, public CSub8cd2cC {
public:
    virtual void v0();
    CBase8cd2c();
    CHBString m_40;
    char m_44[0xac - 0x44];
    int m_ac;
    char m_b0[0xc0 - 0xb0];
    int m_c0;
    char m_c4[0x11c - 0xc4];
};

extern const unsigned char d_096f886e __asm__("d_096f886e");
extern "C" int F0839075c(const char *) __asm__("FUN_0839075c");
extern "C" void F0898ccdc(void *) __asm__("FUN_0898ccdc");

class C0898cd2c : public CBase8cd2c {
public:
    virtual void v0();
    C0898cd2c();
    unsigned char m_11c;
    unsigned char m_11d;
};

C0898cd2c::C0898cd2c()
    : CBase8cd2c()
{
    m_11c = 80;
    m_11d = d_096f886e;
    m_c0 = 1;
    m_ac = F0839075c(m_40.c_str());
    F0898ccdc(this);
}

class CBaseA7e3ec {
public:
    virtual ~CBaseA7e3ec();
    virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5();
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    char m_a[0x6c - 4];
};

class CBaseB1_7e3ec {
public:
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7();
    virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11();
    virtual void b12();
    char m[12];
};
class CBaseB2_7e3ec {
public:
    virtual void bb0(); virtual void bb1(); virtual void bb2(); virtual void bb3();
    char m[8];
};
class CBaseB7e3ec : public CBaseB1_7e3ec, public CBaseB2_7e3ec {
public:
    virtual ~CBaseB7e3ec();
};

class CBaseC1_7e3ec {
public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11();
    virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15();
    virtual void c16(); virtual void c17(); virtual void c18(); virtual void c19();
    virtual void c20(); virtual void c21(); virtual void c22(); virtual void c23();
    virtual void c24(); virtual void c25(); virtual void c26(); virtual void c27();
    virtual void c28(); virtual void c29(); virtual void c30(); virtual void c31();
    virtual void c32(); virtual void c33(); virtual void c34(); virtual void c35();
    virtual void c36(); virtual void c37(); virtual void c38(); virtual void c39();
    virtual void c40(); virtual void c41(); virtual void c42(); virtual void c43();
    virtual void c44(); virtual void c45(); virtual void c46();
    char m[12];
};
class CBaseC2_7e3ec {
public:
    virtual void cc0();
    char m[12];
};
class CBaseC7e3ec : public CBaseC1_7e3ec, public CBaseC2_7e3ec {
public:
    virtual ~CBaseC7e3ec();
};

struct CMemA7e3ec {
    int m[5];
    ~CMemA7e3ec();
};

class C0897e3ec : public CBaseA7e3ec, public CBaseB7e3ec, public CBaseC7e3ec {
public:
    virtual void a2();
    virtual ~C0897e3ec();
    CMemA7e3ec m_a8;
    CHBString m_bc;
};

C0897e3ec::~C0897e3ec()
{
}
