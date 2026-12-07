/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

struct ExtMed7Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
};

extern const CHBTraceInfo trace085d22d4 __asm__("d_09ce1cc0");
extern const char textA085d22d4[] __asm__("s_0958c26c");
extern const char textB085d22d4[] __asm__("s_0958c284");

struct ExtMed7Tail {
    char m_0[48];
    int m_48;
    int m_52;
    int m_56;
};

class ExtMed7Ctrl {
public:
    void f085d22d4() __asm__("FUN_085d22d4");

private:
    int m_0;
    ExtMed7Iface *m_4;
    char m_8[48];
    int m_56;
    char m_60[240];
    int m_300;
    int m_304;
    int m_308;
};

void ExtMed7Ctrl::f085d22d4()
{
    CHBTrace trace(&trace085d22d4);
    trace.info(textA085d22d4);
    int v = m_56;
    if (v) {
        ExtMed7Tail *t = (ExtMed7Tail *)((char *)this + 252);
        t->m_48 = 1;
        t->m_56 = 1;
        m_4->v17();
    } else {
        trace.info(textB085d22d4);
        m_300 = v;
    }
}

extern const CHBTraceInfo trace085d23c8 __asm__("d_09ce1c9c");
extern const char textA085d23c8[] __asm__("s_0958c34c");
extern const char textB085d23c8[] __asm__("s_0958c364");
void *get085d23c8(void *p) __asm__("FUN_0874fdea");
int test085d23c8(void *p, int n) __asm__("FUN_085d1e9c");
int check085d23c8(void *p) __asm__("FUN_08c6d43a");

class ExtMed7Ctrl2 {
public:
    void f085d23c8() __asm__("FUN_085d23c8");

private:
    char m_0[44];
    void *m_44;
};

void ExtMed7Ctrl2::f085d23c8()
{
    CHBTrace trace(&trace085d23c8);
    trace.info(textA085d23c8);
    if (m_44) {
        if (!test085d23c8(get085d23c8(m_44), 4) || !check085d23c8(get085d23c8(m_44)))
            trace.error(textB085d23c8);
    }
}

extern const CHBTraceInfo trace085d385c __asm__("d_09ce196c");
extern const char textA085d385c[] __asm__("s_0958d150");

class ExtMed7Ctrl4 {
public:
    int f085d385c() __asm__("FUN_085d385c");

private:
    char m_0[44];
    void *m_44;
};

int ExtMed7Ctrl4::f085d385c()
{
    CHBTrace trace(&trace085d385c);
    trace.info(textA085d385c);
    if (m_44) {
        if (!test085d23c8(get085d23c8(m_44), 4) || !check085d23c8(get085d23c8(m_44))) {
            trace.error(textB085d23c8);
            return 70;
        }
        return 0;
    }
    return 70;
}

extern const CHBTraceInfo trace085d4094 __asm__("d_09ce1a5c");
extern const char textA085d4094[] __asm__("s_0958d888");
extern const char textB085d4094[] __asm__("s_0958d8b8");
extern const char textC085d4094[] __asm__("s_0958d8e8");
void *getA085d4094(void *p) __asm__("FUN_0874fe4e");
void *getB085d4094(void *p) __asm__("FUN_0874fdfe");
void *getC085d4094(void *p) __asm__("FUN_0874fe12");
int check085d4094(void *p) __asm__("FUN_08c5d65c");

class ExtMed7Ctrl5 {
public:
    void f085d4094() __asm__("FUN_085d4094");

private:
    char m_0[44];
    void *m_44;
};

void ExtMed7Ctrl5::f085d4094()
{
    CHBTrace trace(&trace085d4094);
    if (m_44) {
        if (!check085d4094(getA085d4094(m_44)))
            trace.error(textA085d4094);
        if (!check085d4094(getB085d4094(m_44)))
            trace.error(textB085d4094);
        if (!check085d4094(getC085d4094(m_44)))
            trace.error(textC085d4094);
    }
}

extern const CHBTraceInfo trace085d4134 __asm__("d_09ce1a50");
extern const char textA085d4134[] __asm__("s_0958d918");
extern const char textB085d4134[] __asm__("s_0958d944");
extern const char textC085d4134[] __asm__("s_0958d978");
extern const char textD085d4134[] __asm__("s_0958d9ac");
void *getA085d4134(void *p) __asm__("FUN_0874feee");
void *getB085d4134(void *p) __asm__("FUN_0874ff02");
void *getC085d4134(void *p) __asm__("FUN_0874fec6");
void *getD085d4134(void *p) __asm__("FUN_0874ff16");

class ExtMed7Ctrl6 {
public:
    void f085d4134() __asm__("FUN_085d4134");

private:
    char m_0[44];
    void *m_44;
};

void ExtMed7Ctrl6::f085d4134()
{
    CHBTrace trace(&trace085d4134);
    if (m_44) {
        if (!check085d4094(getA085d4134(m_44)))
            trace.error(textA085d4134);
        if (!check085d4094(getB085d4134(m_44)))
            trace.error(textB085d4134);
        if (!check085d4094(getC085d4134(m_44)))
            trace.error(textC085d4134);
        if (!check085d4094(getB085d4134(m_44)))
            trace.error(textB085d4134);
        if (!check085d4094(getD085d4134(m_44)))
            trace.error(textD085d4134);
    }
}

extern const CHBTraceInfo trace085d2454 __asm__("d_09ce1c90");
extern const char textA085d2454[] __asm__("s_0958c398");
extern const char textB085d2454[] __asm__("s_0958c3c4");
void *get085d2454(void *p) __asm__("FUN_0874fe26");
int test085d2454(void *p, unsigned char n) __asm__("FUN_085d1ffc");

class ExtMed7Ctrl7 {
public:
    void f085d2454(const int *a) __asm__("FUN_085d2454");

private:
    char m_0[44];
    void *m_44;
    char m_48[260];
    int m_308;
};

void ExtMed7Ctrl7::f085d2454(const int *a)
{
    CHBTrace trace(&trace085d2454);
    int local;
    trace.info(textA085d2454, *a);
    if (m_44) {
        void *(*get)(void *) = get085d2454;
        local = 1;
        typedef int (*Fn)(void *, int *);
        (*(Fn *)(*(char **)this + 196))(this, &local);
        if (!test085d2454(get(m_44), *a + 1) || !check085d23c8(get(m_44)))
            trace.error(textB085d2454);
        else
            m_308 = 0;
    }
}

extern const CHBTraceInfo trace085d4bc0 __asm__("d_09ce193c");
extern const char textA085d4bc0[] __asm__("s_0958dcc0");
extern const char textB085d4bc0[] __asm__("s_0958dd10");
extern const char textC085d4bc0[] __asm__("s_0958dd70");
extern const char textD085d4bc0[] __asm__("s_0958dd8c");

class ExtMed7Ctrl8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int v17();
    void f085d4bc0() __asm__("FUN_085d4bc0");
    int check() __asm__("FUN_085d4a7c");

private:
    char m_4[96];
    int m_100;
    char m_104[208];
    int m_312;
};

void ExtMed7Ctrl8::f085d4bc0()
{
    CHBTrace trace(&trace085d4bc0);
    trace.info(textA085d4bc0);
    m_312 = 0;
    switch (m_100) {
    case 1:
        trace.info(textB085d4bc0);
        if (check() < 0)
            v17();
        break;
    case 3:
        trace.info(textC085d4bc0);
        v17();
        break;
    case 9:
        trace.info(textD085d4bc0);
        v17();
        break;
    }
}

extern const CHBTraceInfo trace085d420c __asm__("d_09ce19cc");
extern const char textA085d420c[] __asm__("s_0958d9dc");
extern const char textB085d420c[] __asm__("s_0958d9ec");
void *get085d420c(void *p) __asm__("FUN_0874fdd8");
CHBString *str085d420c(void *p) __asm__("FUN_08c57118");
void call085d4134(void *p) __asm__("FUN_085d4134");
void call085d4094(void *p) __asm__("FUN_085d4094");

class ExtMed7Ctrl9 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    void f085d420c() __asm__("FUN_085d420c");

private:
    char m_4[40];
    void *m_44;
    char m_48[236];
    int m_284;
    CHBString m_288;
};

void ExtMed7Ctrl9::f085d420c()
{
    CHBTrace trace(&trace085d420c);
    if (m_44) {
        m_288 = *str085d420c((char *)get085d420c(m_44) + 424);
        if (trace.isEnabled(64))
            trace.debug(textA085d420c, m_288.c_str());
        bool same;
        {
            CHBString ref(textB085d420c);
            same = ref == m_288;
        }
        if (same) {
            m_284 = 0;
            call085d4134(this);
            call085d4094(this);
        } else {
            m_284 = 1;
            call085d4094(this);
        }
        v12();
    }
}

extern const CHBTraceInfo trace085d4c80 __asm__("d_09ce1984");
extern const char textA085d4c80[] __asm__("s_0958dda8");
extern const char textB085d4c80[] __asm__("s_0958ddc0");
void *get085d4c80(void *p) __asm__("FUN_0874fe76");
int val085d4c80(void *p) __asm__("FUN_0809d03c");

class ExtMed7Ctrl10 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    void f085d4c80() __asm__("FUN_085d4c80");
    int check() __asm__("FUN_085d4a7c");

private:
    char m_4[40];
    void *m_44;
    char m_48[52];
    int m_100;
    char m_104[188];
    int m_292;
    int m_296;
    char m_300[12];
    int m_312;
};

void ExtMed7Ctrl10::f085d4c80()
{
    CHBTrace trace(&trace085d4c80);
    if (m_44 && m_296 != 1) {
        int x = val085d4c80((char *)get085d4c80(m_44) + 424);
        trace.info(textA085d4c80, x);
        switch (x) {
        case 3:
        case 5:
            m_296 = 6;
            v11();
            break;
        case 2:
            if (m_100 == 1)
                check();
            break;
        case 8:
            trace.info(textB085d4c80);
            m_312 = 1;
            break;
        case 12: {
            int local = 1;
            typedef int (*Fn)(void *, int *);
            (*(Fn *)(*(char **)this + 196))(this, &local);
            break;
        }
        }
    }
}

extern const CHBTraceInfo trace085d2608 __asm__("d_09ce1c48");
extern const char textA085d2608[] __asm__("s_0958c494");
extern const char textB085d2608[] __asm__("s_0958c4b0");
extern const char textC085d2608[] __asm__("s_0958c4e4");

class ExtMed7Ctrl12 {
public:
    int f085d2608() __asm__("FUN_085d2608");

private:
    char m_0[44];
    void *m_44;
    char m_48[260];
    int m_308;
    int m_312;
    int m_316;
};

int ExtMed7Ctrl12::f085d2608()
{
    CHBTrace trace(&trace085d2608);
    trace.info(textA085d2608);
    if (m_44) {
        if (m_308 == 0) {
            trace.info(textB085d2608);
            return 0;
        }
        if (!test085d23c8(get085d23c8(m_44), 0) || !check085d23c8(get085d23c8(m_44))) {
            trace.error(textC085d2608);
            return 70;
        }
        m_316 = 0;
        return 0;
    }
    return 70;
}
