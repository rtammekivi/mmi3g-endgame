/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12Item0879fa2cC1ERKS_=0x0879ecf8 _ZN12Item0879fa2cD1Ev=0x0879ea1c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern char dA08776cfc[] __asm__("d_09cf798c");
extern char dB08776cfc[] __asm__("d_09cf797c");
extern char dC08776cfc[] __asm__("d_09cf796c");
extern void *gp08776cfc __asm__("d_09a39b38");
void getv08776cfc(const char *a, const char *b, int *p) __asm__("FUN_0807c07c");
void setv08776cfc(void *o, int f, short *s) __asm__("FUN_08775b68");

int f08776cfc() __asm__("FUN_08776cfc");

int f08776cfc()
{
    int a = 0;
    int b = 0;
    getv08776cfc(dA08776cfc, dB08776cfc, &a);
    getv08776cfc(dA08776cfc, dC08776cfc, &b);
    if (gp08776cfc) {
        short s = a;
        setv08776cfc(gp08776cfc, b != 0, &s);
        a = (unsigned short)s;
    }
    return a;
}

extern const CHBTraceInfo trace0877589c __asm__("d_09cf7e70");
extern const char s0_0877589c[] __asm__("s_095e90e4");
extern const char s1_0877589c[] __asm__("s_095e9114");
extern const char s2_0877589c[] __asm__("s_095e9144");
extern const char s3_0877589c[] __asm__("s_095e9174");
extern const char s4_0877589c[] __asm__("s_095e91a4");
extern const char s5_0877589c[] __asm__("s_095e91d8");
extern const char s6_0877589c[] __asm__("s_095e920c");
void h0877589c(char *p, int v) __asm__("FUN_0918f940");

void f0877589c(char *self, int ev) __asm__("FUN_0877589c");

void f0877589c(char *self, int ev)
{
    CHBTrace trace(&trace0877589c);
    int v;
    switch (ev) {
    case 0xc0000002: trace.info(s0_0877589c); v = 0xc0000000; break;
    case 0xc0000003: trace.info(s1_0877589c); v = 0xc0000001; break;
    case 0xc0000005: trace.info(s2_0877589c); v = 0xc0000002; break;
    case 0xc0000008: trace.info(s3_0877589c); v = 0xc0000003; break;
    case 0xc0000009: trace.info(s4_0877589c); v = 0xc0000004; break;
    case 0xc000000a: trace.info(s5_0877589c); v = 0xc0000005; break;
    default: goto done;
    }
    trace.info(s6_0877589c);
    h0877589c(self + 20, v);
done:;
}

extern const CHBTraceInfo trace087cd824 __asm__("d_09cfa39c");
extern const char s0087cd824[] __asm__("s_09625c80");
extern const char s1087cd824[] __asm__("s_09625cd8");
extern const char s2087cd824[] __asm__("s_09625d28");
extern const char s3087cd824[] __asm__("s_09625d54");

class Req087cd824 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3(char *self, const CHBString &s, int a, int b, int c);
};

class Self087cd824 {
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
    virtual int v15();
    void f087cd824(Req087cd824 *req) __asm__("FUN_087cd824");
    char m_4[20];
    int m_24;
    int m_28;
    char m_32[32];
    int m_64;
    int m_68;
};

void Self087cd824::f087cd824(Req087cd824 *req)
{
    CHBTrace trace(&trace087cd824);
    int err = v15();
    if (err) {
        trace.error(s0087cd824);
        return;
    }
    if (m_28 <= 0) {
        trace.error(s1087cd824);
        return;
    }
    {
        trace.info(s2087cd824);
        m_68 = err;
        m_24 = req->v3((char *)this, CHBString(s3087cd824), 0, err, 1);
    }
}

extern const CHBTraceInfo trace0877431c __asm__("d_09cf7edc");
extern const char s0_0877431c[] __asm__("s_095e8940");
extern const char s1_0877431c[] __asm__("s_095e8960");
extern const char s2_0877431c[] __asm__("s_095e8998");
extern const char s3_0877431c[] __asm__("s_095e89b8");
void h0877431c(char *p, unsigned v) __asm__("FUN_091906a0");

struct Sub0877431c {
    char m_0[0xf8];
    unsigned m_f8;
    char m_fc[0x1a4 - 0xfc];
    int m_1a4;
};

void f0877431c(char *self, unsigned a, int flag) __asm__("FUN_0877431c");

void f0877431c(char *self, unsigned a, int flag)
{
    Sub0877431c *sub = (Sub0877431c *)(self + 20);
    CHBTrace trace(&trace0877431c);
    if (flag) {
        trace.info(s0_0877431c, a);
        h0877431c((char *)sub, a);
    } else {
        unsigned cur = 0;
        if (sub->m_1a4 == 2)
            cur = sub->m_f8;
        if (cur == a)
            return;
        if (cur < a) {
            cur = a;
            if (a > 100) {
                cur = 100;
                trace.warning(s1_0877431c, a);
            }
            trace.info(s2_0877431c, a);
            h0877431c((char *)sub, cur);
        } else {
            trace.warning(s3_0877431c, cur, a);
        }
    }
}

extern const CHBTraceInfo trace08790c54 __asm__("d_09cf8bec");
extern const char s0_08790c54[] __asm__("s_095f7798");
extern const char s1_08790c54[] __asm__("s_095f77c0");
int h08790c54(int k) __asm__("FUN_08f740bc");

struct Dev08790c54 {
    const int &st() const { return m_144; }
    const int &kind() const { return m_164; }
    const int &extra() const { return m_168; }
    char m_0[0x144];
    int m_144;
    char m_148[0x164 - 0x148];
    int m_164;
    int m_168;
};

class Sink08790c54 {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65(int *p);
    virtual void v66();
    virtual void v67(int *p);
};

struct Cls08790c54 {
    void f08790c54() __asm__("FUN_08790c54");
    char m_0[8];
    Sink08790c54 *m_8;
    char m_12[4];
    Dev08790c54 *m_16;
};

void Cls08790c54::f08790c54()
{
    CHBTrace trace(&trace08790c54);
    Dev08790c54 *d = m_16;
    int st = d->st();
    int kind = d->kind();
    if (st == 2) {
        switch (kind) {
        case 4: {
            int one;
            trace.info(s0_08790c54, h08790c54(4));
            m_8->v67(&(one = 1));
            break;
        }
        case 5: {
            int v = d->extra();
            trace.info(s1_08790c54, h08790c54(5), v);
            m_8->v65(&v);
            break;
        }
        }
    }
}

extern const CHBTraceInfo trace0879d344 __asm__("d_09cf9394");
extern const char s0_0879d344[] __asm__("s_095ffe08");
extern const char s1_0879d344[] __asm__("s_095ffe34");
extern const char s2_0879d344[] __asm__("s_095ffe68");
int find0879d344(void *o, char *p) __asm__("FUN_080949b0");
void clear0879d344(char *p) __asm__("FUN_08094a38");
void h0879d344(void *p) __asm__("FUN_0844cdbc");

struct Src0879d344 {
    char m_0[20];
    void *m_20;
};

class Cls0879d344 {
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual int v37(int a);
    void f0879d344(Src0879d344 *src) __asm__("FUN_0879d344");
    char m_4[44];
    void *m_48;
    char m_52[12];
    int m_64;
    char m_68[16];
    char m_84[16];
    char m_100[16];
};

void Cls0879d344::f0879d344(Src0879d344 *src)
{
    CHBTrace trace(&trace0879d344);
    int r = find0879d344(src->m_20, m_68);
    if (r) {
        if (m_64 > 0) {
            trace.info(s0_0879d344, m_64);
            h0879d344(m_48);
            m_64--;
        } else {
            clear0879d344(m_68);
            m_64 = 80;
        }
    } else {
        if (find0879d344(src->m_20, m_84)) {
            trace.warning(s1_0879d344);
            m_64 = r;
            v37(1);
        }
        if (find0879d344(src->m_20, m_100))
            trace.info(s2_0879d344);
    }
}

extern const CHBTraceInfo trace0879fa2c __asm__("d_09cf9428");
extern const char s0_0879fa2c[] __asm__("s_09601414");
extern const char s1_0879fa2c[] __asm__("s_09601458");
extern const char s2_0879fa2c[] __asm__("s_09601494");

struct Item0879fa2c {
    Item0879fa2c(const Item0879fa2c &o) __asm__("FUN_0879ecf8");
    ~Item0879fa2c() __asm__("FUN_0879ea1c");
    char m_0[48];
};

class Cls0879fa2c {
public:
    int a0879fa2c() __asm__("FUN_0879ea54");
    void b0879fa2c(const Item0879fa2c &it) __asm__("FUN_0879f468");
    void f0879fa2c() __asm__("FUN_0879fa2c");
    char m_0[24];
    int m_24;
    char m_28[48];
    int m_76;
};

struct Lst0879fa2c {
    int m_n;
    Item0879fa2c &at(int i) __asm__("FUN_0879ee64");
    void drop() __asm__("FUN_0879ed4c");
};

void Cls0879fa2c::f0879fa2c()
{
    CHBTrace trace(&trace0879fa2c);
    if (m_24) {
        trace.error(s0_0879fa2c, a0879fa2c());
        return;
    }
    Lst0879fa2c *l = (Lst0879fa2c *)&m_76;
    if (l->m_n > 0) {
        Item0879fa2c it(l->at(l->m_n - 1));
        l->drop();
        trace.info(s1_0879fa2c, l->m_n);
        b0879fa2c(it);
    } else {
        trace.info(s2_0879fa2c);
    }
}
