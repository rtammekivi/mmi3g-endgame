/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9COpListb5C1Ev=0x084a7bf0 _ZN9COpListb5D1Ev=0x084aaf74 _ZN9COpItemb5C1Ev=0x08f7bf24 _ZN9COpItemb5D1Ev=0x08f7bfd8 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_b5d0 __asm__("d_09cddca4");
extern const char s_b5d0_1[] __asm__("s_095306bc");
extern const char s_b5d0_err[] __asm__("s_09530714");
extern const int noReqId_b5d0 __asm__("d_09931fc8");

struct StateListB5 {
    int m_count;
    int size() const { return m_count; }
    const int &at(int i) const __asm__("FUN_084ab388");
};

struct StrListB5 {
    int m_count;
    int size() const { return m_count; }
    const CHBString &at(int i) const __asm__("FUN_0806c590");
};

struct COpItemb5 {
    COpItemb5();
    ~COpItemb5();
    CHBString m_0;
    CHBString m_4;
    CHBString m_8;
    int m_c;
    int m_10;
};

struct COpListb5 {
    COpListb5();
    ~COpListb5();
    void resize(int n, const COpItemb5 &val) __asm__("FUN_084ab540");
    COpItemb5 &at(int i) __asm__("FUN_084ab3bc");
    char m[32];
};

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V8(p) V4(p##a) V4(p##b)
#define V16(p) V8(p##a) V8(p##b)
#define V32(p) V16(p##a) V16(p##b)
#define V64(p) V32(p##a) V32(p##b)

class CB5Base {
public:
    V64(a) V32(b) V16(c) V4(d)
    virtual int mapResult(int a, int b);
    char m_4[16];
};

class CB5Sub {
public:
    V64(s)
    virtual void s64(const int &res, const int &cnt, const COpListb5 &list, const int &rsn);
    char m_sub[0x284 - 24];
};

class C084ab5d0 : public CB5Base, public CB5Sub {
public:
    void Resp_ReadOperatorList(const int &count, const StateListB5 &states, const StrListB5 &codes,
                               const StrListB5 &names, const StrListB5 &shortNames,
                               const int &result, const int &reason, int gcfResult, void *ctx) __asm__("FUN_084ab5d0");

private:
    int m_284;
};

void C084ab5d0::Resp_ReadOperatorList(const int &count, const StateListB5 &states, const StrListB5 &codes,
                                      const StrListB5 &names, const StrListB5 &shortNames,
                                      const int &result, const int &reason, int gcfResult, void *ctx)
{
    CHBTrace trace(&trace_b5d0);
    trace.info(s_b5d0_1, count, result, reason, gcfResult);
    COpListb5 out;
    if (gcfResult == 0) {
        int n = states.size();
        if (n == codes.size() && n == names.size() && n == shortNames.size()) {
            out.resize(n, COpItemb5());
            for (int i = 0; i < n; i++) {
                out.at(i).m_c = states.at(i);
                out.at(i).m_0 = codes.at(i);
                out.at(i).m_4 = names.at(i);
                out.at(i).m_8 = shortNames.at(i);
                out.at(i).m_10 = 4;
            }
        } else {
            trace.error(s_b5d0_err);
            gcfResult = 1;
        }
    }
    m_284 = noReqId_b5d0;
    s64(mapResult(result, gcfResult), count, out, reason);
}
