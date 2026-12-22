/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

class CDiagPersistenceStub {
public:
    virtual ~CDiagPersistenceStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void responseStorePersistency(const CHBString &client);
    virtual void responseReleasePersistency(const CHBString &client);

private:
    int m_4[44];
};

class CPDiagHddBase {
public:
    virtual ~CPDiagHddBase();

private:
    int m_4[73];
};

class CPDiagHdd : public CPDiagHddBase, public CDiagPersistenceStub {
public:
    void handlePersistenceDone(int count) __asm__("FUN_085e38b4");

private:
    int m_pendingCount;
};

extern const CHBTraceInfo tracePersistenceDone __asm__("d_09ce1e70");
extern const char sClient[] __asm__("s_095941a0");
extern const char sResponse[] __asm__("s_09594170");
extern const char sCount[] __asm__("s_095941a8");

void CPDiagHdd::handlePersistenceDone(int count)
{
    CHBTrace trace(&tracePersistenceDone);
    m_pendingCount -= count;
    if (m_pendingCount == 0) {
        trace.info(sResponse);
        responseReleasePersistency(CHBString(sClient));
        responseStorePersistency(CHBString(sClient));
    } else {
        trace.info(sCount, m_pendingCount);
    }
}
