/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class CarSuspensionControlValueA {
public:
    CarSuspensionControlValueA &operator=(const CarSuspensionControlValueA &other) __asm__("FUN_0916680c");

private:
    int m_0[12];
};

class CarSuspensionControlValueB {
public:
    CarSuspensionControlValueB &operator=(const CarSuspensionControlValueB &other) __asm__("FUN_09166916");

private:
    int m_0[15];
};

struct CarSuspensionControlData {
    const CarSuspensionControlValueA &v0() const { return m_0; }
    const int &v48() const { return m_48; }
    const int &v52() const { return m_52; }
    const int &v56() const { return m_56; }
    const int &v60() const { return m_60; }
    const int &v64() const { return m_64; }
    const int &v68() const { return m_68; }
    const int &v72() const { return m_72; }
    const int &v76() const { return m_76; }
    const int &v80() const { return m_80; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const CarSuspensionControlValueB &v92() const { return m_92; }
    const int &v152() const { return m_152; }
    const int &v156() const { return m_156; }
    const int &v160() const { return m_160; }
    const int &v164() const { return m_164; }
    const int &v168() const { return m_168; }
    const int &v172() const { return m_172; }
    const int &v176() const { return m_176; }
    const int &v180() const { return m_180; }

    CarSuspensionControlValueA m_0;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    CarSuspensionControlValueB m_92;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
};

class CarSuspensionControlMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarSuspensionControlData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarSuspensionControlData m_data;
};

class CSPHCarSuspensionControlProxy {
public:
    void handleMessage(const CarSuspensionControlMessage &message) __asm__("FUN_091655e8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarSuspensionControlValueA m_100;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    CarSuspensionControlValueB m_192;
    int m_252;
    int m_256;
    int m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    int m_280;
};

void CSPHCarSuspensionControlProxy::handleMessage(const CarSuspensionControlMessage &message)
{
    unsigned id = message.m_36;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_36 = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = message.data().v0();
                break;
            case 0xc0000001:
                m_148 = message.data().v48();
                break;
            case 0xc0000002:
                m_152 = message.data().v52();
                break;
            case 0xc0000003:
                m_156 = message.data().v56();
                break;
            case 0xc0000004:
                m_160 = message.data().v60();
                break;
            case 0xc0000005:
                m_164 = message.data().v64();
                break;
            case 0xc000000f:
                m_168 = message.data().v68();
                break;
            case 0xc0000010:
                m_172 = message.data().v72();
                break;
            case 0xc0000011:
                m_176 = message.data().v76();
                break;
            case 0xc0000012:
                m_180 = message.data().v80();
                break;
            case 0xc0000013:
                m_184 = message.data().v84();
                break;
            case 0xc0000014:
                m_188 = message.data().v88();
                break;
            case 0xc0000006:
                m_192 = message.data().v92();
                break;
            case 0xc0000007:
                m_252 = message.data().v152();
                break;
            case 0xc0000008:
                m_256 = message.data().v156();
                break;
            case 0xc0000009:
                m_260 = message.data().v160();
                break;
            case 0xc000000a:
                m_264 = message.data().v164();
                break;
            case 0xc000000b:
                m_268 = message.data().v168();
                break;
            case 0xc000000c:
                m_272 = message.data().v172();
                break;
            case 0xc000000d:
                m_276 = message.data().v176();
                break;
            case 0xc000000e:
                m_280 = message.data().v180();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
