/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */

#include "CHBProxy.h"

class CAMFMTunerStation {
public:
    CAMFMTunerStation &operator=(const CAMFMTunerStation &other) __asm__("FUN_08445f48");

private:
    char m_0[52];
};

class CAMFMTunerStationList {
public:
    CAMFMTunerStationList &operator=(const CAMFMTunerStationList &other) __asm__("FUN_08446a04");

private:
    char m_0[60];
};

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    char m_0[4];
};

class CAMFMTunerInfoList {
public:
    CAMFMTunerInfoList &operator=(const CAMFMTunerInfoList &other) __asm__("FUN_08446a44");

private:
    char m_0[64];
};

class CAMFMTunerRadioText {
public:
    CAMFMTunerRadioText &operator=(const CAMFMTunerRadioText &other) __asm__("FUN_08446024");

private:
    char m_0[20];
};

class CAMFMTunerProgram {
public:
    CAMFMTunerProgram &operator=(const CAMFMTunerProgram &other) __asm__("FUN_08445dd0");

private:
    char m_0[80];
};

class CHDTunerStation {
public:
    CHDTunerStation &operator=(const CHDTunerStation &other) __asm__("FUN_08f6cbc8");

private:
    char m_0[8];
};

struct CAMFMTunerFlags {
    char m_0[5];
};

class CHDTunerInfo {
public:
    CHDTunerInfo &operator=(const CHDTunerInfo &other) __asm__("FUN_08f6cf30");

private:
    char m_0[48];
};

class CSGAMFMTunerProxyData {
public:
    const CAMFMTunerStation &station() const { return m_station; }
    const int &value152() const { return m_value152; }
    const int &value156() const { return m_value156; }
    const CAMFMTunerStationList &stations() const { return m_stations; }
    const int &value220() const { return m_value220; }
    const char &value224() const { return m_value224; }
    const char &value225() const { return m_value225; }
    const CHBString &text() const { return m_text; }
    const CAMFMTunerStationList &presets() const { return m_presets; }
    const CAMFMTunerInfoList &infos() const { return m_infos; }
    const CAMFMTunerRadioText &radioText() const { return m_radioText; }
    const int &value376() const { return m_value376; }
    const short &value380() const { return m_value380; }
    const CAMFMTunerProgram &program() const { return m_program; }
    const int &value464() const { return m_value464; }
    const CHDTunerStation &hdStation() const { return m_hdStation; }
    const CAMFMTunerFlags &flags() const { return m_flags; }
    const short &value484() const { return m_value484; }
    const int &value488() const { return m_value488; }
    const CHDTunerInfo &hdInfo() const { return m_hdInfo; }
    const int &value540() const { return m_value540; }

private:
    CAMFMTunerStation m_station;
    int m_value152;
    int m_value156;
    CAMFMTunerStationList m_stations;
    int m_value220;
    char m_value224;
    char m_value225;
    char m_126[2];
    CHBString m_text;
    CAMFMTunerStationList m_presets;
    CAMFMTunerInfoList m_infos;
    CAMFMTunerRadioText m_radioText;
    int m_value376;
    short m_value380;
    char m_282[2];
    CAMFMTunerProgram m_program;
    int m_value464;
    CHDTunerStation m_hdStation;
    CAMFMTunerFlags m_flags;
    char m_381[3];
    short m_value484;
    int m_value488;
    CHDTunerInfo m_hdInfo;
    int m_value540;
};

class CSGAMFMTunerProxyMessage : public CHBProxyMessage {
public:
    const CSGAMFMTunerProxyData &data() const { return m_data; }

private:
    CSGAMFMTunerProxyData m_data;
};

class CSGAMFMTunerProxy : public CHBProxy {
public:
    void handleMessage(const CSGAMFMTunerProxyMessage &message) __asm__("FUN_08faf5f8");

private:
    CAMFMTunerStation m_station;
    int m_value152;
    int m_value156;
    CAMFMTunerStationList m_stations;
    int m_value220;
    char m_value224;
    char m_value225;
    char m_226[2];
    CHBString m_text;
    CAMFMTunerStationList m_presets;
    CAMFMTunerInfoList m_infos;
    CAMFMTunerRadioText m_radioText;
    int m_value376;
    short m_value380;
    char m_382[2];
    CAMFMTunerProgram m_program;
    int m_value464;
    CHDTunerStation m_hdStation;
    CAMFMTunerFlags m_flags;
    char m_481[3];
    short m_value484;
    int m_value488;
    CHDTunerInfo m_hdInfo;
    int m_value540;
};

void CSGAMFMTunerProxy::handleMessage(const CSGAMFMTunerProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_station = message.data().station();
                break;
            case 0xc0000001:
                m_value152 = message.data().value152();
                break;
            case 0xc0000002:
                m_value156 = message.data().value156();
                break;
            case 0xc0000003:
                m_stations = message.data().stations();
                break;
            case 0xc0000004:
                m_value220 = message.data().value220();
                break;
            case 0xc000000e:
                m_value224 = message.data().value224();
                break;
            case 0xc0000005:
                m_value225 = message.data().value225();
                break;
            case 0xc0000006:
                m_text = message.data().text();
                break;
            case 0xc0000007:
                m_presets = message.data().presets();
                break;
            case 0xc0000013:
                m_infos = message.data().infos();
                break;
            case 0xc0000008:
                m_radioText = message.data().radioText();
                break;
            case 0xc0000009:
                m_value376 = message.data().value376();
                break;
            case 0xc0000014:
                m_value380 = message.data().value380();
                break;
            case 0xc000000a:
                m_program = message.data().program();
                break;
            case 0xc000000c:
                m_value464 = message.data().value464();
                break;
            case 0xc000000d:
                m_hdStation = message.data().hdStation();
                break;
            case 0xc000000f:
                m_flags = message.data().flags();
                break;
            case 0xc0000010:
                m_value484 = message.data().value484();
                break;
            case 0xc0000011:
                m_value488 = message.data().value488();
                break;
            case 0xc000000b:
                m_hdInfo = message.data().hdInfo();
                break;
            case 0xc0000012:
                m_value540 = message.data().value540();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
