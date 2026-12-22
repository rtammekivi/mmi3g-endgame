/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceVisibleSystemLanguages __asm__("d_09d02e88");
extern const char textNoPersistence[] __asm__("s_096b1200");

void CPersistencePresCtrl::getVisibleSystemLanguages()
{
    CHBTrace trace(&traceVisibleSystemLanguages);
    m_languagesRequested = 1;
    m_persistence = CSPHPersistenceClientBaseBroker::attach(controllerName);
    if (m_persistence == 0) {
        trace.error(textNoPersistence);
    } else {
        m_persistence->request(0x80000003, this);
        m_persistence->request(0x80000001, this);
    }
    if (m_persistence == 0)
        hbAssertFailed(526, sourceFile);
    m_persistence->requestReadBuffer(3, 0x14002b);
}

void CPersistencePresCtrl::requestStoreDB()
{
    int result = 0;
    database()->requestStoreDB(1);
    responseStoreDB(result);
}
