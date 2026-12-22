/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV18CBluetoothArrayc11=0x09975080 _ZN18CBluetoothArrayc11C1Ev=0x08ff94f4 _ZN18CBluetoothArrayc11D0Ev=0x08ff9aec _ZN18CBluetoothArrayc11D1Ev=0x08ff9c50 _ZN18CBluetoothArrayc115resetEv=0x08ff97f0 _ZN18CBluetoothArrayc1113createRecordsEh=0x08ffa9f4 _ZTV18CBluetoothArray440=0x09974710 _ZN18CBluetoothArray440C1Ev=0x08ff95e8 _ZN18CBluetoothArray440D0Ev=0x08ff9dac _ZN18CBluetoothArray440D1Ev=0x08ff9f98 _ZN18CBluetoothArray4405resetEv=0x08ff98c4 _ZN18CBluetoothArray44013createRecordsEh=0x08ffabac _ZTV18CBluetoothArray220=0x099741f8 _ZN18CBluetoothArray220C1Ev=0x08ff96ec _ZN18CBluetoothArray220D0Ev=0x08ffa17c _ZN18CBluetoothArray220D1Ev=0x08ffa324 _ZN18CBluetoothArray2205resetEv=0x08ff99ec _ZN18CBluetoothArray22013createRecordsEh=0x08ffadc4 */
#include "CBluetoothArrayFunctions.h"
#include "CHBMOSTConfigManager.h"
#include "CHBParaNumber.h"
#include "CHBParaString.h"

extern const CHBUInt8Range bluetoothRange1 __asm__("d_09d7ce98");
extern const CHBInt8Range bluetoothRange2 __asm__("d_09d7ce88");
extern const CHBUInt8Range bluetoothRange3 __asm__("d_09d7cee8");
extern const CHBUInt8Range bluetoothRange4 __asm__("d_09d7cf18");
extern const CHBUInt8Range bluetoothRange5 __asm__("d_09d7cf08");

CBluetoothArrayc11::CBluetoothArrayc11() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 0;
    m_20 = 0;
    m_functionId = 0xc11;
    m_maxRecords = 10;
    m_recordWidth = 4;
    m_dynamic = 0;
    m_flags = 0x9002;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CBluetoothArrayc11::~CBluetoothArrayc11()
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
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CBluetoothArrayc11::reset()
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
}

void CBluetoothArrayc11::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, bluetoothRange1));
            m_column1.append(new CHBParaShortStream(6));
            m_column2.append(new CHBParaInt8(-128, int8Range));
            m_column3.append(new CHBParaInt8(-30, bluetoothRange2));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
            m_statusParams.append(m_column3.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}

CBluetoothArray440::CBluetoothArray440() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x440;
    m_maxRecords = 6;
    m_recordWidth = 6;
    m_dynamic = 1;
    m_flags = 0x9002;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CBluetoothArray440::~CBluetoothArray440()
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

void CBluetoothArray440::reset()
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

void CBluetoothArray440::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_column0.append(new CHBParaUInt8(0, bluetoothRange3));
            m_column1.append(new CHBParaUInt8(0, uint8Range));
            m_column2.append(new CHBParaUInt8(0, uint8Range));
            m_column3.append(new CHBParaShortStream(6));
            m_column4.append(new CHBParaUInt8(0, uint8Range));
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

CBluetoothArray220::CBluetoothArray220() : CHBLogFuncPropArrayOfRecord(CHBMOSTConfigManager::instance()->defaultConfig())
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x220;
    m_maxRecords = 64;
    m_recordWidth = 5;
    m_dynamic = 1;
    m_flags = 0x9002;
    m_setMask.resize(m_maxRecords, 0);
    m_getMask.resize(m_maxRecords, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CBluetoothArray220::~CBluetoothArray220()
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
    CHBMOSTConfigManager::instance()->release(m_config);
}

void CBluetoothArray220::reset()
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
}

void CBluetoothArray220::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            CHBParaString *text0 = new CHBParaString(CHBString(), 248, 0, 0, 0, '?');
            m_column0.append(text0);
            m_column1.append(new CHBParaShortStream(6));
            m_column2.append(new CHBParaShortStream(3));
            m_column3.append(new CHBParaUInt8(0, bluetoothRange4));
            m_column4.append(new CHBParaUInt8(0, bluetoothRange5));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_column0.at(i));
            m_statusParams.append(m_column1.at(i));
            m_statusParams.append(m_column2.at(i));
            m_statusParams.append(m_column3.at(i));
            m_statusParams.append(m_column4.at(i));
        }
        m_recordCount = records;
        m_getMask.resize(records * m_recordWidth, 0);
        m_setMask.resize(records * m_recordWidth, 0);
    }
}
