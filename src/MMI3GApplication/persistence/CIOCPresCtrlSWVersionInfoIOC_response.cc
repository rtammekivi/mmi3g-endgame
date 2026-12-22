/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZGVZN28CIOCPresCtrlSWVersionInfoIOC15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d036a0 _ZZN28CIOCPresCtrlSWVersionInfoIOC15processResponseEPK18CHBLogDevInfoEventiE4data=0x09d036a8 __tcf_0=0x08905044 .text.FUN_08905044=0x08905044 atexit=0x0804bfac */
#include "CIOCPresCtrlVersions.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d03604");
extern const char textError[] __asm__("s_096be838");

void CIOCPresCtrlSWVersionInfoIOC::processResponse(const CHBLogDevInfoEvent *, int error)
{
    CHBTrace trace(&traceResponse);
    static CPersistenceData data;
    data.resize(0, 0);
    if (error == 0) {
        data.appendString(m_device->access()->name().value());
        data.appendByte(m_device->access()->major().value());
        data.appendByte(m_device->access()->minor().value());
        data.appendByte(m_device->access()->patch().value());
        data.terminate();
        m_stub->responseReadBuffer(3, 34, data, 0);
    } else {
        data.appendText(textError);
        data.appendByte(0xff);
        data.appendByte(0xff);
        data.appendByte(0xff);
        data.terminate();
        m_stub->responseReadBuffer(3, 34, data, error);
    }
}
