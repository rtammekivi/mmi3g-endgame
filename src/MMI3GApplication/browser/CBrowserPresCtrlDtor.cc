/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV16CBrowserPresCtrl=0x09651e1c _ZN16CBrowserPresCtrlD1Ev=0x08818848 _ZN16CBrowserPresCtrlD0Ev=0x088184e4 _ZN20CBrowserPresCtrlStubD2Ev=0x0913d2b4 _ZN13CHBDeviceBaseD2Ev=0x080753b4 _ZN15CBrowserDevCtrlD2Ev=0x08f67cdc _ZN19CBrowserDevListenerD2Ev=0x08f63168 _ZN26CDisplayManagementPresCtrlD2Ev=0x09179d20 _ZN26CSoftwareDownloadSelectionD2Ev=0x08607e48 _ZN7CHddMgrD2Ev=0x09032b58 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN21CBrowserStateListenerD2Ev=0x0881a414 _ZN20CBrowserStateMachineD1Ev=0x0881a994 _ZN16CBrowserMediaMgrD1Ev=0x08821490 _ZN18CBrowserActivationD1Ev=0x0881f290 _ZN8CHBTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CBrowserPresCtrl.h"

extern const CHBTraceInfo browserDtorTrace __asm__("d_09cfc704");

CBrowserPresCtrl::~CBrowserPresCtrl()
{
    CHBTrace trace(&browserDtorTrace);
    delete m_download;
}
