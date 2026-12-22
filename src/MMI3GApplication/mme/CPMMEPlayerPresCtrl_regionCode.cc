/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSPHPersistenceClientBase.h"
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo traceSetRegionCode __asm__("d_09cf8480");
extern const CHBTraceInfo traceReadInt __asm__("d_09cf8468");
extern const CHBTraceInfo traceReadBuffer __asm__("d_09cf8378");
extern const char sSetRegionCode[] __asm__("s_095ec6a8");
extern const char sInitialize[] __asm__("s_095ec6d4");
extern const char sInvalidReceived[] __asm__("s_095ec6f8");
extern const char sInvalidRequested[] __asm__("s_095ec740");
extern const char sStoring[] __asm__("s_095ec770");
extern const char sValid[] __asm__("s_095ec7a8");
extern const char sInvalid[] __asm__("s_095ec7b0");
extern const char sTemporarily[] __asm__("s_095ec7b8");
extern const char sLimitReached[] __asm__("s_095ec7fc");
extern const char sIntNameSpace[] __asm__("s_095ec830");
extern const char sIntKey[] __asm__("s_095ec870");
extern const char sIntFailed[] __asm__("s_095ec8bc");
extern const char sOutOfRange[] __asm__("s_095ec900");
extern const char sCounterRestored[] __asm__("s_095ec93c");
extern const char sDenotify[] __asm__("s_095ec970");
extern const char sBufferNameSpace[] __asm__("s_095ee0b8");
extern const char sBufferKey[] __asm__("s_095ee0f8");
extern const char sBufferFailed[] __asm__("s_095ee138");
extern const char sVariantFound[] __asm__("s_095ee17c");

enum { REGION_CODE_MAX = 8, REGION_CODE_DEFAULT = 2, REGION_COUNTER_MAX = 6 };
enum { NAMESPACE_SIS = 0, NAMESPACE_IOC = 3 };
enum { KEY_REGION_CODE = 0x20241, KEY_REGION_CODE_COUNTER = 0x2034e, KEY_VERSION_MAIN_UNIT_VECTOR = 18 };
enum { NOTIFY_INT = 0x80000001, NOTIFY_BUFFER = 0x80000003 };

void CPMMEPlayerPresCtrl::setRegionCode(const unsigned char &region, const int &permanent, const int &initialize)
{
    CHBTrace trace(&traceSetRegionCode);
    trace.info(sSetRegionCode);
    unsigned code = region;
    if (initialize) {
        trace.info(sInitialize, code);
        if (code > REGION_CODE_MAX) {
            trace.error(sInvalidReceived, code);
            code = REGION_CODE_DEFAULT;
            m_30c.post(NAMESPACE_SIS, KEY_REGION_CODE, 0, code);
        }
        m_driveRegion->setMask(code ? 1 << (code - 1) : 0);
        return;
    }
    if (code > REGION_CODE_MAX) {
        trace.error(sInvalidRequested, code);
        return;
    }
    if (m_32c.m_6c) {
        m_driveRegion->setMask(code ? 1 << (code - 1) : 0);
        if (m_regionCode == -1 || code != m_regionCode) {
            if (permanent) {
                if (!initialize)
                    listener()->l4(listener()->limit() - 1);
                if (trace.isEnabled(64))
                    trace.debug(sStoring, code, m_32c.m_6c);
                m_30c.post(NAMESPACE_SIS, KEY_REGION_CODE, 0, code);
                m_30c.post(NAMESPACE_SIS, KEY_REGION_CODE_COUNTER, 0, m_32c.m_6c);
                m_regionCode = code;
            } else if (trace.isEnabled(64)) {
                trace.debug(sTemporarily, code, listener()->limit(), listener()->m_limitState == 2 ? sValid : sInvalid);
            }
        }
    } else {
        trace.error(sLimitReached);
    }
}

void CPMMEPlayerPresCtrl::responseReadInt(int nameSpace, long long key, int value, const int &error)
{
    CHBTrace trace(&traceReadInt);
    if (nameSpace != NAMESPACE_SIS) {
        trace.info(sIntNameSpace, NAMESPACE_SIS, nameSpace);
        return;
    }
    bool unknown = key != KEY_REGION_CODE && key != KEY_REGION_CODE_COUNTER;
    if (unknown) {
        trace.info(sIntKey);
        return;
    }
    if (error) {
        trace.info(sIntFailed, (unsigned char)error);
        return;
    }
    switch (key) {
    case KEY_REGION_CODE:
        m_regionCode = value;
        setRegionCode(value, 0, 1);
        break;
    case KEY_REGION_CODE_COUNTER: {
        unsigned char counter = value;
        if (counter > REGION_COUNTER_MAX) {
            trace.info(sOutOfRange);
            resetRegionCounter(1);
        } else {
            trace.info(sCounterRestored, counter);
            listener()->l4(counter);
        }
        break;
    }
    default:
        trace.info(sIntKey);
        break;
    }
    if (key == KEY_REGION_CODE_COUNTER) {
        trace.info(sDenotify);
        m_30c.request(NOTIFY_INT, 0);
    }
}

void CPMMEPlayerPresCtrl::responseReadBuffer(int nameSpace, long long key, const CSPHPersistenceData &data, const int &error)
{
    CHBTrace trace(&traceReadBuffer);
    if (nameSpace != NAMESPACE_IOC) {
        trace.info(sBufferNameSpace, NAMESPACE_IOC, nameSpace);
        return;
    }
    if (key != KEY_VERSION_MAIN_UNIT_VECTOR) {
        trace.info(sBufferKey);
        return;
    }
    if (error) {
        trace.error(sBufferFailed, (unsigned char)error);
        return;
    }
    if (data.count() > 0) {
        m_mainUnitVariant = ((data[1] << 8) & 0xff00) | (data[2] & 0xff);
        trace.info(sVariantFound, m_mainUnitVariant);
        m_30c.request(NOTIFY_BUFFER, 0);
        s121(1);
    }
}
