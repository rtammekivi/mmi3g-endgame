/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CByteListC1Ev=0x08085636 _ZN9CByteListC1Ei=0x081b5dbc _ZN9CByteListD1Ev=0x0808588c */
#include "CMOSTInfoPresCtrl.h"

extern const CHBTraceInfo traceCheckForResponse __asm__("d_09d01a48");
extern const CHBTraceInfo traceReadString __asm__("d_09d01a54");
extern const char textNotAvailable[] __asm__("s_096a6364");

void *copyMemory(void *to, const void *from, unsigned size) __asm__("FUN_08049910");

void CMOSTInfoPresCtrl::checkForResponse()
{
    CHBTrace trace(&traceCheckForResponse);
    unsigned char i;
    for (i = 0; i < PART_COUNT; i++) {
        if (!m_received[i])
            return;
    }
    int result;
    if (m_valid)
        result = 2;
    else
        result = 1;
    CByteList data;
    unsigned char bytes[45];
    fillMemory(bytes, 0, sizeof(bytes));
    unsigned char length = m_partNumber.length() > 10 ? 11 : m_partNumber.length();
    copyMemory(bytes, m_partNumber.text(), length);
    bytes[11] = ' ';
    length = m_softwareVersion.length() > 3 ? 4 : m_softwareVersion.length();
    copyMemory(bytes + 12, m_softwareVersion.text(), length);
    length = m_hardwareVersion.length() > 15 ? 16 : m_hardwareVersion.length();
    copyMemory(bytes + 26, m_hardwareVersion.text(), length);
    for (i = 42; i < m_versionData.size() + 42 && i < sizeof(bytes); i++)
        bytes[i] = m_versionData.at(i - 42);
    data.insert(0, sizeof(bytes), bytes);
    for (i = 0; i < sizeof(bytes); i++) {
    }
    responseDeviceInfo(result, ownDevice, ownInstance, DEVICE_VERSION, data);
    for (i = 0; i < PART_COUNT; i++)
        m_received[i] = 0;
    m_valid = 1;
}

void CMOSTInfoPresCtrl::processReadString()
{
    CHBTrace trace(&traceReadString);
    const CPersistenceBroker *broker = m_persistence;
    int nameSpaceValidity = broker->m_nameSpaceValidity;
    const int &nameSpace = broker->m_nameSpace;
    int keyValidity = broker->m_keyValidity;
    const long long &key = broker->m_key;
    int resultValidity = broker->m_resultValidity;
    const int &result = broker->m_result;
    int validity;
    int valueValidity = broker->m_stringValidity;
    const CHBString &value = broker->m_string;
    if (nameSpaceValidity == 2)
        if (keyValidity == 2)
            if (resultValidity == 2)
                if ((validity = valueValidity) == 2)
                {
        switch (nameSpace) {
        case 1:
            switch (key) {
            case 0x1006:
                m_received[1] = 1;
                if (result == 0) {
                    m_softwareVersion = value;
                } else {
                    m_valid = 0;
                    m_softwareVersion = textNotAvailable;
                }
                checkForResponse();
                break;
            case 0x5002e:
                m_received[0] = 1;
                if (result == 0) {
                    m_partNumber = value;
                } else {
                    m_valid = 0;
                    m_partNumber = textNotAvailable;
                }
                checkForResponse();
                break;
            }
            break;
        case 3:
            if (key == 0x11000c) {
                m_received[2] = 1;
                if (result == 0) {
                    m_hardwareVersion = value;
                } else {
                    m_valid = 0;
                    m_hardwareVersion = textNotAvailable;
                }
                checkForResponse();
            }
            break;
        }
    }
}
