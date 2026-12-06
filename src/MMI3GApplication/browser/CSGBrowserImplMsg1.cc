/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17BrowserMsg83a6750nwEj=0x0807e738 _ZN17BrowserMsg83a6750C1Eiii=0x083a6750 _ZN17BrowserMsg83a66d8nwEj=0x0807e738 _ZN17BrowserMsg83a66d8C1Eii=0x083a66d8 _ZN17BrowserMsg83a6a0cnwEj=0x0807e738 _ZN17BrowserMsg83a6a0cC1EiRK9CHBStringi=0x083a6a0c _ZN17BrowserMsg83a73b4nwEj=0x0807e738 _ZN17BrowserMsg83a73b4C1Eiii=0x083a73b4 _ZN17BrowserMsg83a7434nwEj=0x0807e738 _ZN17BrowserMsg83a7434C1EiRKiS1_S1_=0x083a7434 _ZN17BrowserMsg83a6fd0nwEj=0x0807e738 _ZN17BrowserMsg83a6fd0C1Eiiii=0x083a6fd0 _ZN17BrowserMsg83a62e4nwEj=0x0807e738 _ZN17BrowserMsg83a62e4C1Ei=0x083a62e4 _ZN17BrowserMsg83a777cnwEj=0x0807e738 _ZN17BrowserMsg83a777cC1EiRK9CHBStringS2_=0x083a777c _ZN17BrowserMsg83a764cnwEj=0x0807e738 _ZN17BrowserMsg83a764cC1EiRK9CHBStringRKi=0x083a764c _ZN17BrowserMsg83a7570nwEj=0x0807e738 _ZN17BrowserMsg83a7570C1EiRK9CHBStringS2_S2_=0x083a7570 _ZN17BrowserMsg83a625cnwEj=0x0807e738 _ZN17BrowserMsg83a625cC1Eiiiii=0x083a625c _ZN17BrowserMsg83a612cnwEj=0x0807e738 _ZN17BrowserMsg83a612cC1Eiii=0x083a612c _ZN17BrowserMsg83a6428nwEj=0x0807e738 _ZN17BrowserMsg83a6428C1Eiii=0x083a6428 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceInfo9cd9784 __asm__("d_09cd9784");
extern const CHBTraceInfo traceInfo9cd9790 __asm__("d_09cd9790");
extern const CHBTraceInfo traceInfo9cd979c __asm__("d_09cd979c");
extern const CHBTraceInfo traceInfo9cd97a8 __asm__("d_09cd97a8");
extern const CHBTraceInfo traceInfo9cd97cc __asm__("d_09cd97cc");
extern const char text94e89e8[] __asm__("s_094e89e8");
extern const char text94e8a24[] __asm__("s_094e8a24");
extern const char text94e8a2c[] __asm__("s_094e8a2c");
extern const char text94e8a34[] __asm__("s_094e8a34");
extern const char text94e8aa8[] __asm__("s_094e8aa8");
extern const char text94e8ac8[] __asm__("s_094e8ac8");
extern const char text94e8b00[] __asm__("s_094e8b00");
extern const char text94e8bb0[] __asm__("s_094e8bb0");
extern const char text94e8bd4[] __asm__("s_094e8bd4");
extern const char text94e8bd8[] __asm__("s_094e8bd8");
extern const char text94e8bdc[] __asm__("s_094e8bdc");
extern const char text94e8c10[] __asm__("s_094e8c10");
extern const char text94e8e0c[] __asm__("s_094e8e0c");
extern const char text94e8e20[] __asm__("s_094e8e20");
extern const char text94e8e30[] __asm__("s_094e8e30");
extern const char text94e8e48[] __asm__("s_094e8e48");
extern const char text94e8e78[] __asm__("s_094e8e78");
extern const char text94e8e8c[] __asm__("s_094e8e8c");
extern const char text94e8f38[] __asm__("s_094e8f38");
extern const char text94e9018[] __asm__("s_094e9018");
extern const char text94e9048[] __asm__("s_094e9048");
extern const char text94e9074[] __asm__("s_094e9074");
extern const char text94e9090[] __asm__("s_094e9090");
extern const char text94e90b8[] __asm__("s_094e90b8");
extern const char text94e90e4[] __asm__("s_094e90e4");
extern const char text94e9108[] __asm__("s_094e9108");
extern const char text94e9138[] __asm__("s_094e9138");
extern const char text94e91bc[] __asm__("s_094e91bc");
extern const char text94e91e0[] __asm__("s_094e91e0");
extern const char text94e9204[] __asm__("s_094e9204");
extern const char text94e9224[] __asm__("s_094e9224");
extern const char text94e9248[] __asm__("s_094e9248");
extern const char text94e9264[] __asm__("s_094e9264");
extern const char text94e928c[] __asm__("s_094e928c");
extern const char text94e92a8[] __asm__("s_094e92a8");
extern const char text94e9318[] __asm__("s_094e9318");
extern const char text94e9334[] __asm__("s_094e9334");
extern const char text94e9360[] __asm__("s_094e9360");
extern const char text94e937c[] __asm__("s_094e937c");
extern const char text94e93a8[] __asm__("s_094e93a8");
extern const char text94e93bc[] __asm__("s_094e93bc");
extern const char text94e93e4[] __asm__("s_094e93e4");
extern const char text94e9410[] __asm__("s_094e9410");
extern const char text94e9434[] __asm__("s_094e9434");
extern const char text94e9454[] __asm__("s_094e9454");
extern const char text94e9478[] __asm__("s_094e9478");
extern const char text94e949c[] __asm__("s_094e949c");
extern const char text94e94c4[] __asm__("s_094e94c4");
extern const char text94e94ec[] __asm__("s_094e94ec");
extern const char text94e951c[] __asm__("s_094e951c");
extern const char text94e9550[] __asm__("s_094e9550");
extern const char text94e9580[] __asm__("s_094e9580");
extern const char text94e95ac[] __asm__("s_094e95ac");
extern const char text94e95d0[] __asm__("s_094e95d0");
extern const char text94e9608[] __asm__("s_094e9608");
extern const char text94e9684[] __asm__("s_094e9684");
extern const char text94e96ac[] __asm__("s_094e96ac");
extern const char text94e96d0[] __asm__("s_094e96d0");
extern const char text94e9700[] __asm__("s_094e9700");
extern const char text94e9734[] __asm__("s_094e9734");
extern const char text94e9758[] __asm__("s_094e9758");
extern const char text94e9774[] __asm__("s_094e9774");
extern const char text94e9798[] __asm__("s_094e9798");
extern const char text94e97b0[] __asm__("s_094e97b0");
extern const char text94e97d4[] __asm__("s_094e97d4");
extern const char text94e92cc[] __asm__("s_094e92cc");
extern const char text94e92ec[] __asm__("s_094e92ec");
extern const char text94e8f68[] __asm__("s_094e8f68");
extern const char sourceFile[] __asm__("s_094e852c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *browserSub(void *base) __asm__("FUN_0839c0b0");
class BrowserQueue { public: void post(int a, void *msg) __asm__("FUN_083a8860"); int busy() __asm__("FUN_083a8774"); };
BrowserQueue *browserQueue(void *base) __asm__("FUN_0839b3e4");
int browserCheck83aa308(void *sub, int a) __asm__("FUN_083aa308");
void browserCall83aa2b8(void *sub, const int *a) __asm__("FUN_083aa2b8");
int browserConv83a470c(void *p) __asm__("FUN_083a470c");
void browserCall83aa55c(void *sub, const int *a) __asm__("FUN_083aa55c");
int browserCheck83aa4e0(void *sub, int a) __asm__("FUN_083aa4e0");
void *browserSub438(void *base) __asm__("FUN_0839db7c");
int browserCall83a7988(void *sub, int a, int b, int c) __asm__("FUN_083a7988");
void *browserSub434(void *base) __asm__("FUN_0839d734");
int browserCall83a7c9c(void *sub, int a, int b, int c) __asm__("FUN_083a7c9c");
int browserCall83a7a08(void *sub, int a, int b, int c) __asm__("FUN_083a7a08");
void *browserSub438(void *base) __asm__("FUN_0839db7c");
int browserCall83a7ad0(void *sub, int a) __asm__("FUN_083a7ad0");
void *browserSub438(void *base) __asm__("FUN_0839db7c");
int browserCall83a7ae8(void *sub, int a) __asm__("FUN_083a7ae8");
void *browserSub438(void *base) __asm__("FUN_0839db7c");
void *browserSub434(void *base) __asm__("FUN_0839d734");
int browserCall83a7cc4(void *sub, int a, int b, int c) __asm__("FUN_083a7cc4");
void *browserSub434(void *base) __asm__("FUN_0839d734");
int browserCall83a7c74(void *sub, int a, int b, int c) __asm__("FUN_083a7c74");
void *browserSub434(void *base) __asm__("FUN_0839d734");
int browserCall83a7c4c(void *sub, int a, int b, int c) __asm__("FUN_083a7c4c");
struct BrowserEvt { char m_0[20]; void *m_20; };
int browserCompare(void *a, void *b) __asm__("FUN_080949b0");
struct BrowserEvt2 { char m_0[20]; unsigned m_20; };
int browserConv(void *p) __asm__("FUN_083a56cc");

struct BrowserMsg83a6750 {
    BrowserMsg83a6750(int p0, int p1, int p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

struct BrowserMsg83a66d8 {
    BrowserMsg83a66d8(int p0, int p1);
    void *operator new(unsigned size) throw();
    char m_raw[16];
};

struct BrowserMsg83a6a0c {
    BrowserMsg83a6a0c(int p0, const CHBString & p1, int p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

struct BrowserMsg83a73b4 {
    BrowserMsg83a73b4(int p0, int p1, int p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

struct BrowserMsg83a7434 {
    BrowserMsg83a7434(int p0, const int & p1, const int & p2, const int & p3);
    void *operator new(unsigned size) throw();
    char m_raw[24];
};

struct BrowserMsg83a6fd0 {
    BrowserMsg83a6fd0(int p0, int p1, int p2, int p3);
    void *operator new(unsigned size) throw();
    char m_raw[24];
};

struct BrowserMsg83a62e4 {
    BrowserMsg83a62e4(int p0);
    void *operator new(unsigned size) throw();
    char m_raw[12];
};

struct BrowserMsg83a777c {
    BrowserMsg83a777c(int p0, const CHBString & p1, const CHBString & p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

struct BrowserMsg83a764c {
    BrowserMsg83a764c(int p0, const CHBString & p1, const int & p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

struct BrowserMsg83a7570 {
    BrowserMsg83a7570(int p0, const CHBString & p1, const CHBString & p2, const CHBString & p3);
    void *operator new(unsigned size) throw();
    char m_raw[24];
};

struct BrowserMsg83a625c {
    BrowserMsg83a625c(int p0, int p1, int p2, int p3, int p4);
    void *operator new(unsigned size) throw();
    char m_raw[28];
};

struct BrowserMsg83a612c {
    BrowserMsg83a612c(int p0, int p1, int p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

struct BrowserMsg83a6428 {
    BrowserMsg83a6428(int p0, int p1, int p2);
    void *operator new(unsigned size) throw();
    char m_raw[20];
};

class CSGBrowserImpl {
public:
    void f0839d1f0(const int &a) __asm__("FUN_0839d1f0");
    void f0839d148(const int &a) __asm__("FUN_0839d148");
    void f0839c4e0(BrowserEvt *ev) __asm__("FUN_0839c4e0");
    void f0839d2c8(const int &a) __asm__("FUN_0839d2c8");
    void f0839d3a0(const int &a) __asm__("FUN_0839d3a0");
    void f0839cf8c(const int &a) __asm__("FUN_0839cf8c");
    void f0839d064(const int &a) __asm__("FUN_0839d064");
    void f0839d478(const int &a, const int &b, const int &c) __asm__("FUN_0839d478");
    void f0839d560(const int &a, const CHBString &b) __asm__("FUN_0839d560");
    void f0839d640(const int &a) __asm__("FUN_0839d640");
    void f0839cdcc(const int &a, const int &b) __asm__("FUN_0839cdcc");
    void f0839ceac(const int &a, const int &b) __asm__("FUN_0839ceac");
    void f0839c8c0(const int &a, const int &b, const int &c) __asm__("FUN_0839c8c0");
    void f0839cba4(const int &a, const int &b, const int &c) __asm__("FUN_0839cba4");
    void f0839bbd0() __asm__("FUN_0839bbd0");
    void f0839bc54() __asm__("FUN_0839bc54");
    void f0839bcd8() __asm__("FUN_0839bcd8");
    void f0839be0c() __asm__("FUN_0839be0c");
    void f0839b80c() __asm__("FUN_0839b80c");
    void f0839be90(const CHBString & a, const CHBString & b) __asm__("FUN_0839be90");
    void f0839c008(const CHBString & a, const int &b) __asm__("FUN_0839c008");
    void f0839bd5c(const CHBString & a, const CHBString & b, const CHBString & c) __asm__("FUN_0839bd5c");
    void f0839c9b4(const int &a) __asm__("FUN_0839c9b4");
    void f0839ca98(const int &a, const int &b, const int &c) __asm__("FUN_0839ca98");
    void f0839dcf0(const int &a, const int &b, const int &c) __asm__("FUN_0839dcf0");
    void f0839d984(const int &a, const int &b, const int &c) __asm__("FUN_0839d984");
    void f0839ddfc(const int &a, const int &b, const int &c) __asm__("FUN_0839ddfc");
    void f0839df24(const int &a) __asm__("FUN_0839df24");
    void f0839e028(const int &a) __asm__("FUN_0839e028");
    void f0839d758(const int &a, const int &b, const int &c) __asm__("FUN_0839d758");
    void f0839d870(const int &a, const int &b, const int &c) __asm__("FUN_0839d870");
    void f0839da94(const int &a, const int &b, const int &c) __asm__("FUN_0839da94");
    void f0839b760(const int &a, const int &b) __asm__("FUN_0839b760");
    void f0839b418() __asm__("FUN_0839b418");
    void f0839b6ac(BrowserEvt *a) __asm__("FUN_0839b6ac");
    void f0839916c(BrowserEvt2 *ev) __asm__("FUN_0839916c");
    void f08399380(BrowserEvt2 *ev) __asm__("FUN_08399380");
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
    virtual void vf51(const int &v) = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58(const int &v) = 0;
    virtual void vf59() = 0;
    virtual void vf60(const int &v) = 0;

private:
    char m_pad4[968];
    char m_3cc[1];
    char m_pad3cd[7];
    char m_3d4[1];
    char m_pad3d5[15];
    char m_3e4[1];
    char m_pad3e5[3];
    CHBString m_3e8;
    char m_pad3ec[72];
    char m_434[1];
    char m_pad435[3];
    char m_438[1];
};

void CSGBrowserImpl::f0839c4e0(BrowserEvt *ev)
{
    {
        CHBTrace trace(&traceInfo9cd97a8);
        trace.info(text94e8f68);
    }
    int v = browserConv83a470c(&ev->m_20);
    browserCall83aa55c(browserSub(m_3e4), &v);
    vf58(v);
}

void CSGBrowserImpl::f0839d148(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e92cc, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        browserCall83aa2b8(browserSub(m_3e4), &a);
    } else {
        hbAssertFailed(670, sourceFile);
        trace.warning(text94e92ec, a);
    }
}

void CSGBrowserImpl::f0839d1f0(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9318, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 7, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(651, sourceFile);
        trace.warning(text94e9334, a);
    }
}

void CSGBrowserImpl::f0839d2c8(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9360, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 9, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(631, sourceFile);
        trace.warning(text94e937c, a);
    }
}

void CSGBrowserImpl::f0839d3a0(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e93a8, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 4, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(506, sourceFile);
        trace.warning(text94e93bc, a);
    }
}

void CSGBrowserImpl::f0839cf8c(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9248, a);
    if (browserCheck83aa4e0(browserSub(m_3e4), a)) {
        BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 2, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(710, sourceFile);
        trace.warning(text94e9264, a);
    }
}

void CSGBrowserImpl::f0839d064(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e928c, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 1, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(688, sourceFile);
        trace.warning(text94e92a8, a);
        vf50();
    }
}

void CSGBrowserImpl::f0839d478(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd9790);
    trace.info(text94e93e4, a, b, c);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a66d8 *msg = new BrowserMsg83a66d8(11, 1);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(395, sourceFile);
        trace.warning(text94e9410, a);
    }
}

void CSGBrowserImpl::f0839d560(const int &a, const CHBString &b)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9434, a, b.c_str());
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6a0c *msg = new BrowserMsg83a6a0c(10, b, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(306, sourceFile);
        trace.warning(text94e9454, a);
    }
}

void CSGBrowserImpl::f0839d640(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9478, a, m_3e8.c_str());
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6a0c *msg = new BrowserMsg83a6a0c(10, m_3e8, a);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(285, sourceFile);
        trace.warning(text94e949c, a);
    }
}

void CSGBrowserImpl::f0839cdcc(const int &a, const int &b)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e91bc, a, b);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a73b4 *msg = new BrowserMsg83a73b4(27, a, b);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(819, sourceFile);
        trace.warning(text94e91e0, a);
    }
}

void CSGBrowserImpl::f0839ceac(const int &a, const int &b)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9204, a, b);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a73b4 *msg = new BrowserMsg83a73b4(27, a, -b);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(798, sourceFile);
        trace.warning(text94e9224, a);
    }
}

void CSGBrowserImpl::f0839c8c0(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9018, a, b, c);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a7434 *msg = new BrowserMsg83a7434(28, a, b, c);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(1116, sourceFile);
        trace.warning(text94e9048, a);
    }
}

void CSGBrowserImpl::f0839cba4(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9108, a, b, c);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a6fd0 *msg = new BrowserMsg83a6fd0(17, a, b, c);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(1023, sourceFile);
        trace.warning(text94e9138, a);
    }
}

void CSGBrowserImpl::f0839bbd0()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8e0c);
    BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 8, 0);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839bc54()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8e20);
    BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 6, 0);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839bcd8()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8e30);
    BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 10, 0);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839be0c()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8e78);
    BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 3, 0);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839b80c()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8c10);
    BrowserMsg83a62e4 *msg = new BrowserMsg83a62e4(24);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839be90(const CHBString & a, const CHBString & b)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8e8c, a.c_str(), b.c_str());
    BrowserMsg83a777c *msg = new BrowserMsg83a777c(18, a, b);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839c008(const CHBString & a, const int &b)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8f38, a.c_str(), b);
    BrowserMsg83a764c *msg = new BrowserMsg83a764c(16, a, b);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839bd5c(const CHBString & a, const CHBString & b, const CHBString & c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8e48, a.c_str(), b.c_str(), c.c_str());
    BrowserMsg83a7570 *msg = new BrowserMsg83a7570(19, a, b, c);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839c9b4(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9074, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a625c *msg = new BrowserMsg83a625c(26, 0, 1, a, 1);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(1096, sourceFile);
        trace.warning(text94e9090, a);
    }
}

void CSGBrowserImpl::f0839ca98(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e90b8, a, b, (c ? text94e8a24 : text94e8a2c));
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        BrowserMsg83a625c *msg = new BrowserMsg83a625c(26, b, 0, a, c);
        browserQueue(m_3cc)->post(0, msg);
    } else {
        hbAssertFailed(1078, sourceFile);
        trace.warning(text94e90e4, a);
    }
}

void CSGBrowserImpl::f0839dcf0(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9684, a, b, c);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        if (browserCall83a7988(browserSub438(m_438), a, b, c) == 1) {
            BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 12, 0);
            browserQueue(m_3cc)->post(0, msg);
        }
    } else {
        hbAssertFailed(586, sourceFile);
        trace.warning(text94e96ac, a);
    }
}

void CSGBrowserImpl::f0839d984(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9580, a, b, c);
    if (!browserCheck83aa308(browserSub(m_3e4), a)) {
        hbAssertFailed(375, sourceFile);
        goto warn;
    }
    if (browserCall83a7c9c(browserSub434(m_434), a, b, c) == 1) {
        BrowserMsg83a66d8 *msg = new BrowserMsg83a66d8(11, 4);
        browserQueue(m_3cc)->post(0, msg);
        goto done;
    }
    warn:
    trace.warning(text94e95ac, a);
    done:;
}

void CSGBrowserImpl::f0839ddfc(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e96d0, a, b, c);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        if (browserCall83a7a08(browserSub438(m_438), a, b, c) == 1) {
            trace.info(text94e9700, a, b, c);
            BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 11, 0);
            browserQueue(m_3cc)->post(0, msg);
        }
    } else {
        hbAssertFailed(561, sourceFile);
        trace.warning(text94e9734, a);
    }
}

void CSGBrowserImpl::f0839df24(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9758, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        if (browserCall83a7ad0(browserSub438(m_438), a) == 1) {
            trace.info(text94e9774, a);
            BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 13, 0);
            browserQueue(m_3cc)->post(0, msg);
        }
    } else {
        hbAssertFailed(481, sourceFile);
        trace.warning(text94e93bc, a);
    }
}

void CSGBrowserImpl::f0839e028(const int &a)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e9798, a);
    if (browserCheck83aa308(browserSub(m_3e4), a)) {
        if (browserCall83a7ae8(browserSub438(m_438), a) == 1) {
            trace.info(text94e97b0, a);
            BrowserMsg83a6750 *msg = new BrowserMsg83a6750(2, 13, 0);
            browserQueue(m_3cc)->post(0, msg);
        }
    } else {
        hbAssertFailed(456, sourceFile);
        trace.warning(text94e97d4, a);
    }
}

void CSGBrowserImpl::f0839d758(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e94c4, a, b, c);
    if (!browserCheck83aa308(browserSub(m_3e4), a)) {
        hbAssertFailed(435, sourceFile);
        goto tail;
    }
    if (browserCall83a7cc4(browserSub434(m_434), a, b, c) == 1) {
        BrowserMsg83a66d8 *msg = new BrowserMsg83a66d8(11, 3);
        browserQueue(m_3cc)->post(0, msg);
        goto done;
    }
    tail:
    trace.info(text94e94ec, a, b, c);
    done:;
}

void CSGBrowserImpl::f0839d870(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd9790);
    if (!browserCheck83aa308(browserSub(m_3e4), a)) {
        hbAssertFailed(414, sourceFile);
        goto tail;
    }
    if (browserCall83a7c74(browserSub434(m_434), a, b, c) == 1) {
        trace.info(text94e951c, a, b, c);
        BrowserMsg83a66d8 *msg = new BrowserMsg83a66d8(11, 2);
        browserQueue(m_3cc)->post(0, msg);
        goto done;
    }
    tail:
    trace.info(text94e9550, a, b, c);
    done:;
}

void CSGBrowserImpl::f0839da94(const int &a, const int &b, const int &c)
{
    CHBTrace trace(&traceInfo9cd9790);
    if (browserCall83a7c4c(browserSub434(m_434), a, b, c) == 1) {
        trace.info(text94e95d0, a, b, c);
        BrowserMsg83a66d8 *msg = new BrowserMsg83a66d8(11, 5);
        browserQueue(m_3cc)->post(0, msg);
        goto done;
    }
    tail:
    trace.info(text94e9608, a, b, c);
    done:;
}

void CSGBrowserImpl::f0839b760(const int &a, const int &b)
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.info(text94e8bdc, (a == 0 ? text94e8bd4 : text94e8bd8), (b == 0 ? text94e8bd4 : text94e8bd8));
    BrowserMsg83a612c *msg = new BrowserMsg83a612c(31, a, b);
    browserQueue(m_3cc)->post(0, msg);
}

void CSGBrowserImpl::f0839b418()
{
    CHBTrace trace(&traceInfo9cd979c);
    trace.info(text94e8aa8);
    if (!browserQueue(m_3cc))
        hbAssertFailed(1701, sourceFile);
    if (!browserQueue(m_3cc)->busy()) {
        trace.info(text94e8ac8);
        BrowserMsg83a6428 *msg = new BrowserMsg83a6428(15, 0, 1);
        browserQueue(m_3cc)->post(0, msg);
    } else
        trace.info(text94e8b00);
}

void CSGBrowserImpl::f0839b6ac(BrowserEvt *a)
{
    CHBTrace trace(&traceInfo9cd9784);
    if (browserCompare(a->m_20, m_3d4)) {
        trace.info(text94e8bb0);
        if (!browserQueue(m_3cc)->busy()) {
            BrowserMsg83a6428 *msg = new BrowserMsg83a6428(15, 0, 1);
            browserQueue(m_3cc)->post(0, msg);
        }
    }
}

void CSGBrowserImpl::f0839916c(BrowserEvt2 *ev)
{
    {
        CHBTrace trace(&traceInfo9cd97a8);
        trace.info(text94e89e8);
    }
    int v = browserConv(&ev->m_20);
    vf51(v);
}

void CSGBrowserImpl::f08399380(BrowserEvt2 *ev)
{
    {
        CHBTrace trace(&traceInfo9cd97a8);
        trace.info(text94e8a34, ev->m_20 ? text94e8a24 : text94e8a2c);
    }
    vf60(ev->m_20);
}
