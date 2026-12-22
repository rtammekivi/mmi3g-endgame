/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CErrorEnvironmentC1Ev=0x08c7aa10 _ZN17CErrorEnvironmentD1Ev=0x08c7aa60 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const char sCPNavUpdateCtrlResponseReadBufferNameSpaceDSPHPersistenceSisKey0xX[] __asm__("s_0956fd68");
extern const char sCPNavUpdateCtrlResponseReadBufferRepeatRequestBecauseDeviceIsBusy[] __asm__("s_0956fde0");
extern const char sCPNavUpdateCtrlResponseReadBufferSetLanguageS[] __asm__("s_0956fe2c");
extern const char sCPNavUpdateCtrlResponseReadBufferFailed[] __asm__("s_0956fe64");

void CPNavUpdateCtrl::responseReadBuffer(int device, long long key, const CNavBuffer &data, const int &status)
{
    if (device == 0) {
        if (key == 0x2063a) {
            CHBTrace trace(&traceUpdate);
            char buffer[256];
            unsigned char length = 255;
            if (data.count() < length)
                length = data.count();
            unsigned char i;
            for (i = 0; i < length; i++)
                buffer[i] = data.at(i);
            buffer[i] = 0;
            CHBString text(buffer);
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlResponseReadBufferNameSpaceDSPHPersistenceSisKey0xX, device, (int)key, text.c_str(), status);
            if (status == 9) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadBufferRepeatRequestBecauseDeviceIsBusy);
                m_persistence.requestReadArray(0, 0x2063a);
            } else if (status == 0) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadBufferSetLanguageS, text.c_str());
                m_listener->setLanguage(text);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadBufferFailed);
            }
        }
    }
}
