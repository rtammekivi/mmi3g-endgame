/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CHBListIcEC1Ev=0x0835cd10 _ZN7CHBListIcED1Ev=0x0835cd58 atexit=0x0804bfac __tcf_0=0x0893d028 _ZZN29CEngineeringAccessPresCtrlTmc17requestReadBufferERKxE6buffer=0x09d049d0 _ZGVZN29CEngineeringAccessPresCtrlTmc17requestReadBufferERKxE6buffer=0x09d049c8 _ZZN29CEngineeringAccessPresCtrlTmc17requestReadBufferERKxE4text=0x09d049e0 _ZGVZN29CEngineeringAccessPresCtrlTmc17requestReadBufferERKxE4text=0x09d049c0 __tcf_1=0x0893cf5c */
#include "CEngineeringAccessPresCtrlTmc.h"

extern const CHBTraceInfo traceRequestReadBuffer __asm__("d_09d0499c");
extern const char sRequestReadBufferKey[] __asm__("s_096dd404");
extern const char sText[] __asm__("s_096dd424");
extern const char sFormat[] __asm__("s_096dd428");
extern const char sFormat2[] __asm__("s_096dd42c");
extern const char sRequestReadBuffer[] __asm__("s_096dd434");

extern const char *sTmcClassName __asm__("d_09a503b0");
extern const char *sUnhandledKey __asm__("d_09a503ac");

void CEngineeringAccessPresCtrlTmc::requestReadBuffer(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadBuffer);
    trace.info(sRequestReadBufferKey, sTmcClassName, key);
    static CHBList<char> buffer;
    static CHBString text;
    hbBufferResize(&buffer, 0, 0);
    text.truncate(0);
    m_status = ENG_OK;
    if (mSNCTMCTunerProxyPtr) {
        switch (key) {
        case 0x80009: {
            CHBString byteText;
            CHBString blankText(sText);
            CHBList<CTmcTunerStation> &stations = mSNCTMCTunerProxyPtr->getStations(m_60);
            for (int i = 0; i < stations.count(); ++i) {
                CTmcTunerStation &station = stations[i];
                const CHBByteBuffer &bytes = station.m_data;
                const unsigned char *data = bytes.data();
                hbBufferAppend(&buffer, station.m_name);
                text.format(sFormat, station.m_identification);
                hbBufferAppend(&buffer, text);
                text.truncate(0);
                for (unsigned k = 0; k < bytes.count(); ++k) {
                    if (data[k] != ' ') {
                        byteText.format(sFormat2, data[k]);
                        text.append(byteText);
                    } else {
                        text.append(blankText);
                    }
                }
                if (bytes.count() != 0)
                    text.truncate(text.length() - 1);
                hbBufferAppend(&buffer, text);
            }
            hbBufferTerminate(&buffer);
            break;
        }
        default:
            trace.warning(sRequestReadBuffer, sTmcClassName, sUnhandledKey);
            m_status = ENG_INVALID_KEY;
            break;
        }
    } else {
        m_status = 6;
    }
    m_listener->responseReadBuffer(1, key, buffer, m_status);
}
