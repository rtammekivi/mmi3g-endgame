/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 __sdivsi3_i4=0x08048e3c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace_swu __asm__("d_09cde244");

class CSWUpdateCtx {
public:
    virtual ~CSWUpdateCtx();
    int m_type;
};

class CSWUpdateBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual int sendNext();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual int mapResult(int a, int b);
    char m_4[16];
};

class CSWUpdateSub {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(unsigned char pct);
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(const int &res);
    virtual void s11(const int &res);
    virtual void s12(const int &res);
};

class CSGTelDevSWUpdateResp : public CSWUpdateBase, public CSWUpdateSub {
public:
    void f084bbf44(const int &a, int gcf) __asm__("FUN_084bbf44");
    void f084bc13c(const int &a, const int &b, int gcf, CSWUpdateCtx *ctx) __asm__("FUN_084bc13c");

private:
    char m_18[0x124 - 24];
    int m_124;
    int m_128;
};

void CSGTelDevSWUpdateResp::f084bbf44(const int &a, int gcf)
{
    CHBTrace trace(&trace_swu);
    if (gcf != 0 || a != 0) {
        s10(mapResult(a, gcf));
    } else {
        if (sendNext() == 0) {
            if (m_124 != 0)
                s4((unsigned char)((m_128 * 100) / m_124));
            s10(0);
        }
    }
}

void CSGTelDevSWUpdateResp::f084bc13c(const int &a, const int &b, int gcf, CSWUpdateCtx *ctx)
{
    CHBTrace trace(&trace_swu);
    int res = mapResult(b, gcf);
    s4(0);
    if (gcf == 0 && b == 0) {
        if (ctx->m_type == 1) {
            if (a == 2)
                res = 1;
        } else if (a != 0) {
            res = 1;
        } else if (m_128 != m_124) {
            res = 6;
        }
    }
    if (ctx->m_type == 1)
        s11(res);
    else
        s12(res);
    delete ctx;
}

extern char d_09a313a1[] __asm__("d_09a313a1");

struct CHBStrIter {
    char *m_p;
    ~CHBStrIter() { m_p = d_09a313a1; }
    void advance(const CHBStrIter &src, int n) __asm__("FUN_08077670");
};

class CHBStrExt {
public:
    unsigned int length() const { return *(unsigned int *)(*(char **)this + 12); }
    char at(unsigned int i) const __asm__("FUN_08077918");
    CHBStrIter begin() const __asm__("FUN_080776f6");
    CHBString left(const CHBStrIter &it) const __asm__("FUN_080792ec");
    CHBString right(const CHBStrIter &it) const __asm__("FUN_0807918c");
    CHBStrExt &operator=(const CHBString &o) __asm__("FUN_080641d0");
    char *m_data;
};

class CSWUpdateSendNext {
public:
    int hexDigit(char c) __asm__("FUN_084bbc6a");
    int f084bbca0() __asm__("FUN_084bbca0");

private:
    char m_0[0x88];
    char m_api[0x128 - 0x88];
    unsigned int m_128;
    CHBStrExt m_12c;
};

extern "C" int swuCallSend(void *api, const CHBString &s, int zero) __asm__("FUN_084bc82c");

int CSWUpdateSendNext::f084bbca0()
{
    unsigned int len = m_12c.length() >> 1;
    int ret = 0;
    if (len != 0) {
        unsigned int hi = hexDigit(m_12c.at(0));
        unsigned int lo = hexDigit(m_12c.at(1));
        unsigned int n = ((hi << 4) | lo) + 1;
        if (len >= n) {
            CHBStrIter it = m_12c.begin();
            it.advance(it, (int)(n * 2));
            swuCallSend(m_api, m_12c.left(it), 0);
            m_12c = m_12c.right(it);
            m_128 += n;
            ret = 1;
        }
    }
    return ret;
}
