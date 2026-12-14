/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSGServer __asm__("d_09cd9650");
extern const char msgSeparator[] __asm__("d_094e52f0");
extern const char msgEmpty[] __asm__("d_094e52f4");
extern const char msgNotAvailable[] __asm__("s_094e532c");
extern const char msgTrue[] __asm__("s_094e5374");
extern const char msgFalse[] __asm__("s_094e537c");
extern const char msgSetAmplifierAvailable[] __asm__("s_094e5384");

void reportMissingRegistration(const char *request) __asm__("FUN_083898a0");

class CGAudioManagementDevCtrl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void amplifierAvailable(int available);

    int checkAvailable(const char *request) __asm__("FUN_083898f8");
    void setAmplifierAvailable(int available) __asm__("FUN_08389988");

private:
    struct CAvailability {
        int m_value;
        int available() const { return m_value; }
    };

    char m_4[104];
    CAvailability m_availability;
    char m_112[168];
    void *m_registration;
};

int CGAudioManagementDevCtrl::checkAvailable(const char *request)
{
    if (!m_availability.available()) {
        CHBTrace t(&traceSGServer);
        t.warning(msgNotAvailable, request, *request ? msgSeparator : msgEmpty);
        return 0;
    }
    if (m_registration)
        return 1;
    reportMissingRegistration(request);
    return 0;
}

void CGAudioManagementDevCtrl::setAmplifierAvailable(int available)
{
    CHBTrace t(&traceSGServer);
    t.info(msgSetAmplifierAvailable, available ? msgTrue : msgFalse);
    amplifierAvailable(available);
}
