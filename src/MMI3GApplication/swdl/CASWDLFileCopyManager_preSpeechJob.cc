/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-gcse */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"
#include "CASWDLFileCopyEvent.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sEmpty[] __asm__("s_095b0a00");
extern const char sSssRecog[] __asm__("s_095b0c50");
extern const char sDevLoRecog0[] __asm__("s_095b1548");
extern const char sTmpLoRecogPID[] __asm__("s_095b1558");
extern const char sSssTts[] __asm__("s_095b0c78");
extern const char sDevLoTts0[] __asm__("s_095b156c");
extern const char sTmpLoTtsPID[] __asm__("s_095b157c");
extern const char sPreSpeechJobCallUmountF[] __asm__("s_095b158c");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sPreSpeechJobUmountFailed[] __asm__("s_095b15ac");

int unmountDevice(const char *device, int flags) __asm__("FUN_0804c070");

int CASWDLFileCopyManager::preSpeechJob(const CASWDLFileCopyInfoVector &infos)
{
    CHBTrace trace(&traceFileCopyManager);
    CHBString loopDevice;
    CHBString pidFile;
    for (int i = 0; i < infos.count(); i++) {
        loopDevice = sEmpty;
        const CASWDLFileCopyInfo &info = infos[i];
        if (info.m_device == CHBString(sSssRecog)) {
            loopDevice = sDevLoRecog0;
            pidFile = sTmpLoRecogPID;
        } else if (info.m_device == CHBString(sSssTts)) {
            loopDevice = sDevLoTts0;
            pidFile = sTmpLoTtsPID;
        }
        if (loopDevice.length() != 0) {
            if (trace.isEnabled(64))
                trace.debug(sPreSpeechJobCallUmountF, loopDevice.c_str());
            if (unmountDevice(loopDevice.c_str(), 0x4000) == -1) {
                hbAssertFailed(2643, sSourceFile);
                trace.error(sPreSpeechJobUmountFailed, loopDevice.c_str());
                int isReported = 0;
                if (isReported)
                    CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Error).event()->send();
            }
            if (!stopLoopback(pidFile))
                hbAssertFailed(2659, sSourceFile);
        }
    }
    return 1;
}
