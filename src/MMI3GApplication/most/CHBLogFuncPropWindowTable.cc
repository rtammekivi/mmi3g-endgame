/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CHBParaTagC1EiPKv=0x0809cc98 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN18CHBParameterColumnC1Ev=0x08098974 _ZN18CHBParameterColumnD1Ev=0x0805f374 _ZTV25CHBLogFuncPropWindowTable=0x0980898c _ZN25CHBLogFuncPropWindowTableC1Ev=0x08c80824 _ZN25CHBLogFuncPropWindowTableD0Ev=0x08c80af4 _ZN25CHBLogFuncPropWindowTableD1Ev=0x08c80c18 _ZN25CHBLogFuncPropWindowTable5resetEv=0x08c807a4 */
#include "CHBLogFuncPropWindowTable.h"
#include "CHBMOSTConfigManager.h"
#include "CHBParaTag.h"

extern const int tagRange __asm__("d_09a6b9f8");

void resetProperty(CHBLogFuncProperty *property) __asm__("FUN_08c6d80c");

void CHBLogFuncPropWindowTable::reset()
{
    resetProperty(this);
    for (int i = 0; i < m_maxRecords; i++) {
        m_first.at(i)->initialize();
        m_second.at(i)->initialize();
        m_third.at(i)->initialize();
    }
}

CHBLogFuncPropWindowTable::CHBLogFuncPropWindowTable()
    : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0))
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 148;
    m_maxRecords = 255;
    m_recordCount = 255;
    m_recordWidth = 3;
    m_dynamic = 1;
    for (int i = 0; i < m_maxRecords; i++) {
        CHBParameter *first = new CHBParaTag(0, &tagRange);
        m_first.append(first);
        CHBParameter *second = new CHBParaTag(0, &tagRange);
        m_second.append(second);
        CHBParameter *third = new CHBParaTag(0, &tagRange);
        m_third.append(third);
    }
    m_flags = SUPPORTS_ERROR | SUPPORTS_STATUS | SUPPORTS_GET;
    for (int i = 0; i < m_maxRecords; i++) {
        m_statusParams.append(m_first.at(i));
        m_statusParams.append(m_second.at(i));
        m_statusParams.append(m_third.at(i));
    }
    m_getMask.resize(m_maxRecords * m_recordWidth, 0);
}

CHBLogFuncPropWindowTable::~CHBLogFuncPropWindowTable()
{
    int i;
    for (i = m_maxRecords - 1; i >= 0; i--) {
        CHBParameter *parameter = m_first.at(i);
        m_first.remove(i, i);
        delete parameter;
    }
    for (i = m_maxRecords - 1; i >= 0; i--) {
        CHBParameter *parameter = m_second.at(i);
        m_second.remove(i, i);
        delete parameter;
    }
    for (i = m_maxRecords - 1; i >= 0; i--) {
        CHBParameter *parameter = m_third.at(i);
        m_third.remove(i, i);
        delete parameter;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}
