/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceFunctionList __asm__("d_09d03ae4");
extern const char textParkingHelp1[] __asm__("s_096c446c");
extern const char textParkingHelp2[] __asm__("s_096c44a4");
extern const char textToggleChoice[] __asm__("s_096c44dc");
extern const char textOilLevelGauge[] __asm__("s_096c4504");
extern const char textBoardBook[] __asm__("s_096c4538");
extern const char textSteeringWheel[] __asm__("s_096c455c");
extern const char textWrongKey[] __asm__("s_096c4580");

void CIOCPresCtrlPersistence::requestFunctionList(const long long &key)
{
    CHBTrace trace(&traceFunctionList);
    switch (key) {
    case 0x100040:
        trace.info(textParkingHelp1);
        m_functionListMask[REQUESTED] |= 1;
        break;
    case 0x100041:
        trace.info(textParkingHelp2);
        m_functionListMask[REQUESTED] |= 2;
        break;
    case 0x100042:
        trace.info(textToggleChoice);
        m_functionListMask[REQUESTED] |= 4;
        break;
    case 0x100043:
        trace.info(textOilLevelGauge);
        m_functionListMask[REQUESTED] |= 8;
        break;
    case 0x100044:
        trace.info(textBoardBook);
        m_functionListMask[REQUESTED] |= 16;
        break;
    case 0x100046:
        trace.info(textSteeringWheel);
        m_functionListMask[REQUESTED] |= 64;
        break;
    default:
        trace.warning(textWrongKey, key);
        break;
    }
}
