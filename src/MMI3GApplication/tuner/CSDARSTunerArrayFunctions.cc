/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV19CSDARSTunerArrayf11=0x099e1800 _ZN19CSDARSTunerArrayf11C1Ev=0x0920a66c _ZN19CSDARSTunerArrayf11D0Ev=0x0920aa2c _ZN19CSDARSTunerArrayf11D1Ev=0x0920ac18 _ZN19CSDARSTunerArrayf115resetEv=0x0920a858 _ZN19CSDARSTunerArrayf1113createRecordsEh=0x0920b274 _ZTV19CSDARSTunerArray414=0x099e171c _ZN19CSDARSTunerArray414C1Ev=0x0920a770 _ZN19CSDARSTunerArray414D0Ev=0x0920adfc _ZN19CSDARSTunerArray414D1Ev=0x0920af20 _ZN19CSDARSTunerArray4145resetEv=0x0920a980 _ZN19CSDARSTunerArray41413createRecordsEh=0x0920b4e4 */
#include "CSDARSTunerArrayFunctions.h"
#include "CHBMOSTConfigManager.h"
#include "CHBParaNumber.h"
#include "CHBParaString.h"

CHBString decodeTunerText(const char *text, int size) __asm__("FUN_08c7ac40");
extern const CHBUInt8Range sdarsRange1 __asm__("d_09d83218");

CSDARSTunerArrayf11::CSDARSTunerArrayf11() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0xf11;
    m_maxRecords = 224;
    m_recordWidth = 6;
    m_dynamic = 1;
    m_flags = 0x1000;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CSDARSTunerArrayf11::~CSDARSTunerArrayf11()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column0.slot(i);
        m_column0.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column1.slot(i);
        m_column1.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column2.slot(i);
        m_column2.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column3.slot(i);
        m_column3.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column4.slot(i);
        m_column4.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column5.slot(i);
        m_column5.remove(i, i);
        delete parameter;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CSDARSTunerArrayf11::reset()
{
    CHBLogFuncPropArrayOfRecord::reset();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_column0.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column1.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column2.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column3.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column4.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column5.slot(i)->initialize();
}

void CSDARSTunerArrayf11::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, uint8Range));
            m_column1.append(new CHBParaUInt8(0, uint8Range));
            CHBParaString *text2 = new CHBParaString(CHBString(), 8, 0, decodeTunerText, 0, '?');
            m_column2.append(text2);
            CHBParaString *text3 = new CHBParaString(CHBString(), 36, 0, decodeTunerText, 0, '?');
            m_column3.append(text3);
            m_column4.append(new CHBParaUInt8(0, sdarsRange1));
            m_column5.append(new CHBParaUInt8(0, uint8Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
            m_statusParams.append(m_column3.at(i));
            m_statusParams.append(m_column4.at(i));
            m_statusParams.append(m_column5.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}

CSDARSTunerArray414::CSDARSTunerArray414() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x414;
    m_maxRecords = 52;
    m_recordWidth = 3;
    m_dynamic = 1;
    m_flags = 0x1000;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CSDARSTunerArray414::~CSDARSTunerArray414()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column0.slot(i);
        m_column0.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column1.slot(i);
        m_column1.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column2.slot(i);
        m_column2.remove(i, i);
        delete parameter;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CSDARSTunerArray414::reset()
{
    CHBLogFuncPropArrayOfRecord::reset();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_column0.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column1.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column2.slot(i)->initialize();
}

void CSDARSTunerArray414::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, uint8Range));
            CHBParaString *text1 = new CHBParaString(CHBString(), 8, 0, decodeTunerText, 0, '?');
            m_column1.append(text1);
            CHBParaString *text2 = new CHBParaString(CHBString(), 36, 0, decodeTunerText, 0, '?');
            m_column2.append(text2);
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}
