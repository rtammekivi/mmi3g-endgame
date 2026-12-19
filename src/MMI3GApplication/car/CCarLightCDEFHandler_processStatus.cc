/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessStatus __asm__("d_09cfe9c4");
extern const char s_09676284[] __asm__("s_09676284");

struct CCarMessage {
    char m_pad0[26];
    unsigned short m_funcId;
};

class CCarLightCDEFHandler {
public:
    void processStatus(const CCarMessage &msg, int error) __asm__("FUN_08868130");
    void processStatusInnenLichtDaten(int error) __asm__("FUN_088679b8");
    void processStatusInnenLichtConfig(int error) __asm__("FUN_08867bb8");
    void processStatusInnenLichtProfil(int error) __asm__("FUN_08867cb0");
    void processStatusFahrlicht(int error) __asm__("FUN_08867dbc");
    void processStatusComingLeavingTime(int error) __asm__("FUN_08867fb4");
};

void CCarLightCDEFHandler::processStatus(const CCarMessage &msg, int error)
{
    CHBTrace trace(&traceProcessStatus);
    switch (msg.m_funcId) {
    case 0x460:
        processStatusInnenLichtConfig(error);
        break;
    case 0x461:
        processStatusInnenLichtProfil(error);
        break;
    case 0x462:
        processStatusInnenLichtDaten(error);
        break;
    case 0x470:
        processStatusComingLeavingTime(error);
        break;
    case 0x471:
        processStatusFahrlicht(error);
        break;
    default:
        trace.warning(s_09676284, msg.m_funcId);
        break;
    }
}
