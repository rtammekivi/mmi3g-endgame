/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatus __asm__("d_09cfde04");
extern const char s_0966c7e0[] __asm__("s_0966c7e0");

struct CCarMessage {
    char m_pad0[26];
    unsigned short m_funcId;
};

class CCarComfortCDEFHandler {
public:
    void processStatus(const CCarMessage &msg, int error) __asm__("FUN_08852064");
    void processStatusIstZuSollReifenDruck(int error) __asm__("FUN_08850c40");
    void processStatusRDKStatus(int error) __asm__("FUN_08850f6c");
    void processStatusRDKIstDruck(int error) __asm__("FUN_088511c4");
    void processStatusRDKSollDruck(int error) __asm__("FUN_0885136c");
    void processStatusRDKReifenTemperatur(int error) __asm__("FUN_08851514");
    void processStatusWischen(int error) __asm__("FUN_088516cc");
    void processStatusZentralVerriegelung(int error) __asm__("FUN_0885190c");
    void processStatusZentralVerriegelungSetup(int error) __asm__("FUN_08851b5c");
    void processStatusHeckRollo(int error) __asm__("FUN_08851774");
    void processStatusFunkSchluesselMemory(int error) __asm__("FUN_08851dc8");
    void processStatusFrontSitze(int error) __asm__("FUN_08850d14");
    void processStatusFondSitze(int error) __asm__("FUN_08850da0");
    void processStatusSitzSonderPosition(int error) __asm__("FUN_08850e64");
    void processStatusSitzMemoryCodierung(int error) __asm__("FUN_08851f08");
};

void CCarComfortCDEFHandler::processStatus(const CCarMessage &msg, int error)
{
    CHBTrace trace(&traceProcessStatus);
    switch (msg.m_funcId) {
    case 0x450:
        processStatusIstZuSollReifenDruck(error);
        break;
    case 0x451:
        processStatusRDKStatus(error);
        break;
    case 0x452:
        processStatusRDKIstDruck(error);
        break;
    case 0x453:
        processStatusRDKSollDruck(error);
        break;
    case 0x454:
        processStatusRDKReifenTemperatur(error);
        break;
    case 0x491:
        processStatusWischen(error);
        break;
    case 0x500:
        processStatusZentralVerriegelung(error);
        break;
    case 0x501:
        processStatusZentralVerriegelungSetup(error);
        break;
    case 0x502:
        processStatusHeckRollo(error);
        break;
    case 0x550:
        processStatusFunkSchluesselMemory(error);
        break;
    case 0x551:
        processStatusFrontSitze(error);
        break;
    case 0x552:
        processStatusFondSitze(error);
        break;
    case 0x553:
        processStatusSitzSonderPosition(error);
        break;
    case 0x554:
        processStatusSitzMemoryCodierung(error);
        break;
    default:
        trace.warning(s_0966c7e0, msg.m_funcId);
        break;
    }
}
