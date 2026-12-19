/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatus __asm__("d_09cfe4b8");
extern const char s_09672f6c[] __asm__("s_09672f6c");

struct CCarMessage {
    char m_pad0[26];
    unsigned short m_funcId;
};

class CCarKombiCDEFHandler {
public:
    void processStatus(const CCarMessage &msg, int error) __asm__("FUN_0885ffc4");
    void processStatusBordComputerReset(int error) __asm__("FUN_0885f2c4");
    void processStatusOelstand(int error) __asm__("FUN_0885f2f0");
    void processStatusBordComputerEinheiten(int error) __asm__("FUN_0885f330");
    void processStatusGeschwindigkeitsWarnung(int error) __asm__("FUN_0885f658");
    void processStatusBordComputerAnzeige(int error) __asm__("FUN_0885f800");
    void processStatusDatum(int error) __asm__("FUN_0885f9c0");
    void processStatusZeit(int error) __asm__("FUN_0885fae0");
    void processStatusUhrConfig(int error) __asm__("FUN_0885fc7c");
    void processStatusSIADaten(int error) __asm__("FUN_0885fde8");
};

void CCarKombiCDEFHandler::processStatus(const CCarMessage &msg, int error)
{
    CHBTrace trace(&traceProcessStatus);
    switch (msg.m_funcId) {
    case 0x510:
        processStatusBordComputerAnzeige(error);
        break;
    case 0x511:
        processStatusBordComputerReset(error);
        break;
    case 0x512:
        processStatusGeschwindigkeitsWarnung(error);
        break;
    case 0x513:
        processStatusBordComputerEinheiten(error);
        break;
    case 0x520:
        processStatusDatum(error);
        break;
    case 0x521:
        processStatusZeit(error);
        break;
    case 0x522:
        processStatusUhrConfig(error);
        break;
    case 0x530:
        processStatusSIADaten(error);
        break;
    case 0x531:
        processStatusOelstand(error);
        break;
    default:
        trace.warning(s_09672f6c, msg.m_funcId);
        break;
    }
}
