/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringaSERKS_=0x080641d0 _ZN7MsgAb74C1Eii=0x08988868 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_ab74 __asm__("d_09d06b88");
extern const char msg_ab74_1[] __asm__("s_096fd788");
extern const char msg_ab74_e[] __asm__("s_096fd5d8");
extern "C" void F08989b28(void *) __asm__("FUN_08989b28");
extern "C" void F091420a4(void *, unsigned int) __asm__("FUN_091420a4");
extern "C" void F08989204(void *) __asm__("FUN_08989204");
extern "C" void F091b5760(void *, int) __asm__("FUN_091b5760");
extern "C" void F091b5724(void *, int) __asm__("FUN_091b5724");

struct MsgAb74 {
    int m_0, m_4;
    MsgAb74(int a, int b);
    ~MsgAb74() {}
};

struct QAb74 {
    char m[4];
    void push(const MsgAb74 &m) __asm__("FUN_0898a928");
};

struct OwnerAb74 {
    char m_0[0xe58];
    char m_e58[4];
};

struct Sub17c_ab74 {
    char m_0[40];
    OwnerAb74 *m_28;
};

class C0898ab74 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(const int &);
    void requestDeleteAll(const int &id) __asm__("FUN_0898ab74");

private:
    char m_4[0x70 - 4];
    char m_70[0xb8 - 0x70];
    char m_b8[0x100 - 0xb8];
    char m_100[0x17c - 0x100];
    Sub17c_ab74 m_17c;
    char m_1a8[0x1cc - 0x1a8];
    QAb74 m_1cc;
};

void C0898ab74::requestDeleteAll(const int &id)
{
    CHBTrace trace(&trace_ab74);
    trace.info(msg_ab74_1, id);
    switch (id) {
    case 0: {
        F08989b28(m_70);
        F091420a4(this, 0xc0000001U);
        QAb74 *q = &m_1cc;
        __asm__("" : "+r"(q));
        q->push(MsgAb74(6, 0));
        F08989204(this);
        break;
    }
    case 1:
        F08989b28(m_b8);
        F091420a4(this, 0xc0000003U);
        m_1cc.push(MsgAb74(8, 0));
        m_1cc.push(MsgAb74(9, 0));
        F08989204(this);
        break;
    case 2: {
        F08989b28(m_100);
        F091420a4(this, 0xc0000006U);
        v11(1);
        F091b5760(m_17c.m_28->m_e58, 0);
        F091b5724(m_17c.m_28->m_e58, 0);
        unsigned long q = 0x1cc;
        __asm__("" : "+r"(q));
        q += (unsigned long)this;
        ((QAb74 *)q)->push(MsgAb74(7, 0));
        F08989204(this);
        break;
    }
    case 3:
        F08989b28(m_70);
        F091420a4(this, 0xc0000001U);
        F08989b28(m_b8);
        F091420a4(this, 0xc0000003U);
        F08989b28(m_100);
        F091420a4(this, 0xc0000006U);
        v11(1);
        F091b5760(m_17c.m_28->m_e58, 0);
        F091b5724(m_17c.m_28->m_e58, 0);
        m_1cc.push(MsgAb74(6, 0));
        m_1cc.push(MsgAb74(8, 0));
        m_1cc.push(MsgAb74(7, 0));
        F08989204(this);
        break;
    default:
        trace.error(msg_ab74_e, id);
        break;
    }
}

extern const CHBTraceInfo trace_957c __asm__("d_09d06b10");
extern const char msg_957c_1[] __asm__("s_096fd23c");
extern const char msg_957c_2[] __asm__("s_096fd278");
extern const char msg_957c_3[] __asm__("s_096fd2c0");
extern const char msg_957c_4[] __asm__("s_096fd2dc");
extern const char msg_957c_5[] __asm__("s_096fd310");
extern const char msg_957c_6[] __asm__("s_096fd34c");
extern const char msg_957c_7[] __asm__("s_096fd364");
extern const char msg_957c_8[] __asm__("s_096fd370");
extern const char msg_957c_9[] __asm__("s_096fd37c");
extern const CHBString empty_957c __asm__("d_09a6b4c0");

struct ClEntry957c {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_c;
};

struct ClList957c {
    int m_count;
    ClEntry957c *at(int i) __asm__("FUN_08985708");
};

struct StrList957c {
    int m_count;
    const CHBString *at(int i) const __asm__("FUN_0806c590");
};

struct ResList957c {
    int m_count;
    const void *at(int i) const __asm__("FUN_0883c2e0");
};

extern "C" int F0806d7e8(const CHBString *, const CHBString *) __asm__("FUN_0806d7e8");
extern "C" unsigned long long F0907311a(const void *) __asm__("FUN_0907311a");
extern "C" const CHBString *F09073158(const void *) __asm__("FUN_09073158");
extern "C" int F0813706c(const CHBString *, const CHBString *) __asm__("FUN_0813706c");
extern "C" int F090731a6(const void *) __asm__("FUN_090731a6");
extern "C" void F08989314(void *, ClList957c &) __asm__("FUN_08989314");

class C0898957c {
public:
    int updateCallList(ClList957c &cl, const StrList957c &nums, const ResList957c &res) __asm__("FUN_0898957c");
};

int C0898957c::updateCallList(ClList957c &cl, const StrList957c &nums, const ResList957c &res)
{
    CHBTrace trace(&trace_957c);
    if (nums.m_count == 0) {
        trace.warning(msg_957c_1);
        return 1;
    }
    if (nums.m_count != res.m_count) {
        trace.warning(msg_957c_2, nums.m_count, res.m_count);
        return 0;
    }
    int modified = 0;
    for (int i = 0; i < cl.m_count; i++) {
        ClEntry957c *e = cl.at(i);
        if (trace.isEnabled(64))
            trace.debug(msg_957c_3, e->m_4.c_str());
        for (int j = 0; j < nums.m_count; j++) {
            if (trace.isEnabled(64))
                trace.debug(msg_957c_4, nums.at(j)->c_str(), e->m_4.c_str());
            if (F0806d7e8(&e->m_4, nums.at(j)) != 0) {
                if (F0907311a(res.at(j)) == 0ULL) {
                    if (trace.isEnabled(64))
                        trace.debug(msg_957c_5, e->m_4.c_str());
                    e->m_8 = empty_957c;
                    modified = 1;
                    break;
                }
                trace.info(msg_957c_6);
                if (F0813706c(&e->m_8, F09073158(res.at(j))) != 0) {
                    trace.info(msg_957c_7);
                    e->m_8 = *F09073158(res.at(j));
                }
                if (e->m_c != F090731a6(res.at(j))) {
                    trace.info(msg_957c_8);
                    e->m_c = F090731a6(res.at(j));
                }
                modified = 1;
                break;
            }
        }
    }
    if (modified)
        F08989314(this, cl);
    trace.info(msg_957c_9, modified);
    return modified;
}
