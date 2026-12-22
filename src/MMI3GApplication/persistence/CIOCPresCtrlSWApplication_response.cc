/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZGVZN25CIOCPresCtrlSWApplication15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d03f28 _ZZN25CIOCPresCtrlSWApplication15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d03f30 __tcf_0=0x0891a130 .text.FUN_0891a130=0x0891a130 atexit=0x0804bfac */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d03e8c");
extern const char textInvalid[] __asm__("s_096ca9f0");
extern const char textVector[] __asm__("s_096caa00");
extern const char textTable[] __asm__("s_096caa28");
extern const char textEngineering[] __asm__("s_096caa50");
extern const char textMajor[] __asm__("s_096caa7c");
extern const char textMinor[] __asm__("s_096caa84");
extern const char textDay[] __asm__("s_096caa8c");
extern const char textMonth[] __asm__("s_096caa94");
extern const char textYear[] __asm__("s_096caa9c");
extern const char textVersion[] __asm__("s_096caaa4");
extern const char textNone[] __asm__("s_096ca810");

void CIOCPresCtrlSWApplication::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    static CPersistenceData data;
    data.resize(0, 0);
    CHBString text(textInvalid);
    char buffer[12];
    if (error == 0) {
        if (m_requests.vector()) {
            trace.info(textVector);
            data.append(m_device->access()->major().value());
            data.append(m_device->access()->minor().value());
            data.append(m_device->access()->day().value());
            data.append(m_device->access()->month().value());
            data.append(m_device->access()->year().value());
            m_stub->responseReadBuffer(3, 16, data, 0);
        }
        if (m_requests.table()) {
            trace.info(textTable);
            data.resize(0, 0);
            data.appendByte(m_device->access()->major().value());
            data.appendByte(m_device->access()->minor().value());
            data.appendByte(m_device->access()->day().value());
            data.appendByte(m_device->access()->month().value());
            data.appendByte(m_device->access()->year().value());
            data.terminate();
            m_stub->responseReadBuffer(3, 1, data, 0);
        }
        if (m_requests.text()) {
            trace.info(textEngineering);
            text.truncate(0);
            text.append(textMajor);
            text.append(formatNumber(m_device->access()->major().value(), buffer, 10));
            text.append(textMinor);
            text.append(formatNumber(m_device->access()->minor().value(), buffer, 10));
            text.append(textDay);
            text.append(formatNumber(m_device->access()->day().value(), buffer, 10));
            text.append(textMonth);
            text.append(formatNumber(m_device->access()->month().value(), buffer, 10));
            text.append(textYear);
            text.append(formatNumber(m_device->access()->year().value(), buffer, 10));
            trace.info(textVersion, text.text());
            m_stub->responseReadString(3, 1, text, 0);
        }
    } else {
        if (m_requests.vector()) {
            trace.info(textVector);
            data.append(0xff);
            data.append(0xff);
            data.append(0xff);
            data.append(0xff);
            data.append(0xff);
            m_stub->responseReadBuffer(3, 16, data, error);
        }
        if (m_requests.table()) {
            trace.info(textTable);
            data.resize(0, 0);
            data.appendByte(0xff);
            data.appendByte(0xff);
            data.appendByte(0xff);
            data.appendByte(0xff);
            data.appendByte(0xff);
            data.terminate();
            m_stub->responseReadBuffer(3, 1, data, error);
        }
        if (m_requests.text()) {
            trace.info(textEngineering);
            m_stub->responseReadString(3, 1, textNone, error);
        }
    }
    m_requests.clear();
}
