/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7BMsg710nwEj=0x0807e738 _ZN7BMsg710C1EiRKi=0x083ac710 _ZN7BMsg30cnwEj=0x0807e738 _ZN7BMsg30cC1Eii=0x083ac30c _ZN7BMsg388nwEj=0x0807e738 _ZN7BMsg388C1Eii=0x083ac388 _ZN7BMsg400nwEj=0x0807e738 _ZN7BMsg400C1EiRK9CHBStringi=0x083ac400 _ZN7BMsg520nwEj=0x0807e738 _ZN7BMsg520C1Ei=0x083ac520 _ZN7BMsg590nwEj=0x0807e738 _ZN7BMsg590C1EiRK9CHBStringS2_iii=0x083ac590 _ZN7BMsg668nwEj=0x0807e738 _ZN7BMsg668C1EiRK9CHBStringi=0x083ac668 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace9cd9924 __asm__("d_09cd9924");
extern const CHBTraceInfo trace9cd9930 __asm__("d_09cd9930");
extern const CHBTraceInfo trace9cd993c __asm__("d_09cd993c");
extern const char text94ec268[] __asm__("s_094ec268");
extern const char text94ec270[] __asm__("s_094ec270");
extern const char text94ec2a8[] __asm__("s_094ec2a8");
extern const char text94ec2cc[] __asm__("s_094ec2cc");
extern const char text94ec2e4[] __asm__("s_094ec2e4");
extern const char text94ec300[] __asm__("s_094ec300");
extern const char text94ec354[] __asm__("s_094ec354");
extern const char text94ec36c[] __asm__("s_094ec36c");
extern const char text94ec3a0[] __asm__("s_094ec3a0");

class BrowserQueue { public: void post(int a, void *msg) __asm__("FUN_083a8860"); };
BrowserQueue *browserQueue(void *base) __asm__("FUN_0839b3e4");

struct BMsg710 {
    BMsg710(int kind, const int &a);
    void *operator new(unsigned size) throw();
    char m_raw[16];
};
struct BMsg30c {
    BMsg30c(int kind, int a);
    void *operator new(unsigned size) throw();
    char m_raw[16];
};
struct BMsg388 {
    BMsg388(int kind, int a);
    void *operator new(unsigned size) throw();
    char m_raw[16];
};
struct BMsg400 {
    BMsg400(int kind, const CHBString &a, int b);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};
struct BMsg520 {
    BMsg520(int kind);
    void *operator new(unsigned size) throw();
    char m_raw[12];
};
struct BMsg590 {
    BMsg590(int kind, const CHBString &a, const CHBString &b, int c, int d, int e);
    void *operator new(unsigned size) throw();
    char m_raw[32];
};
struct BMsg668 {
    BMsg668(int kind, const CHBString &a, int b);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

class BrowserImpl2 {
public:
    char m_0[80];
    char m_80[4];
    void f083aaf7c(int a) __asm__("FUN_083aaf7c");
    void f083ab000(int a) __asm__("FUN_083ab000");
    void f083ab084(const int &a) __asm__("FUN_083ab084");
    void f083ab108(const CHBString &a, const int &b) __asm__("FUN_083ab108");
    void f083ab244() __asm__("FUN_083ab244");
    void f083ab2c0(const CHBString &a, const CHBString &b, const int &c) __asm__("FUN_083ab2c0");
    void f083ab384(const CHBString &a, const int &b) __asm__("FUN_083ab384");
};

void BrowserImpl2::f083aaf7c(int a)
{
    CHBTrace trace(&trace9cd993c);
    trace.info(text94ec2a8);
    BMsg710 *msg = new BMsg710(29, a);
    browserQueue(m_80)->post(0, msg);
}

void BrowserImpl2::f083ab000(int a)
{
    CHBTrace trace(&trace9cd993c);
    trace.info(text94ec2cc);
    BMsg30c *msg = new BMsg30c(22, a);
    browserQueue(m_80)->post(0, msg);
}

void BrowserImpl2::f083ab084(const int &a)
{
    CHBTrace trace(&trace9cd993c);
    trace.info(text94ec2e4);
    BMsg388 *msg = new BMsg388(21, a);
    browserQueue(m_80)->post(0, msg);
}

void BrowserImpl2::f083ab108(const CHBString &a, const int &b)
{
    CHBTrace trace(&trace9cd9924);
    trace.info(text94ec300, a.c_str(), b ? text94ec268 : text94ec270);
    BMsg400 *msg = new BMsg400(8, a, b);
    browserQueue(m_80)->post(0, msg);
}

void BrowserImpl2::f083ab244()
{
    CHBTrace trace(&trace9cd993c);
    trace.info(text94ec354);
    BMsg520 *msg = new BMsg520(6);
    browserQueue(m_80)->post(0, msg);
}

void BrowserImpl2::f083ab2c0(const CHBString &a, const CHBString &b, const int &c)
{
    CHBTrace trace(&trace9cd9930);
    trace.info(text94ec36c, a.c_str(), b.c_str(), c ? text94ec268 : text94ec270);
    BMsg590 *msg = new BMsg590(4, a, b, c, 0, 0);
    browserQueue(m_80)->post(0, msg);
}

void BrowserImpl2::f083ab384(const CHBString &a, const int &b)
{
    CHBTrace trace(&trace9cd9924);
    trace.info(text94ec3a0, a.c_str(), b ? text94ec268 : text94ec270);
    BMsg668 *msg = new BMsg668(3, a, b);
    browserQueue(m_80)->post(0, msg);
}
