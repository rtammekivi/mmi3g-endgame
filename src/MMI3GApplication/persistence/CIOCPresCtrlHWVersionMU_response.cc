/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 _ZGVZN23CIOCPresCtrlHWVersionMU15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d04120 _ZZN23CIOCPresCtrlHWVersionMU15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d04128 __tcf_0=0x0891d354 .text.FUN_0891d354=0x0891d354 atexit=0x0804bfac */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d04084");
extern const char textOk[] __asm__("s_096ccb2c");
extern const char textVector[] __asm__("s_096ccb30");
extern const char textVersion[] __asm__("s_096ccb4c");
extern const char textTable[] __asm__("s_096ccb64");
extern const char textNumber[] __asm__("s_096ccb80");
extern const char textFailed[] __asm__("s_096ccb84");
extern const char textError[] __asm__("s_096ccb8c");

void CIOCPresCtrlHWVersionMU::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    static CPersistenceData data;
    data.resize(0, 0);
    if (error == 0) {
        trace.info(textOk);
        if (m_requests.vector()) {
            trace.info(textVector);
            data.append(m_device->access()->number().value());
            unsigned short variant = m_device->access()->variant().value();
            if (trace.isEnabled(64))
                trace.debug(textVersion, m_device->access()->number().value(), variant);
            data.append(variant >> 8);
            data.append(variant);
            m_stub->responseReadBuffer(3, 18, data, 0);
        }
        if (m_requests.table()) {
            trace.info(textTable);
            data.resize(0, 0);
            CHBString text;
            text.format(textNumber, m_device->access()->number().value());
            data.appendString(text);
            data.appendNumber(m_device->access()->variant().value());
            if (trace.isEnabled(64))
                trace.debug(textVersion, m_device->access()->number().value(), m_device->access()->variant().value());
            data.terminate();
            m_stub->responseReadBuffer(3, 3, data, 0);
        }
    } else {
        trace.info(textFailed);
        if (m_requests.vector()) {
            trace.info(textVector);
            data.append(0xff);
            data.append(0xff);
            data.append(0xff);
            m_stub->responseReadBuffer(3, 18, data, error);
        }
        if (m_requests.table()) {
            trace.info(textTable);
            data.resize(0, 0);
            data.appendText(textError);
            data.appendNumber(0xffff);
            data.terminate();
            m_stub->responseReadBuffer(3, 3, data, error);
        }
    }
    m_requests.clear();
}
