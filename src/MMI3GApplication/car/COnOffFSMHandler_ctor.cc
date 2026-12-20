/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14COnOffFSMBase0C2Ev=0x088ebc00 _ZN14COnOffFSMBase8C2Ev=0x0871a370 _ZN15COnOffFSMBase24C2Ev=0x09030e4c _ZN15COnOffFSMBase40C2Ev=0x0808581c _ZN10COnOffDataC1EP16COnOffFSMHandler=0x088ebf58 _ZN8CHBTimerC1EP15COnOffFSMBase40=0x08094968 _ZN21COnOffPersistenceDataC1Ev=0x0835cd10 _ZN12COnOffDeviceC1Ev=0x0807ff34 _ZTV16COnOffFSMHandler=0x096aab30 _ZN16COnOffFSMHandlerC1EP11COnOffOwner=0x088e48f4 */
#include "COnOffFSMHandler.h"

extern const char sOnOffDevCtrl[] __asm__("s_096acc48");
extern const char sPersistencePresCtrl[] __asm__("s_096acc58");
extern const char sDisplayManagementPresCtrl[] __asm__("s_096acc6c");
extern const char sVideoManagementDevCtrl[] __asm__("s_096acc88");
extern const char sInfotainmentRecorderPresCtrl[] __asm__("s_096acca0");
extern const char sPersistencySysCtrl[] __asm__("s_096accc0");

COnOffDevCtrl *getOnOffDevCtrl(const char *name) __asm__("FUN_0876b654");
COnOffPersistence *getPersistence(const char *name) __asm__("FUN_0871951c");
void *getDisplayManagement(const char *name) __asm__("FUN_0917b38c");
void *getVideoManagement(const char *name) __asm__("FUN_0847dc20");
CInfotainmentRecorder *getInfotainmentRecorder(const char *name) __asm__("FUN_0917fd90");
COnOffPersistencySys *getPersistencySys(const char *name) __asm__("FUN_09030404");
int currentTime() __asm__("FUN_088e6a20");

COnOffFSMHandler::COnOffFSMHandler(COnOffOwner *owner)
    : m_data(this),
      m_owner(owner),
      m_onOffDevCtrl(getOnOffDevCtrl(sOnOffDevCtrl)),
      m_persistence(getPersistence(sPersistencePresCtrl)),
      m_displayManagement(getDisplayManagement(sDisplayManagementPresCtrl)),
      m_videoManagement(getVideoManagement(sVideoManagementDevCtrl)),
      m_infotainmentRecorder(getInfotainmentRecorder(sInfotainmentRecorderPresCtrl)),
      m_persistencySys(getPersistencySys(sPersistencySysCtrl)),
      m_198(0),
      m_19c(0),
      m_1a0(0),
      m_1a4(0),
      m_1a8(0),
      m_1ac(0),
      m_standbyTimer(this),
      m_off1Timer(this),
      m_off2Timer(this),
      m_powerDownDelayTimer(this),
      m_off2PowerDownDelayTimer(this),
      m_transportModeTimer(this),
      m_timer210(this),
      m_timer220(this),
      m_timer230(this),
      m_off1Value(60000),
      m_off2Value(30000),
      m_standbyValue(600000),
      m_powerDownValue(900000),
      m_off2PowerDownValue(30000),
      m_powerDownDelayValue(0),
      m_transportModeValue(60000),
      m_currentOff2Value(0),
      m_displayState(0),
      m_vehicleModelD3(0),
      m_powerdownStartTime(0),
      m_off2StartTime(currentTime()),
      m_270(0),
      m_274(0),
      m_278(0),
      m_27c(0),
      m_280(0),
      m_284(0),
      m_288(0),
      m_28c(0),
      m_290(27),
      m_mmeBusyTimer(this),
      m_2c0(1)
{
}
