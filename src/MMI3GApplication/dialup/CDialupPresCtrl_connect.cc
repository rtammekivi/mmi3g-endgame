/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15CDialupPresCtrlC1Ev=0x088cb894 _ZN18CConnectionOptionsC1Ev=0x08f7bb66 _ZN18CConnectionOptionsD1Ev=0x08f7bb8a _ZN12SDeviceStateC1ERKS_=0x087366f8 _ZN12SDeviceStateD1Ev=0x08736718 */
#include "CDialupPresCtrl.h"

struct CConsoleCommand;
struct CConsoleArgument;
int getArgument(CConsoleCommand &command, CConsoleArgument &argument, CHBString &value) __asm__("FUN_0807c09c");
extern CConsoleCommand connectCommand __asm__("d_09d014fc");
extern CConsoleArgument argumentAccessPoint __asm__("d_09d014ec");
extern CConsoleArgument argumentUserName __asm__("d_09d014dc");
extern CConsoleArgument argumentPassWord __asm__("d_09d014cc");
extern const CHBTraceInfo traceConnect __asm__("d_09d01584");
extern const CHBTraceInfo traceRequestConnect __asm__("d_09d01560");
extern const char textWillStart[] __asm__("s_096a1128");
extern const char textNotRunning[] __asm__("s_096a1164");
extern const char textCalling[] __asm__("s_096a119c");
extern const char textRequest[] __asm__("s_096a1240");
extern const char textActivationState[] __asm__("s_096a1288");
extern const char textNotReady[] __asm__("s_096a12c8");
extern const char textResponseFalse[] __asm__("s_096a132c");
extern const char textNoProvider[] __asm__("s_096a1378");
extern const char textProvider[] __asm__("s_096a13d4");
extern const char nameTMobile[] __asm__("s_096a140c");
extern const char pointTMobile[] __asm__("s_096a1418");
extern const char nameEPlus[] __asm__("s_096a142c");
extern const char pointEPlus[] __asm__("s_096a1434");
extern const char nameVodafone[] __asm__("s_096a1448");
extern const char pointVodafone[] __asm__("s_096a1454");
extern const char nameO2[] __asm__("s_096a1464");
extern const char pointO2[] __asm__("s_096a1468");
extern const char textUnknownProvider[] __asm__("s_096a1480");
extern const char userTMobile[] __asm__("s_096a14e0");
extern const char passTMobile[] __asm__("s_096a14ec");
extern const char userEPlus[] __asm__("s_096a14f0");
extern const char passEPlus[] __asm__("s_096a14f8");
extern const char textOpen[] __asm__("s_096a1500");

int connect() __asm__("FUN_088cba2c");

int connect()
{
    CHBTrace trace(&traceConnect);
    CHBString accessPoint;
    CHBString userName;
    CHBString passWord;
    getArgument(connectCommand, argumentAccessPoint, accessPoint);
    getArgument(connectCommand, argumentUserName, userName);
    getArgument(connectCommand, argumentPassWord, passWord);
    if (!instance) {
        trace.warning(textWillStart);
        instance = new CDialupPresCtrl;
    }
    if (!instance) {
        trace.error(textNotRunning);
    } else {
        trace.info(textCalling, accessPoint.text(), userName.text(), passWord.text());
        instance->requestConnect(accessPoint, userName, passWord);
    }
    return 0;
}

void CDialupPresCtrl::requestConnect(const CHBString &accessPoint, const CHBString &userName, const CHBString &passWord)
{
    CHBTrace trace(&traceRequestConnect);
    CHBString point(accessPoint);
    CHBString user(userName);
    CHBString pass(passWord);
    trace.info(textRequest, point.text(), user.text(), pass.text());
    const int &activation = CTelephonyClient::m_proxy->activationState();
    SDeviceState device(CTelephonyClient::m_proxy->deviceState());
    if (activation != 2)
        trace.error(textActivationState, valueToString(errorStrings, activation));
    if (activation != 2 || device.m_state != 5 || device.m_ready == 3 || device.m_ready == 4) {
        trace.error(textNotReady);
        trace.info(textResponseFalse);
        responseConnect(0);
        return;
    }
    if (point.isEmpty()) {
        if (m_networkProvider.isEmpty()) {
            trace.error(textNoProvider);
            trace.info(textResponseFalse);
            responseConnect(0);
            return;
        }
        trace.info(textProvider, m_networkProvider.text());
        if (m_networkProvider == CHBString(nameTMobile)) {
            point = pointTMobile;
        } else if (m_networkProvider == CHBString(nameEPlus)) {
            point = pointEPlus;
        } else if (m_networkProvider == CHBString(nameVodafone)) {
            point = pointVodafone;
        } else if (m_networkProvider == CHBString(nameO2)) {
            point = pointO2;
        } else {
            trace.error(textUnknownProvider);
            trace.info(textResponseFalse);
            responseConnect(0);
            return;
        }
    }
    if (user.isEmpty() || pass.isEmpty()) {
        if (point == CHBString(pointTMobile)) {
            if (user.isEmpty())
                user = userTMobile;
            if (pass.isEmpty())
                pass = passTMobile;
        } else if (point == CHBString(pointEPlus)) {
            if (user.isEmpty())
                user = userEPlus;
            if (pass.isEmpty())
                pass = passEPlus;
        }
    }
    trace.info(textOpen, point.text(), user.text(), pass.text());
    requestOpenConnectionGPRS(point, user, pass, CConnectionOptions());
}
