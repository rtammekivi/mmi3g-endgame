/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZGVZN25CIOCPresCtrlBootloaderIOC15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d03fdc _ZZN25CIOCPresCtrlBootloaderIOC15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d03fe4 __tcf_0=0x0891b540 .text.FUN_0891b540=0x0891b540 atexit=0x0804bfac */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d03f40");
extern const char textInvalid[] __asm__("s_096cb320");
extern const char textVector[] __asm__("s_096cb624");
extern const char textVectorData[] __asm__("s_096cb64c");
extern const char textTable[] __asm__("s_096cb664");
extern const char textTableData[] __asm__("s_096cb68c");
extern const char textEngineering[] __asm__("s_096cb6a0");
extern const char textSeparator[] __asm__("s_096cb6cc");
extern const char textVersion[] __asm__("s_096cb6d0");
extern const char textNone[] __asm__("s_096cb6e0");

void CIOCPresCtrlBootloaderIOC::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    static CPersistenceData data;
    data.resize(0, 0);
    CHBString text(textInvalid);
    char buffer[12];
    if (error == 0) {
        if (m_requests.vector()) {
            trace.info(textVector);
            data.append(m_device->access()->first().value());
            data.append(m_device->access()->third().value());
            if (trace.isEnabled(64))
                trace.debug(textVectorData, m_device->access()->first().value(), m_device->access()->third().value());
            m_stub->responseReadBuffer(3, 17, data, 0);
        }
        if (m_requests.table()) {
            trace.info(textTable);
            data.resize(0, 0);
            data.appendByte(m_device->access()->first().value());
            data.appendByte(m_device->access()->third().value());
            if (trace.isEnabled(64))
                trace.debug(textTableData, m_device->access()->first().value(), m_device->access()->third().value());
            data.terminate();
            m_stub->responseReadBuffer(3, 2, data, 0);
        }
        if (m_requests.text()) {
            trace.info(textEngineering);
            text.truncate(0);
            text.append(formatNumber(m_device->access()->first().value(), buffer, 10));
            text.append(textSeparator);
            text.append(formatNumber(m_device->access()->third().value(), buffer, 10));
            if (trace.isEnabled(64))
                trace.debug(textVersion, text.text());
            m_stub->responseReadString(3, 2, text, 0);
        }
    } else {
        if (m_requests.vector()) {
            trace.info(textVector);
            data.append(0xff);
            data.append(0xff);
            m_stub->responseReadBuffer(3, 17, data, error);
        }
        if (m_requests.table()) {
            trace.info(textTable);
            data.resize(0, 0);
            data.appendByte(0xff);
            data.appendByte(0xff);
            data.terminate();
            m_stub->responseReadBuffer(3, 2, data, error);
        }
        if (m_requests.text()) {
            trace.info(textEngineering);
            m_stub->responseReadString(3, 2, textNone, error);
        }
    }
    m_requests.clear();
}
