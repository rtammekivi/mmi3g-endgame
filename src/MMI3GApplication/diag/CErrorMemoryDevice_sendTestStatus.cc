/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CErrorMemoryDevice.h"

extern const CHBTraceInfo errorMemoryDeviceTrace __asm__("d_09d08a28");
extern const char sendingFailed[] __asm__("s_0971a544");
extern const char sendingPassed[] __asm__("s_0971a570");
extern const char failed[] __asm__("s_0971a59c");

void CErrorMemoryDevice::sendTestStatus(const int &dtc, const int &status, CMostPayload &environment)
{
    CHBTrace trace(&errorMemoryDeviceTrace);
    unsigned char errors = 0;
    CDtcStatusProperty *property = m_fblock->dtcStatus();
    if (!property->setDtc(dtc))
        errors++;
    switch (status) {
    case 1:
        trace.info(sendingFailed, dtc);
        if (!property->setPassed(0))
            errors++;
        if (!property->setEnvironmentSize(environment.size()))
            errors++;
        if (!property->setEnvironment(environment))
            errors++;
        break;
    case 0:
        trace.info(sendingPassed, dtc);
        if (!property->setPassed(1))
            errors++;
        if (!property->setEnvironmentSize(0))
            errors++;
        environment.clear();
        if (!property->setEnvironment(environment))
            errors++;
        break;
    default:
        errors++;
        break;
    }
    if (!property->send(0))
        errors++;
    if (errors) {
        trace.error(failed);
        notifyApplication(dtc, 4);
    }
}
