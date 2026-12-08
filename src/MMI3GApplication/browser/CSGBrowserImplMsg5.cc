/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN2BXC1ERKS_=0x08c7aa38 _ZN2BXD1Ev=0x08c7aa60 _ZN8BMsg6354C1Ei2BX9CHBStringii=0x083a6354 _ZN8BMsgBasenwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8BMsg7054C1EiRK9CHBStringS2_S2_S2_S2_iS2_=0x083a7054 _ZN8BMsg61acC1EiRKiRK9CHBStringRKj=0x083a61ac _ZN8BMsg6750C1Eiii=0x083a6750 _ZN8BMsg7180C1Eiiii=0x083a7180 _ZN8BMsg64a8C1EiiPK4BSeti=0x083a64a8 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceInfo9cd97cc __asm__("d_09cd97cc");
extern const char text94e8eb4[] __asm__("s_094e8eb4");
extern const char text94e8ef4[] __asm__("s_094e8ef4");
extern const char text94e8f7c[] __asm__("s_094e8f7c");
extern const char text94e8fa0[] __asm__("s_094e8fa0");
extern const char text94e8ff0[] __asm__("s_094e8ff0");
extern const char text94e9158[] __asm__("s_094e9158");
extern const char text94e917c[] __asm__("s_094e917c");
extern const char text94e9190[] __asm__("s_094e9190");
extern const char text94e963c[] __asm__("s_094e963c");
extern const char text94e965c[] __asm__("s_094e965c");
extern const char text94e8c30[] __asm__("s_094e8c30");
extern const char sourceFile[] __asm__("s_094e852c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *browserSub(void *base) __asm__("FUN_0839c0b0");
class BrowserQueue { public: void post(int a, void *msg) __asm__("FUN_083a8860"); };
BrowserQueue *browserQueue(void *base) __asm__("FUN_0839b3e4");
int browserCheck83aa308(void *sub, int a) __asm__("FUN_083aa308");
void *browserSub438(void *base) __asm__("FUN_0839db7c");
int browserCall83a7a74(void *sub, int a, int b) __asm__("FUN_083a7a74");

struct BMsgBase {
    void *operator new(unsigned size) throw();
};

struct BMsg7054 : BMsgBase {
    BMsg7054(int kind, const CHBString &a, const CHBString &b, const CHBString &c, const CHBString &d,
             const CHBString &e, int s, const CHBString &f);
    char m_raw[40];
};

struct BMsg61ac : BMsgBase {
    BMsg61ac(int kind, const int &a, const CHBString &b, const unsigned &c);
    char m_raw[24];
};

struct BMsg6750 : BMsgBase {
    BMsg6750(int p0, int p1, int p2);
    char m_raw[20];
};

struct BMsg7180 : BMsgBase {
    BMsg7180(int kind, int a, int b, int c);
    char m_raw[24];
};

struct BX {
    BX(const BX &o);
    ~BX();
    int m_;
};

struct BMsg6354 : BMsgBase {
    BMsg6354(int kind, BX a, CHBString b, int c, int d);
    char m_raw[28];
};

struct BSet {
    char m_0[176];
    int m_176;
    char m_180[240];
    CHBString m_420;
};

struct BMsg64a8 : BMsgBase {
    BMsg64a8(int kind, int a, const BSet *b, int c);
    char m_raw[556];
};

class CSGBrowserImplB {
public:
    void f0839bf28(const CHBString &a, const CHBString &b, const CHBString &c, const CHBString &d,
                   const CHBString &e, int s, const CHBString &f) __asm__("FUN_0839bf28");
    void f0839c780(const int &a, const CHBString &b, const unsigned &c) __asm__("FUN_0839c780");
    void f0839cc98(const int &a, const BSet *b, int c) __asm__("FUN_0839cc98");
    void f0839b88c(const BX &a, const CHBString &b, const int &c, const int &d) __asm__("FUN_0839b88c");
    void f0839dba0(const int &a, const int &x) __asm__("FUN_0839dba0");
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58(const int &v) = 0;
    virtual void vf59() = 0;
    virtual void vf60(const int &v) = 0;
    virtual void vf61(const int &v) = 0;

private:
    char m_pad4[968];
    char m_3cc[1];
    char m_pad3cd[7];
    char m_3d4[1];
    char m_pad3d5[15];
    char m_3e4[1];
    char m_pad3e5[3];
    CHBString m_3e8;
    char m_pad3ec[76];
    char m_438[1];
};

void CSGBrowserImplB::f0839bf28(const CHBString &a, const CHBString &b, const CHBString &c, const CHBString &d,
                                const CHBString &e, int s, const CHBString &f)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8eb4, a.c_str(), b.c_str(), c.c_str());
    trace.info(text94e8ef4, d.c_str(), e.c_str(), f.c_str());
    BMsg7054 *msg = new BMsg7054(20, a, b, c, d, e, s, f);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImplB::f0839c780(const int &a, const CHBString &b, const unsigned &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8f7c, a, b.c_str());
    trace.info(text94e8fa0, c & 1, (c >> 1) & 1, (c >> 2) & 1, (c >> 3) & 1, (c >> 4) & 1, (c >> 5) & 1);
    unsigned ok = browserCheck83aa308(browserSub(m_3e4), a);
    if (ok) {
        BMsg61ac *msg = new BMsg61ac(30, a, b, c);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(1146, sourceFile);
        trace.warning(text94e8ff0, a);
        vf60(ok);
    }
}

void CSGBrowserImplB::f0839cc98(const int &a, const BSet *b, int c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9158, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        if (b->m_176) {
            m_3e8 = b->m_420;
            trace.info(text94e917c, m_3e8.c_str());
        }
        BMsg64a8 *msg = new BMsg64a8(14, a, b, c);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(992, sourceFile);
        trace.warning(text94e9190, a);
        vf61(2);
    }
}

void CSGBrowserImplB::f0839dba0(const int &a, const int &x)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e963c, a, x);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        if (x == 9 || x == 10) {
            int dir = x == 10 ? -1 : 1;
            if (browserCall83a7a74(browserSub438(m_438), a, dir) == 1) {
                BMsg6750 *msg = new BMsg6750(2, 13, 0);
                browserQueue(m_3cc)->post(0, msg);
            }
        } else {
            BMsg7180 *msg = new BMsg7180(9, a, 0, x);
            browserQueue(m_3cc)->post(0, msg);
        }
    } else {
        hbAssertFailed(912, sourceFile);
        trace.warning(text94e965c, a);
    }
}

void CSGBrowserImplB::f0839b88c(const BX &a, const CHBString &b, const int &c, const int &d)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8c30, b.c_str(), c, d);
    BMsg6354 *msg = new BMsg6354(23, a, b, c, d);
    browserQueue(m_3cc)->post(0, msg);
}
