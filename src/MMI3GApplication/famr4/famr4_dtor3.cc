/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9C0884dec0D1Ev=0x0884dec0 _ZTV9C0884dec0=0x0966aea0 _ZN9B0884dec0D2Ev=0x080753b4 _ZN9Q0884dec0D2Ev=0x0914c2e8 _ZN9R0884dec0D2Ev=0x0871a394 _ZdlPv=0x0807e414 _ZN9C0884df88D0Ev=0x0884df88 _ZTV9C0884df88=0x0966aea0 _ZN9B0884df88D2Ev=0x080753b4 _ZN9Q0884df88D2Ev=0x0914c2e8 _ZN9R0884df88D2Ev=0x0871a394 _ZdlPv=0x0807e414 _ZN9C0885c928D1Ev=0x0885c928 _ZTV9C0885c928=0x09671da4 _ZN9B0885c928D2Ev=0x080753b4 _ZN9Q0885c928D2Ev=0x09155d34 _ZN9R0885c928D2Ev=0x0871a394 _ZdlPv=0x0807e414 _ZN9C0885c9f0D0Ev=0x0885c9f0 _ZTV9C0885c9f0=0x09671da4 _ZN9B0885c9f0D2Ev=0x080753b4 _ZN9Q0885c9f0D2Ev=0x09155d34 _ZN9R0885c9f0D2Ev=0x0871a394 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void famr4Dtor3First();
void famr4Dtor3First()
{
}
struct B0884dec0 {
    virtual ~B0884dec0();
    char pad[16];
};
struct Q0884dec0 {
    virtual ~Q0884dec0();
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual void q63();
    virtual void q64();
    virtual void q65();
    virtual void q66();
    virtual void q67();
    char pad[672];
};
struct R0884dec0 {
    virtual ~R0884dec0();
};
struct I0884dec0 {
    virtual ~I0884dec0();
};
struct M0884dec0 {
    void remove(R0884dec0 *r) __asm__("FUN_08719618");
    static void log(const char *s) __asm__("FUN_08719578");
};
extern const char s0884dec0[] __asm__("s_0966b060");
struct C0884dec0 : B0884dec0, Q0884dec0, R0884dec0 {
    virtual void k();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18();
    virtual void k19();
    virtual void k20();
    virtual void k21();
    virtual void k22();
    virtual void k23();
    virtual void k24();
    virtual void k25();
    ~C0884dec0();
    char pad2[12];
    I0884dec0 *a;
    I0884dec0 *b;
    M0884dec0 *m;
};
C0884dec0::~C0884dec0()
{
    delete a;
    a = 0;
    delete b;
    b = 0;
    if (m) {
        m->remove(this);
        M0884dec0::log(s0884dec0);
    }
}

struct B0884df88 {
    virtual ~B0884df88();
    char pad[16];
};
struct Q0884df88 {
    virtual ~Q0884df88();
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual void q63();
    virtual void q64();
    virtual void q65();
    virtual void q66();
    virtual void q67();
    char pad[672];
};
struct R0884df88 {
    virtual ~R0884df88();
};
struct I0884df88 {
    virtual ~I0884df88();
};
struct M0884df88 {
    void remove(R0884df88 *r) __asm__("FUN_08719618");
    static void log(const char *s) __asm__("FUN_08719578");
};
extern const char s0884df88[] __asm__("s_0966b060");
struct C0884df88 : B0884df88, Q0884df88, R0884df88 {
    virtual void k();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18();
    virtual void k19();
    virtual void k20();
    virtual void k21();
    virtual void k22();
    virtual void k23();
    virtual void k24();
    virtual void k25();
    ~C0884df88();
    char pad2[12];
    I0884df88 *a;
    I0884df88 *b;
    M0884df88 *m;
};
C0884df88::~C0884df88()
{
    delete a;
    a = 0;
    delete b;
    b = 0;
    if (m) {
        m->remove(this);
        M0884df88::log(s0884df88);
    }
}

struct B0885c928 {
    virtual ~B0885c928();
    char pad[16];
};
struct Q0885c928 {
    virtual ~Q0885c928();
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    char pad[552];
};
struct R0885c928 {
    virtual ~R0885c928();
};
struct I0885c928 {
    virtual ~I0885c928();
};
struct M0885c928 {
    void remove(R0885c928 *r) __asm__("FUN_08719618");
    static void log(const char *s) __asm__("FUN_08719578");
};
extern const char s0885c928[] __asm__("s_09671edc");
struct C0885c928 : B0885c928, Q0885c928, R0885c928 {
    virtual void k();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18();
    ~C0885c928();
    char pad2[12];
    I0885c928 *a;
    I0885c928 *b;
    M0885c928 *m;
};
C0885c928::~C0885c928()
{
    delete a;
    a = 0;
    delete b;
    b = 0;
    if (m) {
        m->remove(this);
        M0885c928::log(s0885c928);
    }
}

struct B0885c9f0 {
    virtual ~B0885c9f0();
    char pad[16];
};
struct Q0885c9f0 {
    virtual ~Q0885c9f0();
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    char pad[552];
};
struct R0885c9f0 {
    virtual ~R0885c9f0();
};
struct I0885c9f0 {
    virtual ~I0885c9f0();
};
struct M0885c9f0 {
    void remove(R0885c9f0 *r) __asm__("FUN_08719618");
    static void log(const char *s) __asm__("FUN_08719578");
};
extern const char s0885c9f0[] __asm__("s_09671edc");
struct C0885c9f0 : B0885c9f0, Q0885c9f0, R0885c9f0 {
    virtual void k();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    virtual void k15();
    virtual void k16();
    virtual void k17();
    virtual void k18();
    ~C0885c9f0();
    char pad2[12];
    I0885c9f0 *a;
    I0885c9f0 *b;
    M0885c9f0 *m;
};
C0885c9f0::~C0885c9f0()
{
    delete a;
    a = 0;
    delete b;
    b = 0;
    if (m) {
        m->remove(this);
        M0885c9f0::log(s0885c9f0);
    }
}
