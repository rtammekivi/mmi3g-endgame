/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CTelListIiEC1Ev=0x08099b5c _ZN8CTelListIiED1Ev=0x080728e0 _ZN8CTelListIiE6appendERKi=0x0806dfe8 _ZN8CTelListIiEaSERKS0_=0x0832d5f8 _ZN8CTelListI9CHBStringEC1Ev=0x080642b0 _ZN8CTelListI9CHBStringED1Ev=0x0804d4b0 _ZN8CTelListI9CHBStringE6appendERKS0_=0x08064d54 _ZN8CTelListIiEC1ERKS0_=0x0831b288 _ZN8CTelListI9CHBStringEC1ERKS1_=0x0806c508 _ZN8CTelListI9CHBStringEaSERKS1_=0x080b1208 _ZN8CTelListI9TelBearerEC1Ev=0x084a85ac _ZN8CTelListI9TelBearerEC1ERKS1_=0x084d878c _ZN8CTelListI9TelBearerED1Ev=0x084aae90 _ZN8CTelListI9TelBearerE6appendERKS0_=0x084c39d0 _ZN8CTelListI9TelBearerEaSERKS1_=0x084d8804 _ZN8CTelListI20TelSuppServiceStatusEC1Ev=0x0899b150 _ZN8CTelListI20TelSuppServiceStatusEC1ERKS1_=0x0899b200 _ZN8CTelListI20TelSuppServiceStatusED1Ev=0x0899b24c _ZN8CTelListI20TelSuppServiceStatusE6appendERKS0_=0x0899bf4c _ZN8CTelListI20TelSuppServiceStatusEaSERKS1_=0x0899b9b0 _ZN8CTelListI11TelCLIRModeEC1Ev=0x0899b168 _ZN8CTelListI11TelCLIRModeEC1ERKS1_=0x0899b718 _ZN8CTelListI11TelCLIRModeED1Ev=0x0899b2fc _ZN8CTelListI11TelCLIRModeE6appendERKS0_=0x0899c36c _ZN8CTelListI11TelCLIRModeEaSERKS1_=0x0899ba1c _ZN8CTelListI18TelCallBarringTypeEC1Ev=0x0899b180 _ZN8CTelListI18TelCallBarringTypeEC1ERKS1_=0x0899b864 _ZN8CTelListI18TelCallBarringTypeED1Ev=0x0899b324 _ZN8CTelListI18TelCallBarringTypeE6appendERKS0_=0x0899c0bc _ZN8CTelListI18TelCallBarringTypeEaSERKS1_=0x0899ba88 _ZN8CTelListI20TelCallForwardReasonEC1Ev=0x0899b198 _ZN8CTelListI20TelCallForwardReasonEC1ERKS1_=0x0899b474 _ZN8CTelListI20TelCallForwardReasonED1Ev=0x0899b34c _ZN8CTelListI20TelCallForwardReasonE6appendERKS0_=0x0899c534 _ZN8CTelListI20TelCallForwardReasonEaSERKS1_=0x0899baf4 */

#include "CSuppServicesActionHandlerImpl.h"

void CSuppServicesActionHandlerImpl::clearLists()
{
    m_services->getFSM().setStatus(CTelSuppServiceStatusList());
    m_services->getFSM().setBearers(CTelBearerList());
    m_services->getFSM().setClirModes(CTelCLIRModeList());
    m_services->getFSM().setBarringTypes(CTelCallBarringTypeList());
    m_services->getFSM().setForwardReasons(CTelCallForwardReasonList());
    m_services->getFSM().setNumbers(CTelStringList());
    m_services->getFSM().setNoReplyTimes(CTelIntList());
    m_services->getFSM().setNumberTypes(CTelIntList());
    m_services->getFSM().setUssdTexts(CTelStringList());
    m_services->getFSM().setUssdCodings(CTelIntList());
    m_services->getFSM().setUssdStates(CTelIntList());
}

void CSuppServicesActionHandlerImpl::saveUSSD(const CHBString &text, const int &coding, const int &state)
{
    CTelStringList textList = m_services->getFSM().getUssdTexts();
    CTelIntList codingList = m_services->getFSM().getUssdCodings();
    CTelIntList stateList = m_services->getFSM().getUssdStates();
    textList.append(text);
    codingList.append(coding);
    stateList.append(state);
    m_services->getFSM().setUssdTexts(textList);
    m_services->getFSM().setUssdCodings(codingList);
    m_services->getFSM().setUssdStates(stateList);
}

void CSuppServicesActionHandlerImpl::saveCallBarring(const TelSuppServiceStatus &status, const TelCallBarringType &type, const TelBearer &bearer)
{
    CTelSuppServiceStatusList statusList = m_services->getFSM().getStatus();
    CTelCallBarringTypeList typeList = m_services->getFSM().getBarringTypes();
    CTelBearerList bearerList = m_services->getFSM().getBearers();
    statusList.append(status);
    typeList.append(type);
    bearerList.append(bearer);
    m_services->getFSM().setStatus(statusList);
    m_services->getFSM().setBarringTypes(typeList);
    m_services->getFSM().setBearers(bearerList);
}

void CSuppServicesActionHandlerImpl::saveCallWaiting(const TelSuppServiceStatus &status, const TelBearer &bearer)
{
    if (m_services->getType() == SSTYPE_CALL_WAITING) {
        CTelSuppServiceStatusList statusList(m_services->getFSM().getStatus());
        CTelBearerList bearerList(m_services->getFSM().getBearers());
        statusList.append(status);
        bearerList.append(bearer);
        m_services->getFSM().setStatus(statusList);
        m_services->getFSM().setBearers(bearerList);
    }
}

void CSuppServicesActionHandlerImpl::saveCLIR(const TelSuppServiceStatus &status, const TelCLIRMode &mode)
{
    if (m_services->getType() == SSTYPE_CLIR) {
        CTelSuppServiceStatusList statusList(m_services->getFSM().getStatus());
        CTelCLIRModeList modeList(m_services->getFSM().getClirModes());
        statusList.append(status);
        modeList.append(mode);
        m_services->getFSM().setStatus(statusList);
        m_services->getFSM().setClirModes(modeList);
    }
}

void CSuppServicesActionHandlerImpl::saveCallForwarding(const TelSuppServiceStatus &status, const TelCallForwardReason &reason, const CHBString &number, const int &noReplyTime,
    const TelBearer &bearer, const int &numberType)
{
    if (m_services->getType() == SSTYPE_CALL_FORWARD_UNCONDITIONAL
        || m_services->getType() == SSTYPE_CALL_FORWARD_BUSY
        || m_services->getType() == SSTYPE_CALL_FORWARD_NO_REPLY
        || m_services->getType() == SSTYPE_CALL_FORWARD_NOT_REACHABLE
        || m_services->getType() == SSTYPE_CALL_FORWARD_ALL
        || m_services->getType() == SSTYPE_CALL_FORWARD_ALL_CONDITIONAL) {
        CTelSuppServiceStatusList statusList(m_services->getFSM().getStatus());
        CTelCallForwardReasonList reasonList(m_services->getFSM().getForwardReasons());
        CTelStringList numberList(m_services->getFSM().getNumbers());
        CTelIntList noReplyTimeList(m_services->getFSM().getNoReplyTimes());
        CTelBearerList bearerList(m_services->getFSM().getBearers());
        CTelIntList numberTypeList(m_services->getFSM().getNumberTypes());
        statusList.append(status);
        reasonList.append(reason);
        numberList.append(number);
        noReplyTimeList.append(noReplyTime);
        bearerList.append(bearer);
        numberTypeList.append(numberType);
        m_services->getFSM().setStatus(statusList);
        m_services->getFSM().setForwardReasons(reasonList);
        m_services->getFSM().setNumbers(numberList);
        m_services->getFSM().setNoReplyTimes(noReplyTimeList);
        m_services->getFSM().setBearers(bearerList);
        m_services->getFSM().setNumberTypes(numberTypeList);
    }
}
