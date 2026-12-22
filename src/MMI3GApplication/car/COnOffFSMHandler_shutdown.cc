/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace4240 __asm__("d_09d02218");
extern const CHBTraceInfo trace1a98 __asm__("d_09d021f4");
extern const CHBTraceInfo trace3fdc __asm__("d_09d021ac");
extern const CHBTraceInfo trace3ddc __asm__("d_09d020a4");
extern const CHBTraceInfo trace4c64 __asm__("d_09d020e0");
extern const CHBTraceInfo traceFactoryPersistence __asm__("d_09d020bc");
extern const CHBTraceInfo trace1644 __asm__("d_09d02290");
extern const char sSpecialMode[] __asm__("s_096ac924");
extern const char sBoloNoPersistence[] __asm__("s_096ab6ec");
extern const char sNoPersistence2[] __asm__("s_096ab72c");
extern const char sFastResetNoPersistence[] __asm__("s_096ab79c");
extern const char sQCriticalNoPersistence[] __asm__("s_096ab7e0");
extern const char sCriticalVoltageNoPersistence[] __asm__("s_096ab820");
extern const char sRestartCancelShutdown[] __asm__("s_096ac8a4");
extern const char sAdjManager[] __asm__("s_096ab33c");
extern const char sNextStartToBios[] __asm__("s_096ab34c");

static inline int either(int a, int b) { return a | b; }

int open(const char *path, int flags) __asm__("FUN_0804cc5c");
int devctl(int fd, int dcmd, void *data, unsigned size, int *info) __asm__("FUN_0804acdc");
int close(int fd) __asm__("FUN_0804d12c");

void COnOffFSMHandler::prepareSpecialModeEvent(const int &nextMode, const int &resetMode)
{
    CHBTrace trace(&trace4240);
    trace.info(sSpecialMode, nextMode, resetMode);
    if (m_data.getShutdownInProgress()) {
        if (either(nextMode == 1, nextMode == 6))
            restartFromShutDown(5);
    }
    if (nextMode == 4 && m_data.getQCriticalIsPending())
        m_data.set118(16);
    else
        m_data.m_118 = nextMode;
    m_data.m_resetMode = resetMode;
}

int COnOffFSMHandler::persistenceAllowed()
{
    CHBTrace trace(&trace1a98);
    int allowed = 1;
    if (m_278) {
        trace.info(sBoloNoPersistence);
        allowed = 0;
    }
    const int &mode = m_data.get114();
    if (mode == 2) {
        trace.info(sNoPersistence2);
        allowed = 0;
    }
    if (mode == 4) {
        trace.info(sFastResetNoPersistence);
        allowed = 0;
    }
    if (!m_270 && m_data.getQCriticalIsPending()) {
        trace.info(sQCriticalNoPersistence);
        allowed = 0;
    }
    if (m_data.getCriticalVoltageOffIsPending() || m_data.getCriticalVoltageStandbyIsPending()) {
        trace.info(sCriticalVoltageNoPersistence);
        allowed = 0;
    }
    return allowed;
}

void COnOffFSMHandler::restartFromShutDown(const int &mode)
{
    CHBTrace trace(&trace3fdc);
    v10();
    switch (mode) {
    case 5:
        f3c5c(0);
        m_onOffDevCtrl->f870();
        m_onOffDevCtrl->stopTimer(0);
        m_data.setCurrentPersistencyStatus(0);
        m_persistencySys->reclaims(this, 1);
        m_persistence->requestWriteInt(4, 0x2003, 1);
        trace.info(sRestartCancelShutdown);
        m_owner->m_shutdown.requestCancelShutdown();
        break;
    case 7:
        m_onOffDevCtrl->f968();
        break;
    }
}

void COnOffFSMHandler::f3ddc()
{
    CHBTrace trace(&trace3ddc);
    f3c5c(0);
    m_onOffDevCtrl->f870();
    m_data.setCriticalShutdownInProgress(0);
    m_onOffDevCtrl->stopTimer(0);
    m_data.setCurrentPersistencyStatus(0);
    COnOffFSMHandler *self = this;
    setReclaims(self, 1);
}

void COnOffFSMHandler::writeDefaultPersistence()
{
    CHBTrace trace(&trace4c64);
    m_persistData[2] = 60;
    m_persistData[3] = 30;
    m_persistData[4] = 10;
    m_persistData[5] = 15;
    m_persistence->requestWriteData(3, 0x140021, m_persistData);
    m_persistence->requestWriteInt(4, 0x2001, 30);
    m_persistence->requestWriteInt(0, 0x2059d, 60);
    m_persistence->requestWriteInt(3, 0x130002, 2);
}

void COnOffFSMHandler::writeFactoryPersistence()
{
    CHBTrace trace(&traceFactoryPersistence);
    m_persistData[2] = 60;
    m_persistData[3] = 30;
    m_persistData[4] = 1;
    m_persistData[5] = 1;
    m_persistence->requestWriteData(3, 0x140021, m_persistData);
    m_persistence->requestWriteInt(4, 0x2001, 30);
    m_persistence->requestWriteInt(0, 0x2059d, 60);
    m_persistence->requestWriteInt(3, 0x130002, 1);
    m_persistence->requestWriteInt(0, 0x2044b, 0);
}

void COnOffFSMHandler::doBiosControl()
{
    CHBTrace trace(&trace1644);
    int bios = 0;
    int fd = open(sAdjManager, 2);
    if (fd != -1) {
        int data[2];
        data[1] = 0;
        data[0] = 0;
        if (devctl(fd, 0xc0080501, data, 8, 0) == 0) {
            close(fd);
            if (data[1] == 0) {
                trace.info(sNextStartToBios);
                bios = 1;
            }
        }
    }
    m_onOffDevCtrl->f908(bios);
}
