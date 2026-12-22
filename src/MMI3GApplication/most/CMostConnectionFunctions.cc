/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN28CHBFunctionPropArrayOfRecordC2Ev=0x080a8040 _ZN28CHBFunctionPropArrayOfRecordD2Ev=0x080a80cc _ZN24CMostConnectionsFunctionC1Ev=0x08ff0030 _ZN33CMostConnectionStatusListFunction8setStateEii=0x08ff02f4 _ZN24CMostConnectionsFunction8setStateEii=0x08ff0624 _ZN29CMostPairedDeviceListFunction10setAddressEiRK16CHBMessageStream=0x08ff0c98 _ZN33CMostConnectionStatusListFunction13createRecordsEh=0x08ff1f6c _ZTV24CMostConnectionsFunction=0x09973438 _ZN24CMostConnectionsFunctionD0Ev=0x08ff10c8 _ZN24CMostConnectionsFunctionD1Ev=0x08ff1298 _ZN24CMostConnectionsFunction5resetEv=0x08ff0a28 _ZN24CMostConnectionsFunction13createRecordsEh=0x08ff210c _ZTV29CMostPairedDeviceListFunction=0x09972ee0 _ZN29CMostPairedDeviceListFunctionD0Ev=0x08ff1460 _ZN29CMostPairedDeviceListFunctionD1Ev=0x08ff15f0 _ZN29CMostPairedDeviceListFunction13createRecordsEh=0x08ff2310 */
#include "CMostConnectionFunctions.h"
#include "CHBParaNumber.h"
#include "CHBParaString.h"
#include "CHBValueParameter.h"

extern const CHBUInt8Range bluetoothRange1 __asm__("d_09d7cdd8");
extern const CHBInt8Range bluetoothRange2 __asm__("d_09d7cdc8");
extern const CHBUInt8Range bluetoothRange3 __asm__("d_09d7ce28");
extern const CHBUInt8Range bluetoothRange4 __asm__("d_09d7ce58");
extern const CHBUInt8Range bluetoothRange5 __asm__("d_09d7ce48");

void CMostConnectionStatusListFunction::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_states.append(new CHBParaUInt8(0, bluetoothRange1));
            m_addresses.append(new CHBParaShortStream(6));
            m_signalLevels.append(new CHBParaInt8(-128, int8Range));
            m_transmitPowers.append(new CHBParaInt8(-30, bluetoothRange2));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_states.at(i));
            m_statusParams.append(m_addresses.at(i));
            m_statusParams.append(m_signalLevels.at(i));
            m_statusParams.append(m_transmitPowers.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CMostConnectionStatusListFunction::setState(int index, int state)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_states.slot(index))->vf40((unsigned char)state)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

CMostConnectionsFunction::CMostConnectionsFunction()
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_196 = 0;
    m_204[0] = 0;
    m_functionId = 0x440;
    m_maxRecords = 6;
    m_recordWidth = 6;
    m_20 = 0x9002;
    m_statusMask.resize(m_maxRecords, 0);
}

CMostConnectionsFunction::~CMostConnectionsFunction()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_states.slot(i);
        m_states.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_connectReasons.slot(i);
        m_connectReasons.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_disconnectReasons.slot(i);
        m_disconnectReasons.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_addresses.slot(i);
        m_addresses.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_profiles.slot(i);
        m_profiles.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_instances.slot(i);
        m_instances.remove(i, i);
        delete parameter;
    }
}

void CMostConnectionsFunction::reset()
{
    vf2c();
    int i;
    for (i = 0; i < m_recordCount; i++)
        m_states.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_connectReasons.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_disconnectReasons.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_addresses.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_profiles.slot(i)->initialize();
    for (i = 0; i < m_recordCount; i++)
        m_instances.slot(i)->initialize();
    m_196 = 0;
}

void CMostConnectionsFunction::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            m_states.append(new CHBParaUInt8(0, bluetoothRange3));
            m_connectReasons.append(new CHBParaUInt8(0, uint8Range));
            m_disconnectReasons.append(new CHBParaUInt8(0, uint8Range));
            m_addresses.append(new CHBParaShortStream(6));
            m_profiles.append(new CHBParaUInt8(0, uint8Range));
            m_instances.append(new CHBParaUInt8(0, uint8Range));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_states.at(i));
            m_statusParams.append(m_connectReasons.at(i));
            m_statusParams.append(m_disconnectReasons.at(i));
            m_statusParams.append(m_addresses.at(i));
            m_statusParams.append(m_profiles.at(i));
            m_statusParams.append(m_instances.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CMostConnectionsFunction::setState(int index, int state)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBValueParameter *>(m_states.slot(index))->vf40((unsigned char)state)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}

CMostPairedDeviceListFunction::~CMostPairedDeviceListFunction()
{
    int i;
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_names.slot(i);
        m_names.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_addresses.slot(i);
        m_addresses.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_deviceClasses.slot(i);
        m_deviceClasses.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_kinds.slot(i);
        m_kinds.remove(i, i);
        delete parameter;
    }
    for (i = m_recordCount - 1; i >= 0; i--) {
        CHBParameter *parameter = m_states.slot(i);
        m_states.remove(i, i);
        delete parameter;
    }
}

void CMostPairedDeviceListFunction::createRecords(unsigned char count)
{
    unsigned records = count;
    int i;
    if (records > m_recordCount && records <= m_maxRecords) {
        for (i = m_recordCount; i < (int)records; i++) {
            CHBParaString *text = new CHBParaString(CHBString(), 248, 0, 0, 0, '?');
            m_names.append(text);
            m_addresses.append(new CHBParaShortStream(6));
            m_deviceClasses.append(new CHBParaShortStream(3));
            m_kinds.append(new CHBParaUInt8(0, bluetoothRange4));
            m_states.append(new CHBParaUInt8(0, bluetoothRange5));
        }
        m_statusParams.reserve(records * m_recordWidth);
        for (i = m_recordCount; i < (int)records; i++) {
            m_statusParams.append(m_names.at(i));
            m_statusParams.append(m_addresses.at(i));
            m_statusParams.append(m_deviceClasses.at(i));
            m_statusParams.append(m_kinds.at(i));
            m_statusParams.append(m_states.at(i));
        }
        m_recordCount = records;
        m_statusMask.resize(records * m_recordWidth, 0);
    }
}

int CMostPairedDeviceListFunction::setAddress(int index, const CHBMessageStream &address)
{
    int changed = 0;
    if (index < m_maxRecords) {
        createRecords(index + 1);
        if (static_cast<CHBParaShortStream *>(m_names.slot(index))->setValue(address)) {
            if (!m_statusMask.isSet(index * m_recordWidth)) {
                m_statusMask.set(index * m_recordWidth);
                changed = 1;
            }
        }
    }
    return changed;
}
