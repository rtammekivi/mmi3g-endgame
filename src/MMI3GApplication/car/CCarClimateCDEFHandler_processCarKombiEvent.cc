/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceClimaKombiEvent __asm__("d_09cfd924");
extern const char sKlimaSetupReceived[] __asm__("s_09667844");
extern const char sFahrenheit[] __asm__("s_096678a0");
extern const char sCelsius[] __asm__("s_096678a8");
extern const char sTempUnit[] __asm__("s_096678b0");
extern const char sClockDate[] __asm__("s_09667900");
extern const char sValid[] __asm__("s_09667948");
extern const char sUnknownId[] __asm__("s_09667950");

class CSPHCarKombi {
public:
    char m_pad0[0x8c];
    char m_clockDate[0x108 - 0x8c];
    int m_tempUnit;
};

class CSPHCarKombiNotificationEvent {
public:
    char m_pad0[28];
    int m_id;
};

extern int climaTempUnit __asm__("d_09cfdbf8");
extern char climaClockDate[] __asm__("d_09cfdbfc");
extern int climaTempUnitValid __asm__("d_09a3bae4");
extern int climaClockDateValid __asm__("d_09a3bae8");
int copyClockDate(char *dst, const char *src) __asm__("FUN_091549e8");
char *resolveClima(int handle) __asm__("FUN_091f3642");
int propValue(const void *element) __asm__("FUN_0809e6ec");
int propChar(const void *element) __asm__("FUN_0809d178");
int propByte(const void *element) __asm__("FUN_0809d03c");
int setClimaTemp(char *obj, int v) __asm__("FUN_0884236c");
int setClimaFan(char *obj, unsigned char v) __asm__("FUN_088423ac");
int setClimaMode(char *obj, int v) __asm__("FUN_088423ec");
int setClimaAir(char *obj, int v) __asm__("FUN_08842430");
int setClimaOffset(char *obj, signed char v) __asm__("FUN_08842470");
int setClimaZone(char *obj, int v) __asm__("FUN_088424b0");
int setClimaSync(char *obj, int v) __asm__("FUN_088424f0");
int commitClima(char *obj, int a) __asm__("FUN_08c5ae20");

class CCarClimateCDEFHandler {
public:
    void processCarKombiEvent(const CSPHCarKombiNotificationEvent &event) __asm__("FUN_0884304c");

    char m_pad0[52];
    int m_handle;
    char m_pad38[16];
    int m_klimaSetupReceived;
    char m_pad4c[48];
    CSPHCarKombi *m_kombi;
};

void CCarClimateCDEFHandler::processCarKombiEvent(const CSPHCarKombiNotificationEvent &event)
{
    CHBTrace trace(&traceClimaKombiEvent);
    switch (event.m_id) {
    case (int)0xc0000007: {
        int *unit = &m_kombi->m_tempUnit;
        climaTempUnit = *unit;
        climaTempUnitValid = 1;
        if (m_klimaSetupReceived) {
            char *obj = resolveClima(m_handle);
            setClimaTemp(obj, propValue(obj + 0x1a8));
            setClimaSync(obj, propValue(obj + 0x22c));
            setClimaOffset(obj, propChar(obj + 0x200));
            setClimaAir(obj, propValue(obj + 0x1ec));
            setClimaMode(obj, propByte(obj + 0x1d4));
            setClimaFan(obj, propByte(obj + 0x1bc));
            if (*unit == 1)
                setClimaZone(obj, 1);
            else
                setClimaZone(obj, 0);
            commitClima(obj, 0);
        } else {
            trace.info(sKlimaSetupReceived, 0);
        }
        trace.info(sTempUnit, climaTempUnit ? sFahrenheit : sCelsius);
        break;
    }
    case (int)0xc0000002:
        copyClockDate(climaClockDate, m_kombi->m_clockDate);
        climaClockDateValid = 1;
        trace.info(sClockDate, sValid);
        break;
    default:
        trace.error(sUnknownId, event.m_id);
        return;
    }
}
