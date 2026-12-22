/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CDSIControllerC1Ev=0x086fa4b4 _ZTV14CDSIController=0x096a414c _ZN11CDSIServiceC2Ev=0x08703450 _ZN16CDSIStubListenerC2Ev=0x08705434 _ZN10CDSITimersC2Ev=0x08075388 _ZN15CDSIPointerListC1Ev=0x086f9b6c _ZN15CDSIPointerListC1Ei=0x086fa494 _ZN12CDSINameListC1Ev=0x080642b0 _ZN9CDSIMutexC1Eii=0x080847d8 */
#include "CDSIController.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_controllerTrace __asm__("d_09cf5df0");
extern CDSIController *s_controller __asm__("d_09a39598");
extern const char s_channelFileName[] __asm__("s_095d36f4");
extern const char s_channelFile[] __asm__("s_095d3708");
extern const char s_serverAddressName[] __asm__("s_095d3718");
extern const char s_serverAddress[] __asm__("s_095d372c");
extern const char s_serverPortName[] __asm__("s_095d3738");
extern const char s_secondInstance[] __asm__("s_095d374c");

CDSIController::CDSIController()
    : m_stubs(30), m_channels(),
      m_channelFile(textSetting(s_channelFileName, s_channelFile)),
      m_serverAddress(textSetting(s_serverAddressName, s_serverAddress)),
      m_serverPort(numberSetting(s_serverPortName, 10001)),
      m_mutex(1, 0)
{
    CHBTrace trace(&s_controllerTrace);
    if (!s_controller)
        s_controller = this;
    else
        trace.warning(s_secondInstance);
}
