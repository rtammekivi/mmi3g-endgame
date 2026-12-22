/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV17CTIMTunerArray402=0x099e1fdc _ZN17CTIMTunerArray402C1Ev=0x0920cde8 _ZN17CTIMTunerArray402D0Ev=0x0920d394 _ZN17CTIMTunerArray402D1Ev=0x0920d478 _ZN17CTIMTunerArray4025resetEv=0x0920d0bc _ZN17CTIMTunerArray40213createRecordsEh=0x0920dea4 _ZTV17CTIMTunerArray400=0x099e1ef8 _ZN17CTIMTunerArray400C1Ev=0x0920cebc _ZN17CTIMTunerArray400D0Ev=0x0920d554 _ZN17CTIMTunerArray400D1Ev=0x0920d678 _ZN17CTIMTunerArray4005resetEv=0x0920d13c _ZN17CTIMTunerArray40013createRecordsEh=0x0920dfe8 _ZTV17CTIMTunerArray201=0x099e1d80 _ZN17CTIMTunerArray201C1Ev=0x0920cf9c _ZN17CTIMTunerArray201D0Ev=0x0920d794 _ZN17CTIMTunerArray201D1Ev=0x0920da5c _ZN17CTIMTunerArray2015resetEv=0x0920d1e8 _ZN17CTIMTunerArray20113createRecordsEh=0x0920e22c */
#include "CTIMTunerArrayFunctions.h"
#include "CHBMOSTConfigManager.h"
#include "CHBParaNumber.h"
#include "CHBParaString.h"

extern const CHBUInt8Range timRange1 __asm__("d_09d832b8");
extern const CHBUInt8Range timRange2 __asm__("d_09d832a8");
extern const CHBUInt8Range timRange3 __asm__("d_09d83298");
extern const CHBUInt8Range timRange4 __asm__("d_09d83358");
extern const CHBUInt8Range timRange5 __asm__("d_09d83348");
extern const CHBUInt8Range timRange6 __asm__("d_09d83338");
extern const CHBUInt8Range timRange7 __asm__("d_09d83328");

CTIMTunerArray402::CTIMTunerArray402() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x402;
    m_maxRecords = 9;
    m_recordWidth = 2;
    m_dynamic = 1;
    m_flags = 0x1000;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CTIMTunerArray402::~CTIMTunerArray402()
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
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CTIMTunerArray402::reset()
{
    CHBLogFuncPropArrayOfRecord::reset();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_column0.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column1.slot(i)->initialize();
}

void CTIMTunerArray402::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, uint8Range));
            m_column1.append(new CHBParaUInt32(0, uint32Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}

CTIMTunerArray400::CTIMTunerArray400() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 0;
    m_20 = 0;
    m_functionId = 0x400;
    m_maxRecords = 2;
    m_recordWidth = 3;
    m_dynamic = 1;
    m_flags = 0x9007;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CTIMTunerArray400::~CTIMTunerArray400()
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

void CTIMTunerArray400::reset()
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

void CTIMTunerArray400::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, timRange1));
            m_column1.append(new CHBParaUInt8(0, timRange2));
            m_column2.append(new CHBParaUInt8(0, timRange3));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
        }
        m_setParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_setParams.append(m_column0.at(i));
            m_setParams.append(m_column1.at(i));
            m_setParams.append(m_column2.at(i));
        }
        m_setGetParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_setGetParams.append(m_column0.at(i));
            m_setGetParams.append(m_column1.at(i));
            m_setGetParams.append(m_column2.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}

CTIMTunerArray201::CTIMTunerArray201() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x201;
    m_maxRecords = 9;
    m_recordWidth = 9;
    m_dynamic = 1;
    m_flags = 0x9002;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CTIMTunerArray201::~CTIMTunerArray201()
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
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column6.slot(i);
        m_column6.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column7.slot(i);
        m_column7.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column8.slot(i);
        m_column8.remove(i, i);
        delete parameter;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CTIMTunerArray201::reset()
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
    for (i = 0; i < m_recordCount; i++)
        m_column6.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column7.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column8.slot(i)->initialize();
}

void CTIMTunerArray201::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, uint8Range));
            m_column1.append(new CHBParaUInt16(0, uint16Range));
            m_column2.append(new CHBParaUInt8(0, timRange4));
            m_column3.append(new CHBParaUInt8(0, timRange4));
            m_column4.append(new CHBParaUInt8(0, timRange5));
            m_column5.append(new CHBParaUInt8(0, timRange6));
            m_column6.append(new CHBParaUInt8(0, timRange7));
            m_column7.append(new CHBParaUInt16(0, uint16Range));
            CHBParaString *text8 = new CHBParaString(CHBString(), 10, 0, 0, 0, '?');
            m_column8.append(text8);
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
            m_statusParams.append(m_column3.at(i));
            m_statusParams.append(m_column4.at(i));
            m_statusParams.append(m_column5.at(i));
            m_statusParams.append(m_column6.at(i));
            m_statusParams.append(m_column7.at(i));
            m_statusParams.append(m_column8.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}
