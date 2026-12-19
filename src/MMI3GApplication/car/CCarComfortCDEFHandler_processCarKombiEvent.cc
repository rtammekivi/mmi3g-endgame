/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessCarKombiEvent __asm__("d_09cfdd44");
extern const char s_0966c844[] __asm__("s_0966c844");
extern const char s_0966c84c[] __asm__("s_0966c84c");
extern const char s_0966c854[] __asm__("s_0966c854");
extern const char s_0966c8a4[] __asm__("s_0966c8a4");
extern const char s_0966c8ac[] __asm__("s_0966c8ac");
extern const char s_0966c8b4[] __asm__("s_0966c8b4");
extern const char s_0966c8fc[] __asm__("s_0966c8fc");

class CSPHCarKombi {
public:
    char m_pad0[0x108];
    int m_tempUnit;
    char m_pad10c[8];
    int m_pressureUnit;
};

class CSPHCarKombiNotificationEvent {
public:
    char m_pad0[28];
    int m_id;

    const int &id() const { return m_id; }
};

class CCarComfortCDEFHandler {
public:
    void processCarKombiEvent(const CSPHCarKombiNotificationEvent &event) __asm__("FUN_088528e0");
    void processStatusRDKIstDruck(int error) __asm__("FUN_088511c4");
    void processStatusRDKSollDruck(int error) __asm__("FUN_0885136c");
    void processStatusRDKReifenTemperatur(int error) __asm__("FUN_08851514");

    char m_pad0[72];
    int m_rdkIstDruckReceived;
    int m_rdkSollDruckReceived;
    int m_rdkReifenTemperaturReceived;
    char m_pad84[36];
    CSPHCarKombi *m_kombi;
    int m_tempUnit;
    int m_tempUnitValid;
    int m_pressureUnit;
    int m_pressureUnitValid;
};

void CCarComfortCDEFHandler::processCarKombiEvent(const CSPHCarKombiNotificationEvent &event)
{
    CHBTrace trace(&traceProcessCarKombiEvent);
    switch (event.m_id) {
    case (int)0xc0000007:
        m_tempUnit = m_kombi->m_tempUnit;
        m_tempUnitValid = 1;
        if (m_rdkReifenTemperaturReceived)
            processStatusRDKReifenTemperatur(0);
        trace.info(s_0966c854, m_tempUnit ? s_0966c844 : s_0966c84c);
        break;
    case (int)0xc000000c:
        m_pressureUnit = m_kombi->m_pressureUnit;
        m_pressureUnitValid = 1;
        if (m_rdkSollDruckReceived)
            processStatusRDKSollDruck(0);
        if (m_rdkIstDruckReceived)
            processStatusRDKIstDruck(0);
        trace.info(s_0966c8b4, m_pressureUnitValid ? s_0966c8a4 : s_0966c8ac);
        break;
    default:
        trace.error(s_0966c8fc, event.id());
        return;
    }
}
