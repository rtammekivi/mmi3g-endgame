/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CMostProperty.h"

extern const CHBTraceInfo errorMemoryDeviceTrace __asm__("d_09d08a28");
extern const char sendingFailed[] __asm__("s_0971a544");
extern const char sendingPassed[] __asm__("s_0971a570");
extern const char failed[] __asm__("s_0971a59c");

class CDtcStatusProperty {
public:
    int setDtc(unsigned short dtc) __asm__("FUN_089ba4b0");
    int setPassed(int passed) __asm__("FUN_089ba4fc");
    int setEnvironmentSize(unsigned char size) __asm__("FUN_089ba548");
    int setEnvironment(const CMostPayload &environment) __asm__("FUN_089ba594");
    int send(int operation) __asm__("FUN_08c5ae20");
};

class CErrorMemoryFblock {
public:
    CDtcStatusProperty *dtcStatus() __asm__("FUN_08754ecc");
};

class CErrorMemoryDevice {
public:
    void sendTestStatus(const int &dtc, const int &status, CMostPayload &environment) __asm__("FUN_089bac04");

private:
    void notifyApplication(const int &dtc, const int &result) __asm__("FUN_089baad8");

    char m_0[264];
    CErrorMemoryFblock *m_fblock;
};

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
