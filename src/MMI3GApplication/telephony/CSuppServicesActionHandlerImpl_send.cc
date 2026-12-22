/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIiED1Ev=0x080728e0 _ZN8CTelListI9CHBStringED1Ev=0x0804d4b0 _ZN8CTelListIiEC1ERKS0_=0x0831b288 _ZN8CTelListI9CHBStringEC1ERKS1_=0x0806c508 _ZN8CTelListI9TelBearerEC1ERKS1_=0x084d878c _ZN8CTelListI9TelBearerED1Ev=0x084aae90 _ZN8CTelListI20TelSuppServiceStatusEC1ERKS1_=0x0899b200 _ZN8CTelListI20TelSuppServiceStatusED1Ev=0x0899b24c _ZN8CTelListI11TelCLIRModeEC1ERKS1_=0x0899b718 _ZN8CTelListI11TelCLIRModeED1Ev=0x0899b2fc _ZN8CTelListI18TelCallBarringTypeEC1ERKS1_=0x0899b864 _ZN8CTelListI18TelCallBarringTypeED1Ev=0x0899b324 _ZN8CTelListI20TelCallForwardReasonEC1ERKS1_=0x0899b474 _ZN8CTelListI20TelCallForwardReasonED1Ev=0x0899b34c */

#include "CSuppServicesActionHandlerImpl.h"

void CSuppServicesActionHandlerImpl::sendResult()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    m_services->sendResult(result, reason, handle, m_services->getServiceCode());
}

void CSuppServicesActionHandlerImpl::sendStatus()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    CTelSuppServiceStatusList status(m_services->getFSM().getStatus());
    m_services->sendStatus(result, reason, handle, status, m_services->getServiceCode());
}

void CSuppServicesActionHandlerImpl::sendCallWaiting()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    CTelSuppServiceStatusList status(m_services->getFSM().getStatus());
    CTelBearerList bearers(m_services->getFSM().getBearers());
    m_services->sendCallWaiting(result, reason, handle, status, bearers, m_services->getServiceCode());
}

void CSuppServicesActionHandlerImpl::sendUSSD()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    CTelStringList texts(m_services->getFSM().getUssdTexts());
    CTelIntList codings(m_services->getFSM().getUssdCodings());
    CTelIntList states(m_services->getFSM().getUssdStates());
    m_services->sendUSSD(result, reason, handle, texts, codings, states, m_services->getServiceCode());
}

void CSuppServicesActionHandlerImpl::sendCallForwarding()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    CTelSuppServiceStatusList status(m_services->getFSM().getStatus());
    CTelCallForwardReasonList reasons(m_services->getFSM().getForwardReasons());
    CTelStringList numbers(m_services->getFSM().getNumbers());
    CTelIntList noReplyTimes(m_services->getFSM().getNoReplyTimes());
    CTelBearerList bearers(m_services->getFSM().getBearers());
    CTelIntList numberTypes(m_services->getFSM().getNumberTypes());
    m_services->sendCallForwarding(result, reason, handle, status, reasons, numbers, noReplyTimes, bearers, numberTypes, m_services->getServiceCode());
}

void CSuppServicesActionHandlerImpl::sendCLIR()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    CTelSuppServiceStatusList status(m_services->getFSM().getStatus());
    CTelCLIRModeList modes(m_services->getFSM().getClirModes());
    m_services->sendCLIR(result, reason, handle, status, modes, m_services->getServiceCode());
}

void CSuppServicesActionHandlerImpl::sendCallBarring()
{
    const int &result = m_services->getResult();
    const int &reason = m_services->getReason();
    int handle = m_services->m_fsm.m_handle;
    CTelSuppServiceStatusList status(m_services->getFSM().getStatus());
    CTelCallBarringTypeList types(m_services->getFSM().getBarringTypes());
    CTelBearerList bearers(m_services->getFSM().getBearers());
    m_services->sendCallBarring(result, reason, handle, status, types, bearers, m_services->getServiceCode());
}
