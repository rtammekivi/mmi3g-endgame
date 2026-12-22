/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN24CSPSwdlDevCtrlClientBaseC2EPv=0x086c070c _ZN24CSPSwdlDevCtrlClientBaseD2Ev=0x086c0778 _ZN24CSPSwdlDevCtrlClientBaseD1Ev=0x086c07f8 _ZN24CSPSwdlDevCtrlClientBaseD0Ev=0x086c0878 _ZThn16_N24CSPSwdlDevCtrlClientBaseD1Ev=0x086c07ec _ZThn16_N24CSPSwdlDevCtrlClientBaseD0Ev=0x086c086c _ZThn16_N24CSPSwdlDevCtrlClientBase7notify1Ev=0x086c0cd4 _ZThn16_N24CSPSwdlDevCtrlClientBase7notify2Ev=0x086c0cf0 _ZTV24CSPSwdlDevCtrlClientBase=0x095c6ae4 _ZN18CHBClient_086c3d20C2Ev=0x086c3d20 _ZN18CHBClient_086c3d20D2Ev=0x086c3d44 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSwdlDevCtrlClientBase.h"

extern const char sourceFile[] __asm__("s_095c6bd0");

CSPSwdlDevCtrlClientBase::CSPSwdlDevCtrlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPSwdlDevCtrlProxy::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSwdlDevCtrlClientBase::~CSPSwdlDevCtrlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPSwdlDevCtrlClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

void CSPSwdlDevCtrlClientBase::onState(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onMode(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onSource(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onProgress(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onDevices(const CSwdlNumberList &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onModules(const CSwdlNumberList &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onStep(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onError(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onMedia(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResult(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onPhase(const int &, const int &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest5Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest6Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest7Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest4Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse0(const CSwdlNumberList &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest0Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse1(const CSwdlNumberList &, const CSwdlByteList &, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest1Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse2(int, unsigned char, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest2Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse3(const CSwdlVersionList &, unsigned char, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest3Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse4(const CSwdlNumberList &, unsigned char, unsigned char) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest8Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse5(int) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest9Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse6(unsigned short) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest10Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse7(const CHBString &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest11Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse8(int) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest15Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse9(unsigned short) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest12Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest13Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest14Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest16Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest17Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest18Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse10(const CHBString &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest19Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onResponse11(const int &, const int &, const CSwdlNumberList &, const CSwdlVersionList &, const CSwdlVersionList &) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest20Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onRequest21Failed() { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::onUnhandled(unsigned) { hbNotSupported(); }
void CSPSwdlDevCtrlClientBase::notify1() {}
void CSPSwdlDevCtrlClientBase::notify2() {}
