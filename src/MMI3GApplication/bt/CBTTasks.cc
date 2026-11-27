/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN7CHBListIP7CBTTaskE6insertEiiPKS1_=0x088067ec _Z10hbListCopyIP7CBTTaskEvPT_PKS2_i=0x0880679c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CBTTaskC2Ev=0x08802820 _ZN21CBTTaskConnectServiceC2ERK9CHBStringRKiiii=0x088040b8 _ZTV21CBTTaskConnectService=0x0964609c _ZN20CBTTaskAcceptServiceC2ERK9CHBStringRKiRKbi=0x08805094 _ZTV20CBTTaskAcceptService=0x096460d8 _ZN7CHBListIP7CBTTaskEixEi=0x08805b74 _ZN12CServiceListC1Ev=0x08073e7c _ZN12CServiceListD1Ev=0x0804d504 _ZN7CHBListIP7CBTTaskE6appendERKS1_=0x088068ec _ZN27CBTTaskRemoveAuthenticationC2ERK9CHBStringS2_ii=0x08803264 _ZTV27CBTTaskRemoveAuthentication=0x09645f34 _ZN7CHBListIP7CBTTaskE6removeEii=0x08805a00 _ZN15CBTTasksManagerC1EP12CSGBluetoothP18CBluetoothPresCtrl=0x08805988 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN7CHBListIP7CBTTaskEC1Ev=0x08802d14 _ZTV15CBTTasksManager=0x09645ee4 _ZN26CBTTaskRequestCompleteList9taskStartEv=0x08803c5c _ZN27CBTTaskRemoveAuthentication9taskStartEv=0x0880330c _ZN9CBTDeviceC1ERK9CHBString=0x08f6e968 _ZN9CBTDeviceD1Ev=0x08f6e730 _ZN20CBTTaskSwitchBTState9taskStartEv=0x08803674 _ZN24CBTTaskDisconnectService9taskStartEv=0x08803dac _ZN14CBTTaskInquiry9taskStartEv=0x08802dc8 _ZN20CBTTaskAcceptService9taskStartEv=0x0880516c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZN20CBTTaskAcceptService12processEventERK8CSGEvent=0x088053d4 _ZN21CBTTaskConnectService9taskStartEv=0x0880418c _ZN21CBTTaskConnectService12processEventERK8CSGEvent=0x08804754 _ZN14CBTTaskInquiry12processEventERK8CSGEvent=0x08803098 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum { TASK_TYPE_LAST = 14 };
enum { REMOVE_AUTHENTICATION_TIMEOUT = 10000 };

extern const char *const taskTypeNames[] __asm__("d_0964a044");
extern const char msgUndefinedTaskType[] __asm__("s_096462ec");
extern const char msgTaskToString[] __asm__("s_09646710");
extern const char rodata_0964671b[] __asm__("d_0964671b");

const char *CBTTask::toString()
{
    CHBString s;
    unsigned id = m_id;
    const char *name;
    if (type() < 0 || type() > TASK_TYPE_LAST)
        name = msgUndefinedTaskType;
    else
        name = taskTypeNames[type()];
    s.format(msgTaskToString, id, name);
    return s.c_str();
}

CHBString CBTTask::address() const
{
    return CHBString(rodata_0964671b + 1);
}

int CBTTaskRemoveAuthentication::timeout()
{
    return REMOVE_AUTHENTICATION_TIMEOUT;
}

extern const char msgRemoveAuthenticationToString[] __asm__("s_09646f28");

const char *CBTTaskRemoveAuthentication::toString()
{
    CHBString s;
    s.format(msgRemoveAuthenticationToString, m_id, m_address.c_str(), m_name.c_str());
    return s.c_str();
}

CHBString CBTTaskRemoveAuthentication::address() const
{
    return m_address;
}

CHBString CBTTaskDisconnectService::address() const
{
    return m_address;
}

CHBString CBTTaskConnectService::address() const
{
    return m_address;
}

CHBString CBTTaskAcceptService::address() const
{
    return m_address;
}

extern const char strOn[] __asm__("s_09647234");
extern const char strOff[] __asm__("s_09647238");
extern const char msgSwitchBTStateToString[] __asm__("s_0964723c");

const char *CBTTaskSwitchBTState::toString()
{
    CHBString s;
    s.format(msgSwitchBTStateToString, m_id, m_state ? strOn : strOff);
    return s.c_str();
}

enum { RESULT_TYPE_INFORMATION = 0x200, RESULT_TYPE_ERROR = 0x201, RESULT_TYPE_RESPONSE = 0x202, RESULT_REQUEST_BUSY = 0x205 };
enum { CODE_SET_ACCESSIBLE_MODE = 0xc0000003, CODE_SET_USER_FRIENDLY_NAME = 0xc0000002,
       CODE_INQUIRY_COMPLETE = 0x80000001, CODE_COMPLETE_LIST = 0x80000004, CODE_BT_STATE = 0x80000006, CODE_REMOVE_AUTHENTICATION = 0x80000008,
       CODE_SET_ENABLED_SERVICES = 0x80000009, CODE_SUPPORTED_SERVICES = 0x8000000a, CODE_SEND_HCI_COMMAND = 0x8000000b,
       CODE_ACCEPT_SERVICE = 0x8000000c, CODE_DISCONNECT_SERVICE = 0x8000000e };
enum { REQUEST_ACCEPT_SERVICE = 19, REQUEST_DISCONNECT_SERVICE = 21 };

bool CBTTaskAccessibleMode::processEvent(const CSGEvent &event)
{
    if (event.resultType == RESULT_TYPE_RESPONSE && event.code == (int)CODE_SET_ACCESSIBLE_MODE)
        return true;
    return false;
}

bool CBTTaskUserFriendlyName::processEvent(const CSGEvent &event)
{
    if (event.resultType == RESULT_TYPE_RESPONSE && event.code == (int)CODE_SET_USER_FRIENDLY_NAME)
        return true;
    return false;
}

extern const char msgUserFriendlyNameToString[] __asm__("s_09647624");

const char *CBTTaskUserFriendlyName::toString()
{
    CHBString s;
    s.format(msgUserFriendlyNameToString, m_id, m_name.c_str());
    return s.c_str();
}

bool CBTTaskRequestCompleteList::processEvent(const CSGEvent &event)
{
    if (event.resultType == RESULT_TYPE_INFORMATION && event.code == (int)CODE_COMPLETE_LIST)
        return true;
    return false;
}

extern const char msgRequestCompleteListToString[] __asm__("s_09647730");

const char *CBTTaskRequestCompleteList::toString()
{
    CHBString s;
    s.format(msgRequestCompleteListToString, m_id);
    return s.c_str();
}

extern const CEnumName taskServiceNames[] __asm__("d_0964a0c0");
extern const char msgDisconnectServiceToString[] __asm__("s_09647800");

const char *CBTTaskDisconnectService::toString()
{
    CHBString s;
    s.format(msgDisconnectServiceToString, m_id, enumName(taskServiceNames, m_service));
    return s.c_str();
}

extern const char msgConnectServiceToString[] __asm__("s_09647b3c");

const char *CBTTaskConnectService::toString()
{
    CHBString s;
    s.format(msgConnectServiceToString, m_id, m_address.c_str(), enumName(taskServiceNames, m_service), (unsigned char)m_instance);
    return s.c_str();
}

extern const char strAccept[] __asm__("s_09648844");
extern const char strReject[] __asm__("s_0964884c");
extern const char msgAcceptServiceToString[] __asm__("s_09648854");

const char *CBTTaskAcceptService::toString()
{
    CHBString s;
    s.format(msgAcceptServiceToString, m_id, m_address.c_str(), enumName(taskServiceNames, m_service),
             m_accept ? strAccept : strReject);
    return s.c_str();
}

extern const char msgSendHCICommandToString[] __asm__("s_09648e10");

const char *CBTTaskSendHCICommand::toString()
{
    CHBString s;
    s.format(msgSendHCICommandToString, m_id, m_command.c_str());
    return s.c_str();
}

bool CBTTaskSendHCICommand::handleEvent(const CSGEvent &event)
{
    if (event.resultType == RESULT_TYPE_INFORMATION && event.code == (int)CODE_SEND_HCI_COMMAND)
        return true;
    return false;
}

enum { ERROR_NONE = 0, ERROR_GENERAL = 3 };

extern const CHBTraceInfo traceSwitchBTStateTaskTerminate __asm__("d_09cfbc08");
extern const char msgSwitchBTStateTerminateError[] __asm__("s_09647308");
extern const char msgSwitchBTStateTerminateNoPointer[] __asm__("s_09647374");

void CBTTaskSwitchBTState::taskTerminate()
{
    CHBTrace trace(&traceSwitchBTStateTaskTerminate);
    if (m_presCtrl) {
        trace.error(msgSwitchBTStateTerminateError);
        m_presCtrl->responseSwitchBTState(ERROR_GENERAL);
        m_presCtrl->responseEnableBT(ERROR_NONE);
    } else {
        trace.error(msgSwitchBTStateTerminateNoPointer, m_proxy, m_presCtrl);
    }
}

extern const CHBTraceInfo traceUserFriendlyNameTaskStart __asm__("d_09cfbbe4");
extern const char msgUserFriendlyNameNoPointer[] __asm__("s_09647644");
extern const char msgUserFriendlyNameSet[] __asm__("s_09647698");
extern const char msgUserFriendlyNameUnchanged[] __asm__("s_096476ec");

bool CBTTaskUserFriendlyName::taskStart()
{
    CHBTrace trace(&traceUserFriendlyNameTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgUserFriendlyNameNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    if (m_proxy->userFriendlyName() != m_name) {
        trace.info(msgUserFriendlyNameSet, m_name.c_str());
        m_proxy->requestSetUserFriendlyName(m_name);
        return true;
    }
    trace.warning(msgUserFriendlyNameUnchanged);
    return false;
}

extern const CHBTraceInfo traceRemoveAuthenticationTaskTerminate __asm__("d_09cfbc2c");
extern const char msgRemoveAuthenticationTerminateError[] __asm__("s_09647004");
extern const char msgRemoveAuthenticationTerminateNoPointer[] __asm__("s_09647078");

void CBTTaskRemoveAuthentication::taskTerminate()
{
    CHBTrace trace(&traceRemoveAuthenticationTaskTerminate);
    if (m_presCtrl) {
        if (m_notifyFail) {
            trace.error(msgRemoveAuthenticationTerminateError, m_address.c_str(), m_name.c_str());
            m_presCtrl->responseRemoveAuthentication(m_address, m_name, ERROR_GENERAL);
        }
    } else {
        trace.error(msgRemoveAuthenticationTerminateNoPointer, m_proxy, m_presCtrl);
    }
}

extern const CHBTraceInfo traceAccessibleModeTaskStart __asm__("d_09cfbbf0");
extern const CEnumName dsiAccessibleModeNames[] __asm__("d_0964a348");
extern const char msgAccessibleModeNoPointer[] __asm__("s_09647540");
extern const char msgAccessibleModeSet[] __asm__("s_09647594");
extern const char msgAccessibleModeUnchanged[] __asm__("s_096475e4");

bool CBTTaskAccessibleMode::taskStart()
{
    CHBTrace trace(&traceAccessibleModeTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgAccessibleModeNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    if (m_proxy->accessibleMode() != m_mode) {
        trace.info(msgAccessibleModeSet, enumName(dsiAccessibleModeNames, m_mode));
        m_proxy->requestSetAccessibleMode(m_mode);
        return true;
    }
    trace.warning(msgAccessibleModeUnchanged);
    return false;
}

extern const CHBTraceInfo traceDisconnectServiceTaskTerminate __asm__("d_09cfbbb4");
extern const char msgDisconnectServiceTerminateError[] __asm__("s_0964791c");
extern const char msgDisconnectServiceTerminateNoPointer[] __asm__("s_096479a8");

void CBTTaskDisconnectService::taskTerminate()
{
    CHBTrace trace(&traceDisconnectServiceTaskTerminate);
    if (m_presCtrl) {
        trace.error(msgDisconnectServiceTerminateError, m_address.c_str(), enumName(taskServiceNames, m_service));
        m_presCtrl->CSPHBluetoothStub::responseDisconnectService(m_address, m_service, ERROR_GENERAL);
    } else {
        trace.error(msgDisconnectServiceTerminateNoPointer, m_proxy, m_presCtrl);
    }
}

extern const CHBTraceInfo traceAcceptServiceTaskTerminate __asm__("d_09cfbb6c");
extern const char msgAcceptServiceTerminateError[] __asm__("s_096489dc");
extern const char msgAcceptServiceTerminateNoPointer[] __asm__("s_09648a4c");

void CBTTaskAcceptService::taskTerminate()
{
    CHBTrace trace(&traceAcceptServiceTaskTerminate);
    if (m_presCtrl) {
        trace.error(msgAcceptServiceTerminateError);
        m_presCtrl->responseAcceptIncomingServiceRequest(ERROR_GENERAL);
    } else {
        trace.error(msgAcceptServiceTerminateNoPointer, m_proxy, m_presCtrl);
    }
}

extern const CHBTraceInfo traceAcceptServiceProcessEvent __asm__("d_09cfbb60");
extern const CEnumName taskResultNames[] __asm__("d_0964a1f8");
extern const char msgAcceptServiceBusy[] __asm__("s_09648aa4");
extern const char msgAcceptServiceNoPointer[] __asm__("s_09648b24");
extern const char msgAcceptServiceResponse[] __asm__("s_09648b78");

bool CBTTaskAcceptService::processEvent(const CSGEvent &event)
{
    bool handled = false;
    CHBTrace trace(&traceAcceptServiceProcessEvent);
    switch (event.resultType) {
    case RESULT_REQUEST_BUSY:
        if (event.code == REQUEST_ACCEPT_SERVICE) {
            if (m_presCtrl) {
                trace.error(msgAcceptServiceBusy);
                m_presCtrl->responseAcceptIncomingServiceRequest(ERROR_GENERAL);
            } else {
                trace.error(msgAcceptServiceNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    case RESULT_TYPE_INFORMATION:
        if (event.code == (int)CODE_ACCEPT_SERVICE) {
            if (!m_proxy || !m_presCtrl) {
                trace.error(msgAcceptServiceNoPointer, m_proxy, m_presCtrl);
            } else {
                int status;
                if (m_proxy->serviceAccepted()) {
                    if (m_accept)
                        m_presCtrl->updateTranslateService(m_address, m_service, 1);
                    status = ERROR_NONE;
                } else {
                    status = ERROR_GENERAL;
                }
                int result = status;
                trace.info(msgAcceptServiceResponse, enumName(taskResultNames, result));
                m_presCtrl->responseAcceptIncomingServiceRequest(result);
            }
            handled = true;
        }
        break;
    }
    return handled;
}

extern const CHBTraceInfo traceDisconnectServiceProcessEvent __asm__("d_09cfbbc0");
extern const char msgDisconnectServiceBusy[] __asm__("s_09647a04");
extern const char msgDisconnectServiceNoPointer[] __asm__("s_09647a78");
extern const char msgDisconnectServiceResponse[] __asm__("s_09647ad0");
extern const char strResultOk[] __asm__("s_0964647c");
extern const char strErrorGeneral[] __asm__("s_096464ac");

bool CBTTaskDisconnectService::processEvent(const CSGEvent &event)
{
    bool handled = false;
    CHBTrace trace(&traceDisconnectServiceProcessEvent);
    switch (event.resultType) {
    case RESULT_REQUEST_BUSY:
        if (event.code == REQUEST_DISCONNECT_SERVICE) {
            if (m_presCtrl) {
                trace.info(msgDisconnectServiceBusy, m_address.c_str(), enumName(taskServiceNames, m_service));
                m_presCtrl->CSPHBluetoothStub::responseDisconnectService(m_address, m_service, ERROR_GENERAL);
            } else {
                trace.error(msgDisconnectServiceNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    case RESULT_TYPE_INFORMATION:
        if (event.code == (int)CODE_DISCONNECT_SERVICE) {
            if (m_presCtrl && m_proxy) {
                int disconnected = m_proxy->serviceDisconnected();
                trace.info(msgDisconnectServiceResponse, m_address.c_str(), enumName(taskServiceNames, m_service),
                           disconnected ? strResultOk : strErrorGeneral);
                m_presCtrl->CSPHBluetoothStub::responseDisconnectService(m_address, m_service, disconnected ? ERROR_NONE : ERROR_GENERAL);
            } else {
                trace.error(msgDisconnectServiceNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    }
    return handled;
}

CBTTaskConnectService::CBTTaskConnectService(const CHBString &address, const int &service, int p28, int p32, int p48)
    : m_address(address), m_service(service), m_instance(0), m_28(p28), m_32(p32), m_36(0), m_40(0), m_44(0), m_48(p48)
{
}

CBTTaskRemoveAuthentication::CBTTaskRemoveAuthentication(const CHBString &address, const CHBString &name,
                                                         int notifySuccess, int notifyFail)
    : m_address(address), m_name(name), m_notifySuccess(notifySuccess), m_notifyFail(notifyFail)
{
}

CBTTaskAcceptService::CBTTaskAcceptService(const CHBString &address, const int &service, const bool &p24, int accept)
    : m_address(address), m_service(service), m_instance(p24), m_accept(accept)
{
}

extern const CHBTraceInfo traceConnectServiceTaskAbort __asm__("d_09cfbb9c");
extern const char msgConnectServiceAbortRunning[] __asm__("s_09647dd4");
extern const char msgConnectServiceAbortNoPointer[] __asm__("s_09647e38");
extern const char msgConnectServiceAbortResponse[] __asm__("s_09647e8c");
extern const char strEmpty[] __asm__("s_0964671c");
extern const char msgConnectServiceAbortNoResponse[] __asm__("s_09647f04");
extern const char msgConnectServiceAbortAbortResponse[] __asm__("s_09647f50");
extern const char msgConnectServiceSetSecurityMode[] __asm__("s_09647fb4");

enum { RESULT_ABORTED = 2, SECURITY_MODE_3 = 3, SM_LEVEL2 = 1 };

bool CBTTaskConnectService::taskAbort(int running)
{
    CHBTrace trace(&traceConnectServiceTaskAbort);
    if (running) {
        trace.info(msgConnectServiceAbortRunning);
        m_36 = 1;
        return true;
    }
    if (!m_presCtrl || !m_proxy) {
        trace.error(msgConnectServiceAbortNoPointer, m_proxy, m_presCtrl);
    } else {
        m_presCtrl->handleBTConnection(0, 1);
        if (m_28 || m_32) {
            trace.info(msgConnectServiceAbortResponse, m_address.c_str(), enumName(taskServiceNames, m_service));
            m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, RESULT_ABORTED);
        } else {
            trace.info(msgConnectServiceAbortNoResponse);
        }
        trace.info(msgConnectServiceAbortAbortResponse);
        m_presCtrl->responseAbortConnectService(ERROR_NONE);
        m_presCtrl->removePrioInstance(m_address, 16);
        if (m_proxy->securityMode() == SECURITY_MODE_3) {
            trace.info(msgConnectServiceSetSecurityMode);
            m_proxy->requestSetSecurityMode(SM_LEVEL2);
        }
    }
    return false;
}

extern const CHBTraceInfo traceConnectServiceTaskTerminate __asm__("d_09cfbb90");
extern const char msgConnectServiceTerminateNoPointer[] __asm__("s_09648008");
extern const char msgConnectServiceTerminateResponse[] __asm__("s_09648060");
extern const char msgConnectServiceTerminateNoResponse[] __asm__("s_096480d8");
extern const char msgConnectServiceTerminateAbortResponse[] __asm__("s_0964813c");
extern const char msgConnectServiceTerminateSetSecurityMode[] __asm__("s_096481a8");

void CBTTaskConnectService::taskTerminate()
{
    CHBTrace trace(&traceConnectServiceTaskTerminate);
    if (!m_presCtrl || !m_proxy) {
        trace.error(msgConnectServiceTerminateNoPointer, m_proxy, m_presCtrl);
    } else {
        m_presCtrl->handleBTConnection(0, 2);
        if (m_32) {
            trace.error(msgConnectServiceTerminateResponse, m_address.c_str(), enumName(taskServiceNames, m_service));
            m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, ERROR_GENERAL);
        } else {
            trace.info(msgConnectServiceTerminateNoResponse);
        }
        if (m_36) {
            trace.info(msgConnectServiceTerminateAbortResponse);
            m_presCtrl->responseAbortConnectService(ERROR_GENERAL);
        }
        m_presCtrl->removePrioInstance(m_address, 16);
        if (m_proxy->securityMode() == SECURITY_MODE_3) {
            trace.info(msgConnectServiceTerminateSetSecurityMode);
            m_proxy->requestSetSecurityMode(SM_LEVEL2);
        }
    }
}

extern const CHBTraceInfo traceConnectServiceTaskStart __asm__("d_09cfbba8");
extern const char msgConnectServiceStartNoPointer[] __asm__("s_09647b64");
extern const char msgConnectServiceInvalidAddress[] __asm__("s_09647bb8");
extern const char msgConnectServiceStartResponseError[] __asm__("s_09647bf8");
extern const char msgConnectServiceCollision[] __asm__("s_09647c70");
extern const char msgConnectServiceStartResponseOk[] __asm__("s_09647cb8");
extern const char msgConnectServiceInvalidInstance[] __asm__("s_09647d2c");
extern const char msgConnectServiceStartSetSecurityMode[] __asm__("s_09647d70");

enum { SM_LEVEL3_WITH_ENCRYPTION = 3 };

static inline int serviceInUse(CBluetoothPresCtrl *presCtrl, const CHBString &address, int service)
{
    switch (service) {
    case 8:
    case 16:
        return presCtrl->isServiceConnected(address, service);
    case 2:
    case 4:
        return presCtrl->isServiceConnected(6);
    default:
        return presCtrl->isServiceConnected(service);
    }
}

bool CBTTaskConnectService::taskStart()
{
    CHBTrace trace(&traceConnectServiceTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgConnectServiceStartNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    bool started = true;
    if (m_address.isEmpty()) {
        trace.error(msgConnectServiceInvalidAddress, enumName(taskServiceNames, m_service));
        m_presCtrl->handleBTConnection(0, 1);
        if (m_32) {
            trace.info(msgConnectServiceStartResponseError, m_address.c_str(), enumName(taskServiceNames, m_service));
            m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, ERROR_GENERAL);
        }
        started = false;
    } else if (serviceInUse(m_presCtrl, m_address, m_service)) {
        trace.error(msgConnectServiceCollision, enumName(taskServiceNames, m_service), m_address.c_str());
        if (m_presCtrl->isServiceConnected(m_address, m_service)) {
            m_presCtrl->handleBTConnection(1, 0);
            if (m_28) {
                trace.info(msgConnectServiceStartResponseOk, m_address.c_str(), enumName(taskServiceNames, m_service));
                m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, ERROR_NONE);
            }
        } else {
            m_presCtrl->handleBTConnection(0, 1);
            if (m_32) {
                trace.info(msgConnectServiceStartResponseError, m_address.c_str(), enumName(taskServiceNames, m_service));
                m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, ERROR_GENERAL);
            }
        }
        started = false;
    } else {
        if (!m_instance)
            m_instance = m_presCtrl->getInstId(m_address, m_service);
        if (!m_instance) {
            trace.error(msgConnectServiceInvalidInstance, enumName(taskServiceNames, m_service), m_address.c_str());
            m_presCtrl->handleBTConnection(0, 1);
            if (m_32) {
                trace.info(msgConnectServiceStartResponseError, m_address.c_str(), enumName(taskServiceNames, m_service));
                m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, ERROR_GENERAL);
            }
            started = false;
        } else {
            trace.info(msgConnectServiceStartSetSecurityMode);
            m_proxy->requestSetSecurityMode(SM_LEVEL3_WITH_ENCRYPTION);
        }
    }
    return started;
}

extern const CHBTraceInfo traceAutopairingTaskStart __asm__("d_09cfbb54");
extern const char msgAutopairingStartNoPointer[] __asm__("s_09648bd4");
extern const char msgAutopairingBTState[] __asm__("s_09648c24");
extern const char msgAutopairingStart[] __asm__("s_09648c8c");

enum { BT_ON = 0 };

bool CBTTaskAutopairing::taskStart()
{
    CHBTrace trace(&traceAutopairingTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgAutopairingStartNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    if (m_presCtrl->getBTState() != BT_ON) {
        trace.error(msgAutopairingBTState, m_handle);
        m_presCtrl->responseBthsAutopairing(m_handle);
        return false;
    }
    trace.info(msgAutopairingStart, m_address.c_str());
    m_presCtrl->requestBthsAutopairing(m_handle, m_address);
    if (!m_presCtrl->cradle()->isAutopairingRunning())
        return false;
    return true;
}

extern const CHBTraceInfo traceAutopairingTaskTerminate __asm__("d_09cfbb3c");
extern const char msgAutopairingTerminateNoPointer[] __asm__("s_09648cd0");

void CBTTaskAutopairing::taskTerminate()
{
    CHBTrace trace(&traceAutopairingTaskTerminate);
    if (!m_presCtrl)
        trace.error(msgAutopairingTerminateNoPointer, m_proxy, m_presCtrl);
    else
        m_presCtrl->responseBthsAutopairing(m_handle);
}

extern const char msgRestoreFactorySettingsToString[] __asm__("s_09648d24");

const char *CBTTaskRestoreFactorySettings::toString()
{
    CHBString s;
    s.format(msgRestoreFactorySettingsToString, m_id);
    return s.c_str();
}

extern const CHBTraceInfo traceRestoreFactorySettingsTaskStart __asm__("d_09cfbb24");
extern const char msgRestoreFactorySettingsNoPointer[] __asm__("s_09648d50");
extern const char msgRestoreFactorySettingsResponse[] __asm__("s_09648dac");

bool CBTTaskRestoreFactorySettings::taskStart()
{
    CHBTrace trace(&traceRestoreFactorySettingsTaskStart);
    if (!m_presCtrl) {
        trace.error(msgRestoreFactorySettingsNoPointer, m_proxy, m_presCtrl);
    } else {
        trace.info(msgRestoreFactorySettingsResponse);
        m_presCtrl->CSPHBluetoothStub::responseRestoreFactorySettings(ERROR_NONE);
    }
    return false;
}

extern const CHBTraceInfo traceSendHCICommandTaskStart __asm__("d_09cfbb18");
extern const char msgSendHCICommandNoPointer[] __asm__("s_09648e30");
extern const char msgSendHCICommand[] __asm__("s_09648e84");

bool CBTTaskSendHCICommand::taskStart()
{
    CHBTrace trace(&traceSendHCICommandTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgSendHCICommandNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    trace.info(msgSendHCICommand, m_command.c_str());
    m_presCtrl->requestSendHCICommand(m_command);
    return true;
}

extern const CHBTraceInfo traceSetSDPRecordTaskStart __asm__("d_09cfbb0c");
extern const char msgSetSDPRecordNoPointer[] __asm__("s_09648ed4");
extern const char msgSetSDPRecordSetEnabled[] __asm__("s_09648f24");

bool CBTTaskSetSDPRecords::taskStart()
{
    CHBTrace trace(&traceSetSDPRecordTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgSetSDPRecordNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    trace.info(msgSetSDPRecordSetEnabled);
    m_presCtrl->requestSetEnabledServices(m_records);
    return true;
}

extern const CHBTraceInfo traceSetSDPRecordProcessEvent __asm__("d_09cfbb00");
extern const char msgSetSDPRecordGetSupported[] __asm__("s_09648f78");
extern const char msgSetSDPRecordResponse[] __asm__("s_09648fcc");

bool CBTTaskSetSDPRecords::processEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceSetSDPRecordProcessEvent);
    if (event.resultType == RESULT_TYPE_INFORMATION) {
        switch (event.code) {
        case CODE_SET_ENABLED_SERVICES:
            trace.info(msgSetSDPRecordGetSupported);
            m_presCtrl->requestGetSupportedServices();
            break;
        case CODE_SUPPORTED_SERVICES:
            trace.info(msgSetSDPRecordResponse);
            m_presCtrl->responseSetCurrentSDPRecord(ERROR_NONE);
            return true;
        }
    }
    return false;
}

template <> CHBList<CBTTask *>::CHBList();

CBTTasksManager::CBTTasksManager(CSGBluetooth *proxy, CBluetoothPresCtrl *presCtrl)
    : m_16(0), m_20(0), m_proxy(proxy), m_presCtrl(presCtrl), m_timeout(timerListener()),
      m_decoupledStart(timerListener()), m_nextId(0)
{
}

int CBTTasksManager::currentTaskState()
{
    if (m_list.count() && m_list[0])
        return m_list[0]->vf11();
    return 1;
}

int CBTTasksManager::currentTaskType()
{
    if (m_list.count() && m_list[0])
        return m_list[0]->type();
    return 0;
}

CHBString CBTTasksManager::currentTaskAddress()
{
    if (m_list.count() && m_list[0])
        return m_list[0]->address();
    return CHBString(strEmpty);
}

bool CBTTasksManager::isRunning(int type)
{
    for (int i = 0; i < m_list.count(); i++) {
        if (m_list[i] && m_list[i]->type() == type)
            return true;
    }
    return false;
}

int CBTTasksManager::vf12Of(unsigned id)
{
    for (int i = 0; i < m_list.count(); i++) {
        if (m_list[i] && m_list[i]->id() == id)
            return m_list[i]->vf12();
    }
    return 0;
}

unsigned CBTTasksManager::find(int type, const CHBString &address)
{
    for (int i = 0; i < m_list.count(); i++) {
        if (m_list[i] && m_list[i]->type() == type && m_list[i]->address() == address)
            return m_list[i]->id();
    }
    return 0;
}

unsigned CBTTasksManager::find(int type, const CHBString &address, const int &service)
{
    for (int i = 0; i < m_list.count(); i++) {
        int found = 0;
        if (m_list[i] && m_list[i]->type() == type) {
            CHBString taskAddress = m_list[i]->address();
            if (taskAddress == address && m_list[i]->vf11() == service)
                found = 1;
        }
        if (found)
            return m_list[i]->id();
    }
    return 0;
}

unsigned CBTTasksManager::findByTelDevice(int type, const int &telDevice, int start)
{
    if (!m_16)
        start -= start > 0;
    for (int i = start; i < m_list.count(); i++) {
        int device = m_presCtrl->getTelDeviceFromST(m_list[i]->vf11(), m_list[i]->address());
        if (m_list[i] && m_list[i]->type() == type && device == telDevice)
            return m_list[i]->id();
    }
    return 0;
}

CServiceList CBTTasksManager::findAll(int type, const int &service)
{
    CServiceList result;
    for (int i = 0; i < m_list.count(); i++) {
        if (m_list[i] && m_list[i]->type() == type && m_list[i]->vf11() == service)
            result.append(m_list[i]->id());
    }
    return result;
}

extern const CHBTraceInfo traceTasksManagerEndTask __asm__("d_09cfbc80");
extern const char msgEndTaskFinished[] __asm__("s_09649054");
extern const char msgEndTaskNextStarts[] __asm__("s_09649088");

int CBTTasksManager::endTask(int index)
{
    CHBTrace trace(&traceTasksManagerEndTask);
    unsigned id = m_list[index]->id();
    int type = m_list[index]->type();
    CHBString address = m_list[index]->address();
    int service = m_list[index]->vf11();
    if (index == 0) {
        m_timeout.stop();
        m_16 = 0;
    }
    trace.info(msgEndTaskFinished, m_list[index], m_list[index]->toString());
    delete m_list[index];
    m_list.remove(index, index);
    m_presCtrl->CbTaskFinished(id, type, address, service);
    if (m_20) {
        m_presCtrl->requestShutdown();
    } else if (index == 0 && m_list.count()) {
        trace.info(msgEndTaskNextStarts);
        m_decoupledStart.start(100, 1);
    }
    return id;
}

extern const CHBTraceInfo traceTasksManagerProcessEvent __asm__("d_09cfbca4");
extern const char msgTasksManagerProcessEvent[] __asm__("s_096490c4");

int CBTTasksManager::processEvent(const CSGEvent &event)
{
    int result = 0;
    CHBTrace trace(&traceTasksManagerProcessEvent);
    if (m_list.count() && m_list[0] && m_16) {
        trace.info(msgTasksManagerProcessEvent, m_list[0]->toString());
        if (m_list[0]->handleEvent(event))
            result = endTask(0);
    }
    return result;
}

int CBTTasksManager::processProxyEvent(const CSGEvent &event)
{
    int result = 0;
    CHBTrace trace(&traceTasksManagerProcessEvent);
    if (m_list.count() && m_list[0] && m_16) {
        trace.info(msgTasksManagerProcessEvent, m_list[0]->toString());
        if (m_list[0]->processEvent(event))
            result = endTask(0);
    }
    return result;
}

extern const CHBTraceInfo traceTasksManagerStartNextTask __asm__("d_09cfbc74");
extern const char strTrue[] __asm__("s_096472ac");
extern const char strFalse[] __asm__("s_096472b4");
extern const char msgStartNextTask[] __asm__("s_096490e8");
extern const char msgStartNextTaskFailed[] __asm__("s_09649130");
extern const char msgStartingTask[] __asm__("s_09649188");

void CBTTasksManager::startNextTask()
{
    CHBTrace trace(&traceTasksManagerStartNextTask);
    trace.info(msgStartNextTask, m_16 ? strTrue : strFalse, m_list.count());
    if (m_20) {
        trace.error(msgStartNextTaskFailed);
    } else if (!m_16 && m_list.count() && m_list[0]) {
        m_16 = 1;
        trace.info(msgStartingTask, m_list[0]->toString());
        if (!m_list[0]->taskStart()) {
            endTask(0);
        } else {
            int timeout = m_list[0]->timeout();
            m_timeout.start(timeout, 1);
        }
    }
}

extern const char msgDecoupledStartExpired[] __asm__("s_096491bc");
extern const char msgTimeoutExpired[] __asm__("s_09649214");

void CBTTasksManager::processTimerEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceTasksManagerProcessEvent);
    if (*event.timer == m_decoupledStart) {
        trace.info(msgDecoupledStartExpired);
        startNextTask();
    } else if (*event.timer == m_timeout) {
        if (m_list.count() && m_list[0]) {
            trace.error(msgTimeoutExpired, m_list[0]->toString());
            m_list[0]->taskTerminate();
            endTask(0);
        }
    }
}

extern const CHBTraceInfo traceTasksManagerAppend __asm__("d_09cfbc98");
extern const char msgAppendShutdown[] __asm__("s_096493a8");
extern const char msgAppendWillStart[] __asm__("s_096493f4");
extern const char msgAppendQueue[] __asm__("s_0964942c");

unsigned CBTTasksManager::append(CBTTask *task)
{
    unsigned id = 0;
    CHBTrace trace(&traceTasksManagerAppend);
    if (m_20) {
        trace.error(msgAppendShutdown);
    } else if (task) {
        if (++m_nextId == 0)
            m_nextId = 1;
        task->init(m_proxy, m_presCtrl, m_nextId);
        m_list.append(task);
        if (m_list.count() == 1) {
            trace.info(msgAppendWillStart, m_nextId);
            m_decoupledStart.start(100, 1);
        }
        id = m_nextId;
    }
    for (int i = 0; i < m_list.count(); i++) {
        if (m_list[i])
            trace.info(msgAppendQueue, i, m_list[i]->toString());
    }
    return id;
}

extern const CHBTraceInfo traceTasksManagerAbort __asm__("d_09cfbc8c");
extern const char strOnlyIfPending[] __asm__("s_09649274");
extern const char msgAbortLooking[] __asm__("s_09649288");
extern const char msgAbortFound[] __asm__("s_096492c0");
extern const char msgAbortImmediately[] __asm__("s_096492f8");

int CBTTasksManager::abort(unsigned id, int onlyPending)
{
    CHBTrace trace(&traceTasksManagerAbort);
    trace.info(msgAbortLooking, id, onlyPending ? strOnlyIfPending : strEmpty);
    int aborted = 0;
    int i;
    if (onlyPending)
        i = 1;
    else
        i = 0;
    for (; i < m_list.count(); i++) {
        if (m_list[i] && m_list[i]->id() == id) {
            trace.info(msgAbortFound, i);
            aborted = 1;
            if (!m_list[i]->taskAbort(m_16 && (0, i) == 0)) {
                trace.info(msgAbortImmediately);
                endTask(i);
            }
            break;
        }
    }
    return aborted;
}

extern const char strOnlyPendingTasks[] __asm__("s_0964932c");
extern const char msgAbortAllOfType[] __asm__("s_09649344");

unsigned CBTTasksManager::cancel(int type, int onlyPending)
{
    CHBTrace trace(&traceTasksManagerAbort);
    trace.info(msgAbortAllOfType, (unsigned)type <= TASK_TYPE_LAST ? taskTypeNames[type] : msgUndefinedTaskType,
               onlyPending ? strOnlyPendingTasks : strEmpty);
    int count = m_list.count();
    int last;
    if (onlyPending)
        last = 1;
    else
        last = 0;
    unsigned id = 0;
    for (int i = count - 1; i >= last; i--) {
        if (m_list[i] && m_list[i]->type() == type) {
            id = m_list[i]->id();
            abort(id, onlyPending);
        }
    }
    return id;
}

extern const char msgInquiryToString[] __asm__("s_09646720");

const char *CBTTaskInquiry::toString()
{
    CHBString s;
    s.format(msgInquiryToString, m_id);
    return s.c_str();
}

enum { AM_USE_UPDATED_LIST = 1 };

extern const CHBTraceInfo traceInquiryTaskAbort __asm__("d_09cfbc5c");
extern const char msgInquiryAbortRequest[] __asm__("s_096469bc");
extern const char msgInquiryAbortResponse[] __asm__("s_09646a1c");
extern const char msgInquiryAbortOk[] __asm__("s_09646a7c");
extern const char msgInquiryAbortNoPointer[] __asm__("s_09646ac8");

bool CBTTaskInquiry::taskAbort(int running)
{
    CHBTrace trace(&traceInquiryTaskAbort);
    m_aborted = 1;
    if (m_proxy && m_presCtrl) {
        if (running) {
            trace.info(msgInquiryAbortRequest);
            m_proxy->requestAbortInquiry(AM_USE_UPDATED_LIST);
            return true;
        }
        trace.error(msgInquiryAbortResponse);
        m_presCtrl->responseInquiry(0, RESULT_ABORTED);
        trace.info(msgInquiryAbortOk);
        m_presCtrl->responseAbortInquiry(ERROR_NONE);
    } else {
        trace.error(msgInquiryAbortNoPointer, m_proxy, m_presCtrl);
    }
    return false;
}

extern const CHBTraceInfo traceInquiryTaskTerminate __asm__("d_09cfbc50");
extern const char msgInquiryTerminateResponse[] __asm__("s_09646b14");
extern const char msgInquiryTerminateAbort[] __asm__("s_09646b78");
extern const char msgInquiryTerminateNoPointer[] __asm__("s_09646bdc");

void CBTTaskInquiry::taskTerminate()
{
    CHBTrace trace(&traceInquiryTaskTerminate);
    if (m_presCtrl && m_proxy) {
        int count = m_presCtrl->discoveredCount();
        trace.error(msgInquiryTerminateResponse, count);
        m_presCtrl->responseInquiry(count, ERROR_GENERAL);
        trace.info(msgInquiryTerminateAbort);
        m_proxy->requestAbortInquiry(AM_USE_UPDATED_LIST);
    } else {
        trace.error(msgInquiryTerminateNoPointer, m_proxy, m_presCtrl);
    }
}

enum { REQUEST_INQUIRY = 3, INQUIRY_STATE_FINISHED = 2 };

extern const CHBTraceInfo traceInquiryProcessEvent __asm__("d_09cfbc44");
extern const char msgInquiryBusy[] __asm__("s_09646c2c");
extern const char msgInquiryBusyAbort[] __asm__("s_09646c90");
extern const char msgInquiryNoPointer[] __asm__("s_09646cf4");
extern const char msgInquiryFound[] __asm__("s_09646d44");
extern const char msgInquiryInvalidCount[] __asm__("s_09646d80");
extern const char msgInquiryAborted[] __asm__("s_09646dd8");
extern const char msgInquiryResponse[] __asm__("s_09646e08");
extern const char msgInquiryAbortedResponse[] __asm__("s_09646e74");
extern const char msgInquiryFailed[] __asm__("s_09646ec4");

bool CBTTaskInquiry::processEvent(const CSGEvent &event)
{
    bool handled = false;
    CHBTrace trace(&traceInquiryProcessEvent);
    switch (event.resultType) {
    case RESULT_REQUEST_BUSY:
        if (event.code == REQUEST_INQUIRY) {
            if (m_presCtrl && m_proxy) {
                trace.error(msgInquiryBusy);
                m_presCtrl->responseInquiry(0, ERROR_GENERAL);
                trace.info(msgInquiryBusyAbort);
                m_proxy->requestAbortInquiry(AM_USE_UPDATED_LIST);
            } else {
                trace.error(msgInquiryNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    case RESULT_TYPE_INFORMATION:
        if (event.code == (int)CODE_INQUIRY_COMPLETE) {
            if (m_presCtrl && m_proxy) {
                register int state asm("r8");
                state = m_proxy->m_inquiryState;
                short count = m_proxy->devicesFound();
                trace.info(msgInquiryFound, count);
                if (state == INQUIRY_STATE_FINISHED) {
                    int result = ERROR_NONE;
                    if (count == -1) {
                        trace.error(msgInquiryInvalidCount);
                        result = ERROR_GENERAL;
                    } else if (m_aborted) {
                        trace.info(msgInquiryAborted);
                        result = state;
                    }
                    count = m_presCtrl->discoveredCount();
                    trace.info(msgInquiryResponse, count, enumName(taskResultNames, result));
                    m_presCtrl->responseInquiry(count, result);
                    if (m_aborted) {
                        trace.info(msgInquiryAbortedResponse);
                        m_presCtrl->responseAbortInquiry(RESULT_ABORTED);
                    }
                } else {
                    trace.error(msgInquiryFailed);
                    m_presCtrl->responseInquiry(0, ERROR_GENERAL);
                }
            } else {
                trace.error(msgInquiryNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    }
    return handled;
}

enum { REQUEST_REMOVE_AUTHENTICATION = 16 };

extern const CHBTraceInfo traceRemoveAuthenticationProcessEvent __asm__("d_09cfbc20");
extern const char msgRemoveAuthenticationBusy[] __asm__("s_096470d4");
extern const char msgRemoveAuthenticationResponse[] __asm__("s_09647144");
extern const char strNotifySuccessFalse[] __asm__("s_096471a8");
extern const char strNotifyFailFalse[] __asm__("s_096471c0");
extern const char msgRemoveAuthenticationNoResponse[] __asm__("s_096471d4");
extern const CEnumName removeAuthenticationResultNames[] __asm__("d_0964a1f8");

bool CBTTaskRemoveAuthentication::processEvent(const CSGEvent &event)
{
    bool handled = false;
    CHBTrace trace(&traceRemoveAuthenticationProcessEvent);
    switch (event.resultType) {
    case RESULT_REQUEST_BUSY:
        if (event.code == REQUEST_REMOVE_AUTHENTICATION) {
            if (m_presCtrl) {
                if (m_notifyFail) {
                    trace.info(msgRemoveAuthenticationBusy, m_address.c_str(), m_name.c_str());
                    m_presCtrl->responseRemoveAuthentication(m_address, m_name, ERROR_GENERAL);
                }
            } else {
                trace.error(msgRemoveAuthenticationTerminateNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    case RESULT_TYPE_INFORMATION:
        if (event.code == (int)CODE_REMOVE_AUTHENTICATION) {
            if (m_presCtrl && m_proxy) {
                int removed = m_proxy->authenticationRemoved();
                if (removed ? m_notifySuccess : m_notifyFail) {
                    int result = removed ? ERROR_NONE : ERROR_GENERAL;
                    trace.info(msgRemoveAuthenticationResponse, m_address.c_str(), m_name.c_str(),
                               enumName(removeAuthenticationResultNames, result));
                    m_presCtrl->responseRemoveAuthentication(m_address, m_name, result);
                } else {
                    trace.info(msgRemoveAuthenticationNoResponse, removed ? strNotifySuccessFalse : strNotifyFailFalse);
                }
                m_presCtrl->removePrioInstance(m_address, 16);
            } else {
                trace.error(msgRemoveAuthenticationTerminateNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    }
    return handled;
}

enum { REQUEST_SWITCH_BT_STATE = 14, SG_BT_STATE_ON = 1 };

extern const CHBTraceInfo traceSwitchBTStateProcessEvent __asm__("d_09cfbbfc");
extern const char msgSwitchBTStateError[] __asm__("s_096473cc");
extern const char msgSwitchBTStateNoPointer[] __asm__("s_0964742c");
extern const char msgSwitchBTStateBusy[] __asm__("s_09647480");
extern const char msgSwitchBTStateResponse[] __asm__("s_096474d8");
extern const CEnumName switchBTStateResultNames[] __asm__("d_0964a1f8");

bool CBTTaskSwitchBTState::processEvent(const CSGEvent &event)
{
    bool handled = false;
    CHBTrace trace(&traceSwitchBTStateProcessEvent);
    switch (event.resultType) {
    case RESULT_TYPE_ERROR:
        if (event.code == (int)CODE_BT_STATE) {
            if (m_presCtrl) {
                trace.error(msgSwitchBTStateError);
                m_presCtrl->responseSwitchBTState(ERROR_GENERAL);
                m_presCtrl->responseEnableBT(ERROR_NONE);
            } else {
                trace.error(msgSwitchBTStateNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
    case RESULT_REQUEST_BUSY:
        if (event.code == REQUEST_SWITCH_BT_STATE) {
            if (m_presCtrl) {
                trace.info(msgSwitchBTStateBusy);
                m_presCtrl->responseSwitchBTState(ERROR_GENERAL);
                m_presCtrl->responseEnableBT(ERROR_NONE);
            } else {
                trace.error(msgSwitchBTStateNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    case RESULT_TYPE_INFORMATION:
        if (event.code == (int)CODE_BT_STATE) {
            if (m_presCtrl && m_proxy) {
                int on = m_proxy->btState() == SG_BT_STATE_ON;
                int result = on ? ERROR_NONE : ERROR_GENERAL;
                if (!on)
                    m_presCtrl->enableSimStateReporting();
                trace.info(msgSwitchBTStateResponse, enumName(switchBTStateResultNames, result));
                m_presCtrl->responseSwitchBTState(result);
                m_presCtrl->responseEnableBT(on);
            } else {
                trace.error(msgSwitchBTStateNoPointer, m_proxy, m_presCtrl);
            }
            handled = true;
        }
        break;
    }
    return handled;
}

extern const char msgAccessibleModeToString[] __asm__("s_09647524");

const char *CBTTaskAccessibleMode::toString()
{
    CHBString s;
    s.format(msgAccessibleModeToString, m_id, enumName(dsiAccessibleModeNames, m_mode));
    return s.c_str();
}

extern const char sourceFileTasksManager[] __asm__("s_096466bc");

int CSGBluetoothDeviceClientBase::requestSetEnabledServices(const CBTSDPRecordList &records)
{
    if (broker())
        return broker()->requestSetEnabledServices(this, records);
    hbAssertFailed(528, sourceFileTasksManager);
    return 0;
}

int CSGBluetoothDeviceClientBase::requestSendHCICommand(const CHBString &command)
{
    if (broker())
        return broker()->requestSendHCICommand(this, command);
    hbAssertFailed(560, sourceFileTasksManager);
    return 0;
}



extern const CHBTraceInfo traceRequestCompleteListTaskStart __asm__("d_09cfbbd8");
extern const char msgRequestCompleteListNoPointer[] __asm__("s_09647750");
extern const char msgRequestCompleteList[] __asm__("s_096477a8");

bool CBTTaskRequestCompleteList::taskStart()
{
    CHBTrace trace(&traceRequestCompleteListTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgRequestCompleteListNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    trace.info(msgRequestCompleteList);
    CSGBluetooth *proxy = m_proxy;
    proxy->requestGetCompleteList(asListener(m_presCtrl));
    return true;
}

extern const CHBTraceInfo traceRemoveAuthenticationTaskStart __asm__("d_09cfbc38");
extern const char msgRemoveAuthenticationNoPointer[] __asm__("s_09646f50");
extern const char msgRemoveAuthenticationStart[] __asm__("s_09646fa8");

bool CBTTaskRemoveAuthentication::taskStart()
{
    CHBTrace trace(&traceRemoveAuthenticationTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgRemoveAuthenticationNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    CBTDevice device(m_address);
    trace.info(msgRemoveAuthenticationStart, device.getAddress().c_str(), m_name.c_str());
    CSGBluetooth *proxy = m_proxy;
    proxy->requestRemoveAuthentication(asListener(m_presCtrl), device);
    return true;
}

extern const CHBTraceInfo traceSwitchBTStateTaskStart __asm__("d_09cfbc14");
extern const char msgSwitchBTStateTaskStartNoPointer[] __asm__("s_09647258");
extern const char msgSwitchBTStateEnable[] __asm__("s_096472bc");

bool CBTTaskSwitchBTState::taskStart()
{
    CHBTrace trace(&traceSwitchBTStateTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgSwitchBTStateTaskStartNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    trace.info(msgSwitchBTStateEnable, m_state ? strTrue : strFalse);
    CSGBluetooth *proxy = m_proxy;
    proxy->requestEnableBluetooth(asListener(m_presCtrl), m_state);
    return true;
}

struct CTaskServiceClass {
    int service;
    int serviceClass;
};

extern const CTaskServiceClass taskServiceClasses[] __asm__("d_0964a248");
extern const CEnumName serviceClassNames[] __asm__("d_0964a2e8");
extern const CHBTraceInfo traceDisconnectServiceTaskStart __asm__("d_09cfbbcc");
extern const char msgDisconnectServiceStartNoPointer[] __asm__("s_09647820");
extern const char msgDisconnectServiceInvalidInstance[] __asm__("s_09647878");
extern const char msgDisconnectServiceCalling[] __asm__("s_096478c0");

static inline int taskServiceClass(const int &service)
{
    const CTaskServiceClass *p = taskServiceClasses;
    while (p->service != 1 && p->service != service)
        p++;
    return p->serviceClass;
}

bool CBTTaskDisconnectService::taskStart()
{
    CHBTrace trace(&traceDisconnectServiceTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgDisconnectServiceStartNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    if (m_address.length())
        m_instance = m_presCtrl->getInstId(m_address, m_service);
    if (!m_instance) {
        trace.error(msgDisconnectServiceInvalidInstance, enumName(taskServiceNames, m_service), m_address.c_str());
        return false;
    }
    int serviceClass = taskServiceClass(m_service);
    trace.info(msgDisconnectServiceCalling, enumName(serviceClassNames, serviceClass), m_instance, m_address.c_str());
    CSGBluetooth *proxy = m_proxy;
    proxy->requestDisconnectService(asListener(m_presCtrl), serviceClass, m_instance);
    return true;
}

extern const CHBTraceInfo traceAcceptServiceTaskStart __asm__("d_09cfbb78");
extern const char msgAcceptServiceTaskStartNoPointer[] __asm__("s_09648878");
extern const char msgAcceptServiceInvalidInstance[] __asm__("s_096488cc");
extern const char msgAcceptServiceCollision[] __asm__("s_09648914");
extern const char strAsrAccept[] __asm__("s_09648964");
extern const char strAsrReject[] __asm__("s_09648970");
extern const char msgAcceptServiceCalling[] __asm__("s_0964897c");

bool CBTTaskAcceptService::taskStart()
{
    CHBTrace trace(&traceAcceptServiceTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgAcceptServiceTaskStartNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    if (!m_instance && m_address.length())
        m_instance = m_presCtrl->getInstId(m_address, m_service);
    if (!m_instance) {
        trace.error(msgAcceptServiceInvalidInstance);
        m_accept = 0;
    }
    if (m_accept) {
        int connected;
        switch (m_service) {
        case 8:
        case 16:
            connected = m_presCtrl->isServiceConnected(m_address, m_service);
            break;
        case 2:
        case 4:
            connected = m_presCtrl->isServiceConnected(6);
            break;
        default:
            connected = m_presCtrl->isServiceConnected(m_service);
            break;
        }
        if (connected) {
            trace.error(msgAcceptServiceCollision, enumName(taskServiceNames, m_service), m_address.c_str());
            m_accept = 0;
        }
    }
    C_09638914_464 *listener;
    CBTDevice device(m_address);
    int serviceClass = taskServiceClass(m_service);
    trace.info(msgAcceptServiceCalling, enumName(taskServiceNames, m_service), m_instance, device.getAddress().c_str(),
               m_accept ? strAsrAccept : strAsrReject);
    m_proxy->requestAnswerServiceRequest((listener = 0, m_presCtrl ? (void)(listener = m_presCtrl) : (void)0, listener), device, serviceClass, m_instance, !m_accept);
    return true;
}

extern const CHBTraceInfo traceInquiryTaskStart __asm__("d_09cfbc68");
extern const char msgInquiryTaskStartNoPointer[] __asm__("s_09646730");
extern const char msgInquiryModeNone[] __asm__("s_0964677c");
extern const char msgInquiryModeNameRequest[] __asm__("s_096467c8");
extern const char msgInquiryModeNameAndProfiles[] __asm__("s_0964681c");
extern const char msgInquiryModeUnspecified[] __asm__("s_09646890");
extern const char msgInquiryResponseError[] __asm__("s_096468fc");
extern const char msgInquiryStart[] __asm__("s_09646958");

enum { IM_NONE, IM_NAME_REQUEST, IM_NAME_AND_PROFILES };

bool CBTTaskInquiry::taskStart()
{
    CHBTrace trace(&traceInquiryTaskStart);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgInquiryTaskStartNoPointer, m_proxy, m_presCtrl);
        return false;
    }
    switch (m_mode) {
    case 1:
        trace.info(msgInquiryModeNone);
        m_proxy->requestSetInquiryMode(IM_NONE);
        break;
    case 2:
        trace.info(msgInquiryModeNameRequest);
        m_proxy->requestSetInquiryMode(IM_NAME_REQUEST);
        break;
    case 3:
    case 4:
        trace.info(msgInquiryModeNameAndProfiles);
        m_proxy->requestSetInquiryMode(IM_NAME_AND_PROFILES);
        break;
    default:
        trace.error(msgInquiryModeUnspecified);
        trace.info(msgInquiryResponseError);
        m_presCtrl->responseInquiry(0, ERROR_GENERAL);
        return false;
    }
    if (!m_responses)
        m_responses = 255;
    trace.info(msgInquiryStart, (unsigned char)m_responses, (unsigned short)m_length);
    CSGBluetooth *proxy = m_proxy;
    proxy->requestStartInquiry(asListener(m_presCtrl), m_responses, m_length);
    return true;
}

struct CTaskServiceUuid {
    int service;
    short uuid;
};

extern const CTaskServiceUuid taskServiceUuids[] __asm__("d_0964a188");
extern const char msgSetSDPRecordToString[] __asm__("s_0964902c");
extern const char fmtSDPRecordEntry[] __asm__("s_09649048");
extern const char strCloseParen[] __asm__("d_09649050");

static inline int uuidService(const unsigned short &uuid)
{
    const CTaskServiceUuid *p = taskServiceUuids;
    while (p->service != 1 && (unsigned short)p->uuid != uuid)
        p++;
    return p->service;
}

const char *CBTTaskSetSDPRecords::toString()
{
    CHBString s;
    s.format(msgSetSDPRecordToString, m_id);
    for (int i = 0; i < m_records.count(); i++) {
        char sign = m_records.at(i).m_4 ? '+' : '-';
        CHBFormatString entry(fmtSDPRecordEntry, sign, enumName(taskServiceNames, uuidService(m_records.at(i).uuid)));
        s.append(entry.c_str());
    }
    s.append(strCloseParen);
    return s.c_str();
}

template void CHBList<CBTTask *>::remove(int first, int last);

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileTasksManager);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void CHBList<CBTTask *>::insert(int index, int n, CBTTask *const *values);

extern const CHBTraceInfo traceConnectServiceProcessEvent __asm__("d_09cfbb84");
extern const CEnumName connectErrorNames[] __asm__("d_0964a2a8");
extern const char msgConnectServiceEventNoPointer[] __asm__("s_09648200");
extern const char msgConnectServiceEventAborted[] __asm__("s_09648258");
extern const char msgConnectServiceEventResponseAborted[] __asm__("s_096482bc");
extern const char msgConnectServiceEventNoResponse[] __asm__("s_09648338");
extern const char msgConnectServiceEventAbortResponseOk[] __asm__("s_09648388");
extern const char msgConnectServiceEventCalling[] __asm__("s_096483f0");
extern const char msgConnectServiceEventResponseError[] __asm__("s_09648474");
extern const char msgConnectServiceEventNoResponseFail[] __asm__("s_096484f0");
extern const char msgConnectServiceEventAbortResponseError[] __asm__("s_09648550");
extern const char msgConnectServiceEventNoResponseResult[] __asm__("s_096485bc");
extern const char msgConnectServiceEventNowAborting[] __asm__("s_09648610");
extern const char msgConnectServiceEventNoRetry[] __asm__("s_0964867c");
extern const char msgConnectServiceEventResponse[] __asm__("s_096486d8");
extern const char msgConnectServiceEventRetry[] __asm__("s_09648748");
extern const char msgConnectServiceEventAbortResponse[] __asm__("s_09648798");
extern const char msgConnectServiceEventSetSecurityMode[] __asm__("s_096487ec");

enum { CODE_SET_SECURITY_MODE = 0xc0000004, CODE_CONNECT_SERVICE = 0x8000000d, REQUEST_CONNECT_SERVICE = 20,
       CONNECT_ERROR_NO_RETRY = 5 };

static inline unsigned short taskServiceUuid(const int &service)
{
    const CTaskServiceUuid *p = taskServiceUuids;
    while (p->service != 1 && p->service != service)
        p++;
    return p->uuid;
}

bool CBTTaskConnectService::processEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceConnectServiceProcessEvent);
    if (!m_proxy || !m_presCtrl) {
        trace.error(msgConnectServiceEventNoPointer, m_proxy, m_presCtrl);
        return true;
    }
    bool handled = false;
    int f = event.code == (int)CODE_SET_SECURITY_MODE || event.code == 8;
    if (f) {
        if (m_36) {
            if (!m_40) {
                trace.warning(msgConnectServiceEventAborted);
                m_presCtrl->handleBTConnection(0, 1);
                if (m_28 || m_32) {
                    trace.info(msgConnectServiceEventResponseAborted, m_address.c_str(), enumName(taskServiceNames, m_service));
                    m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, RESULT_ABORTED);
                } else {
                    trace.info(msgConnectServiceEventNoResponse);
                }
                trace.info(msgConnectServiceEventAbortResponseOk);
                m_presCtrl->responseAbortConnectService(ERROR_NONE);
                m_presCtrl->removePrioInstance(m_address, 16);
                handled = true;
            }
        } else if (!m_44) {
            m_44 = 1;
            CBTDevice device(m_address);
            unsigned short uuid = taskServiceUuid(m_service);
            int serviceClass = taskServiceClass(m_service);
            trace.info(msgConnectServiceEventCalling, device.getAddress().c_str(), uuid,
                       enumName(serviceClassNames, serviceClass), (unsigned char)m_instance);
            C_09638914_464 *listener;
            m_proxy->requestConnectService((listener = 0, m_presCtrl ? (void)(listener = m_presCtrl) : (void)0, listener), device, uuid, serviceClass, m_instance);
        }
    } else {
        switch (event.resultType) {
        case RESULT_REQUEST_BUSY:
            if (!m_40) {
                if (event.code == REQUEST_CONNECT_SERVICE) {
                    m_presCtrl->handleBTConnection(0, 1);
                    if (m_32) {
                        trace.info(msgConnectServiceEventResponseError, m_address.c_str(), enumName(taskServiceNames, m_service));
                        m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, ERROR_GENERAL);
                    } else {
                        trace.info(msgConnectServiceEventNoResponseFail);
                    }
                    if (m_36) {
                        trace.info(msgConnectServiceEventAbortResponseOk);
                        m_presCtrl->responseAbortConnectService(ERROR_NONE);
                    }
                    m_presCtrl->removePrioInstance(m_address, 16);
                    handled = true;
                }
            } else if (event.code == (int)CODE_DISCONNECT_SERVICE) {
                m_presCtrl->handleBTConnection(0, 1);
                if (m_28 || m_32) {
                    trace.info(msgConnectServiceEventResponseAborted, m_address.c_str(), enumName(taskServiceNames, m_service));
                    m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, RESULT_ABORTED);
                } else {
                    trace.info(msgConnectServiceEventNoResponse);
                }
                trace.info(msgConnectServiceEventAbortResponseError);
                m_presCtrl->responseAbortConnectService(ERROR_GENERAL);
                m_presCtrl->removePrioInstance(m_address, 16);
                handled = true;
            }
            break;
        case RESULT_TYPE_INFORMATION:
            if (event.code == (int)CODE_CONNECT_SERVICE) {
                int success = m_proxy->serviceConnected();
                if (m_36) {
                    if (m_28 || m_32) {
                        trace.info(msgConnectServiceEventResponseAborted, m_address.c_str(), enumName(taskServiceNames, m_service));
                        m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, RESULT_ABORTED);
                    } else {
                        trace.info(msgConnectServiceEventNoResponseResult, success ? strNotifySuccessFalse : strNotifyFailFalse);
                    }
                    if (success) {
                        if (!m_40) {
                            m_40 = 1;
                            unsigned char instance = m_presCtrl->getInstId(m_address, m_service);
                            int serviceClass = taskServiceClass(m_service);
                            trace.warning(msgConnectServiceEventNowAborting, enumName(serviceClassNames, serviceClass), instance,
                                          m_address.c_str());
                            CSGBluetooth *proxy = m_proxy;
                            proxy->requestDisconnectService(asListener(m_presCtrl), serviceClass, instance);
                        }
                        handled = false;
                    } else {
                        m_presCtrl->handleBTConnection(0, 1);
                        trace.info(msgConnectServiceEventAbortResponseOk);
                        m_presCtrl->responseAbortConnectService(ERROR_NONE);
                        m_presCtrl->removePrioInstance(m_address, 16);
                        handled = true;
                    }
                } else {
                    int error = m_proxy->connectError();
                    if (!success && m_48) {
                        m_48 = 0;
                        if (error == CONNECT_ERROR_NO_RETRY) {
                            trace.error(msgConnectServiceEventNoRetry, enumName(taskServiceNames, m_service), m_address.c_str(),
                                        enumName(connectErrorNames, error));
                            m_presCtrl->handleBTConnection(success, error);
                            if (success ? m_28 : m_32) {
                                int result = success ? ERROR_NONE : ERROR_GENERAL;
                                trace.info(msgConnectServiceEventResponse, m_address.c_str(), enumName(taskServiceNames, m_service),
                                           enumName(taskResultNames, result));
                                m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, result);
                            }
                            m_presCtrl->removePrioInstance(m_address, 16);
                            handled = true;
                        } else {
                            CBTDevice device(m_address);
                            unsigned short uuid = taskServiceUuid(m_service);
                            int serviceClass = taskServiceClass(m_service);
                            trace.warning(msgConnectServiceEventRetry, enumName(taskServiceNames, m_service), m_address.c_str());
                            trace.info(msgConnectServiceEventCalling, device.getAddress().c_str(), uuid,
                                       enumName(serviceClassNames, serviceClass), (unsigned char)m_instance);
                            C_09638914_464 *listener;
                            m_proxy->requestConnectService((listener = 0, m_presCtrl ? (void)(listener = m_presCtrl) : (void)0, listener), device, uuid, serviceClass, m_instance);
                        }
                    } else if (success ? m_28 : m_32) {
                        int result = success ? ERROR_NONE : ERROR_GENERAL;
                        trace.info(msgConnectServiceEventResponse, m_address.c_str(), enumName(taskServiceNames, m_service),
                                   enumName(taskResultNames, result));
                        m_presCtrl->handleBTConnection(success, error);
                        m_presCtrl->responseConnectService(m_address, CHBString(strEmpty), m_service, result);
                        if (!success)
                            m_presCtrl->removePrioInstance(m_address, 16);
                        handled = true;
                    } else {
                        trace.info(msgConnectServiceEventNoResponseResult, success ? strNotifySuccessFalse : strNotifyFailFalse);
                        m_presCtrl->handleBTConnection(success, error);
                        if (!success)
                            m_presCtrl->removePrioInstance(m_address, 16);
                        handled = true;
                    }
                }
            } else if (m_40 && event.code == (int)CODE_DISCONNECT_SERVICE) {
                int disconnected = m_proxy->serviceDisconnected();
                m_presCtrl->handleBTConnection(0, 1);
                trace.info(msgConnectServiceEventAbortResponse, disconnected ? strResultOk : strErrorGeneral);
                m_presCtrl->responseAbortConnectService(disconnected ? ERROR_NONE : ERROR_GENERAL);
                m_presCtrl->removePrioInstance(m_address, 16);
                handled = true;
            }
            break;
        }
    }
    if (handled && m_proxy->securityMode() == SECURITY_MODE_3) {
        trace.info(msgConnectServiceEventSetSecurityMode);
        m_proxy->requestSetSecurityMode(SM_LEVEL2);
    }
    return handled;
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
extern const char nameTasksManagerProcessEvent[] __asm__("s_09649458");
extern const char nameTasksManagerAppend[] __asm__("s_096494a8");
extern const char nameTasksManagerAbort[] __asm__("s_096494f4");
extern const char nameTasksManagerEndTask[] __asm__("s_09649540");
extern const char nameTasksManagerStartNextTask[] __asm__("s_0964958c");
extern const char nameInquiryTaskStart[] __asm__("s_096495e0");
extern const char nameInquiryTaskAbort[] __asm__("s_0964962c");
extern const char nameInquiryTaskTerminate[] __asm__("s_09649678");
extern const char nameInquiryProcessEvent[] __asm__("s_096496c8");
extern const char nameRemoveAuthenticationTaskStart[] __asm__("s_09649718");
extern const char nameRemoveAuthenticationTaskTerminate[] __asm__("s_09649774");
extern const char nameRemoveAuthenticationProcessEvent[] __asm__("s_096497d4");
extern const char nameSwitchBTStateTaskStart[] __asm__("s_09649830");
extern const char nameSwitchBTStateTaskTerminate[] __asm__("s_09649884");
extern const char nameSwitchBTStateProcessEvent[] __asm__("s_096498dc");
extern const char nameAccessibleModeTaskStart[] __asm__("s_09649934");
extern const char nameUserFriendlyNameTaskStart[] __asm__("s_09649988");
extern const char nameRequestCompleteListTaskStart[] __asm__("s_096499e0");
extern const char nameDisconnectServiceTaskStart[] __asm__("s_09649a38");
extern const char nameDisconnectServiceProcessEvent[] __asm__("s_09649a90");
extern const char nameDisconnectServiceTaskTerminate[] __asm__("s_09649aec");
extern const char nameConnectServiceTaskStart[] __asm__("s_09649b48");
extern const char nameConnectServiceTaskAbort[] __asm__("s_09649b9c");
extern const char nameConnectServiceTaskTerminate[] __asm__("s_09649bf0");
extern const char nameConnectServiceProcessEvent[] __asm__("s_09649c48");
extern const char nameAcceptServiceTaskStart[] __asm__("s_09649ca0");
extern const char nameAcceptServiceTaskTerminate[] __asm__("s_09649cf4");
extern const char nameAcceptServiceProcessEvent[] __asm__("s_09649d4c");
extern const char nameAutopairingTaskStart[] __asm__("s_09649da4");
extern const CHBTraceInfo traceAutopairingTaskAbort __asm__("d_09cfbb48");
extern const char nameAutopairingTaskAbort[] __asm__("s_09649df4");
extern const char nameAutopairingTaskTerminate[] __asm__("s_09649e44");
extern const CHBTraceInfo traceAutopairingProcessEvent __asm__("d_09cfbb30");
extern const char nameAutopairingProcessEvent[] __asm__("s_09649e98");
extern const char nameRestoreFactorySettingsTaskStart[] __asm__("s_09649eec");
extern const char nameSendHCICommandTaskStart[] __asm__("s_09649f48");
extern const char nameSetSDPRecordTaskStart[] __asm__("s_09649f9c");
extern const char nameSetSDPRecordProcessEvent[] __asm__("s_09649ff0");
void staticInit(int initialize, int priority) __asm__("FUN_08806a10");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceTasksManagerProcessEvent, nameTasksManagerProcessEvent);
    if (int c = g)
        traceInfoInit(&traceTasksManagerAppend, nameTasksManagerAppend);
    if (int c = g)
        traceInfoInit(&traceTasksManagerAbort, nameTasksManagerAbort);
    if (int c = g)
        traceInfoInit(&traceTasksManagerEndTask, nameTasksManagerEndTask);
    if (int c = g)
        traceInfoInit(&traceTasksManagerStartNextTask, nameTasksManagerStartNextTask);
    if (int c = g)
        traceInfoInit(&traceInquiryTaskStart, nameInquiryTaskStart);
    if (int c = g)
        traceInfoInit(&traceInquiryTaskAbort, nameInquiryTaskAbort);
    if (int c = g)
        traceInfoInit(&traceInquiryTaskTerminate, nameInquiryTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceInquiryProcessEvent, nameInquiryProcessEvent);
    if (int c = g)
        traceInfoInit(&traceRemoveAuthenticationTaskStart, nameRemoveAuthenticationTaskStart);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceRemoveAuthenticationTaskTerminate, nameRemoveAuthenticationTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceRemoveAuthenticationProcessEvent, nameRemoveAuthenticationProcessEvent);
    if (int c = g)
        traceInfoInit(&traceSwitchBTStateTaskStart, nameSwitchBTStateTaskStart);
    if (int c = g)
        traceInfoInit(&traceSwitchBTStateTaskTerminate, nameSwitchBTStateTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceSwitchBTStateProcessEvent, nameSwitchBTStateProcessEvent);
    if (int c = g)
        traceInfoInit(&traceAccessibleModeTaskStart, nameAccessibleModeTaskStart);
    if (int c = g)
        traceInfoInit(&traceUserFriendlyNameTaskStart, nameUserFriendlyNameTaskStart);
    if (int c = g)
        traceInfoInit(&traceRequestCompleteListTaskStart, nameRequestCompleteListTaskStart);
    if (int c = g)
        traceInfoInit(&traceDisconnectServiceTaskStart, nameDisconnectServiceTaskStart);
    if (int c = g)
        traceInfoInit(&traceDisconnectServiceProcessEvent, nameDisconnectServiceProcessEvent);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceDisconnectServiceTaskTerminate, nameDisconnectServiceTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceConnectServiceTaskStart, nameConnectServiceTaskStart);
    if (int c = g)
        traceInfoInit(&traceConnectServiceTaskAbort, nameConnectServiceTaskAbort);
    if (int c = g)
        traceInfoInit(&traceConnectServiceTaskTerminate, nameConnectServiceTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceConnectServiceProcessEvent, nameConnectServiceProcessEvent);
    if (int c = g)
        traceInfoInit(&traceAcceptServiceTaskStart, nameAcceptServiceTaskStart);
    if (int c = g)
        traceInfoInit(&traceAcceptServiceTaskTerminate, nameAcceptServiceTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceAcceptServiceProcessEvent, nameAcceptServiceProcessEvent);
    if (int c = g)
        traceInfoInit(&traceAutopairingTaskStart, nameAutopairingTaskStart);
    if (int c = g)
        traceInfoInit(&traceAutopairingTaskAbort, nameAutopairingTaskAbort);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAutopairingTaskTerminate, nameAutopairingTaskTerminate);
    if (int c = g)
        traceInfoInit(&traceAutopairingProcessEvent, nameAutopairingProcessEvent);
    if (int c = g)
        traceInfoInit(&traceRestoreFactorySettingsTaskStart, nameRestoreFactorySettingsTaskStart);
    if (int c = g)
        traceInfoInit(&traceSendHCICommandTaskStart, nameSendHCICommandTaskStart);
    if (int c = g)
        traceInfoInit(&traceSetSDPRecordTaskStart, nameSetSDPRecordTaskStart);
    if (int c = g)
        traceInfoInit(&traceSetSDPRecordProcessEvent, nameSetSDPRecordProcessEvent);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceSetSDPRecordProcessEvent);
    if (int c = g)
        traceInfoFini(&traceSetSDPRecordTaskStart);
    if (int c = g)
        traceInfoFini(&traceSendHCICommandTaskStart);
    if (int c = g)
        traceInfoFini(&traceRestoreFactorySettingsTaskStart);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAutopairingProcessEvent);
    if (int c = g)
        traceInfoFini(&traceAutopairingTaskTerminate);
    if (int c = g)
        traceInfoFini(&traceAutopairingTaskAbort);
    if (int c = g)
        traceInfoFini(&traceAutopairingTaskStart);
    if (int c = g)
        traceInfoFini(&traceAcceptServiceProcessEvent);
    if (int c = g)
        traceInfoFini(&traceAcceptServiceTaskTerminate);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAcceptServiceTaskStart);
    if (int c = g)
        traceInfoFini(&traceConnectServiceProcessEvent);
    if (int c = g)
        traceInfoFini(&traceConnectServiceTaskTerminate);
    if (int c = g)
        traceInfoFini(&traceConnectServiceTaskAbort);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceConnectServiceTaskStart);
    if (int c = g)
        traceInfoFini(&traceDisconnectServiceTaskTerminate);
    if (int c = g)
        traceInfoFini(&traceDisconnectServiceProcessEvent);
    if (int c = g)
        traceInfoFini(&traceDisconnectServiceTaskStart);
    if (int c = g)
        traceInfoFini(&traceRequestCompleteListTaskStart);
    if (int c = g)
        traceInfoFini(&traceUserFriendlyNameTaskStart);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAccessibleModeTaskStart);
    if (int c = g)
        traceInfoFini(&traceSwitchBTStateProcessEvent);
    if (int c = g)
        traceInfoFini(&traceSwitchBTStateTaskTerminate);
    if (int c = g)
        traceInfoFini(&traceSwitchBTStateTaskStart);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceRemoveAuthenticationProcessEvent);
    if (int c = g)
        traceInfoFini(&traceRemoveAuthenticationTaskTerminate);
    if (int c = g)
        traceInfoFini(&traceRemoveAuthenticationTaskStart);
    if (int c = g)
        traceInfoFini(&traceInquiryProcessEvent);
    if (int c = g)
        traceInfoFini(&traceInquiryTaskTerminate);
    if (int c = g)
        traceInfoFini(&traceInquiryTaskAbort);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceInquiryTaskStart);
    if (int c = g)
        traceInfoFini(&traceTasksManagerStartNextTask);
    if (int c = g)
        traceInfoFini(&traceTasksManagerEndTask);
    if (int c = g)
        traceInfoFini(&traceTasksManagerAbort);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceTasksManagerAppend);
    if (int c = g)
        traceInfoFini(&traceTasksManagerProcessEvent);
}
