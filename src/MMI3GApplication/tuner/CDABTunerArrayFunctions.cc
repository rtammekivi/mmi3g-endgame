/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV17CDABTunerArrayf12=0x099e039c _ZN17CDABTunerArrayf12C1Ev=0x091fdc88 _ZN17CDABTunerArrayf12D0Ev=0x091ff9f4 _ZN17CDABTunerArrayf12D1Ev=0x091ffd7c _ZN17CDABTunerArrayf125resetEv=0x091fdec8 _ZN17CDABTunerArrayf1213createRecordsEh=0x092009e4 _ZTV17CDABTunerArrayf06=0x099e00d8 _ZN17CDABTunerArrayf06C1Ev=0x091fddc0 _ZN17CDABTunerArrayf06D0Ev=0x092000fc _ZN17CDABTunerArrayf06D1Ev=0x09200338 _ZN17CDABTunerArrayf065resetEv=0x091fe100 _ZN17CDABTunerArrayf0613createRecordsEh=0x09200d58 */
#include "CDABTunerArrayFunctions.h"
#include "CHBMOSTConfigManager.h"
#include "CHBParaNumber.h"
#include "CHBParaString.h"

CDABTunerArrayf12::CDABTunerArrayf12() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0xf12;
    m_maxRecords = 4;
    m_recordWidth = 12;
    m_dynamic = 0;
    m_flags = 0x1000;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CDABTunerArrayf12::~CDABTunerArrayf12()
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
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column9.slot(i);
        m_column9.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column10.slot(i);
        m_column10.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_column11.slot(i);
        m_column11.remove(i, i);
        delete parameter;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CDABTunerArrayf12::reset()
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
    for (i = 0; i < m_recordCount; i++)
        m_column9.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column10.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_column11.slot(i)->initialize();
}

void CDABTunerArrayf12::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt32(0, uint32Range));
            m_column1.append(new CHBParaUInt32(0, uint32Range));
            m_column2.append(new CHBParaUInt32(0, uint32Range));
            m_column3.append(new CHBParaUInt32(0, uint32Range));
            m_column4.append(new CHBParaUInt32(0, uint32Range));
            m_column5.append(new CHBParaUInt32(0, uint32Range));
            m_column6.append(new CHBParaUInt32(0, uint32Range));
            m_column7.append(new CHBParaUInt32(0, uint32Range));
            m_column8.append(new CHBParaUInt32(0, uint32Range));
            m_column9.append(new CHBParaUInt32(0, uint32Range));
            m_column10.append(new CHBParaUInt32(0, uint32Range));
            m_column11.append(new CHBParaUInt32(0, uint32Range));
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
            m_statusParams.append(m_column9.at(i));
            m_statusParams.append(m_column10.at(i));
            m_statusParams.append(m_column11.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}

CDABTunerArrayf06::CDABTunerArrayf06() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0xf06;
    m_maxRecords = 2;
    m_recordWidth = 7;
    m_dynamic = 1;
    m_flags = 0x1000;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CDABTunerArrayf06::~CDABTunerArrayf06()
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
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CDABTunerArrayf06::reset()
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
}

void CDABTunerArrayf06::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt32(0, uint32Range));
            m_column1.append(new CHBParaUInt8(0, uint8Range));
            m_column2.append(new CHBParaUInt8(0, uint8Range));
            m_column3.append(new CHBParaUInt8(0, uint8Range));
            m_column4.append(new CHBParaUInt8(0, uint8Range));
            m_column5.append(new CHBParaUInt8(0, uint8Range));
            m_column6.append(new CHBParaInt8(-128, int8Range));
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
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}
