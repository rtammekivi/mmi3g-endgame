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

class CarParkingSystemValueA {
public:
    CarParkingSystemValueA &operator=(const CarParkingSystemValueA &other) __asm__("FUN_0915c846");

private:
    int m_0[7];
};

class CarParkingSystemValueB {
public:
    CarParkingSystemValueB &operator=(const CarParkingSystemValueB &other) __asm__("FUN_0915c90c");

private:
    int m_0[4];
};

class CarParkingSystemValueC {
public:
    CarParkingSystemValueC &operator=(const CarParkingSystemValueC &other) __asm__("FUN_0915c990");

private:
    int m_0[4];
};

class CarParkingSystemValueD {
public:
    CarParkingSystemValueD &operator=(const CarParkingSystemValueD &other) __asm__("FUN_0915ca12");

private:
    int m_0[3];
};

struct CarParkingSystemData {
    const CarParkingSystemValueA &v0() const { return m_0; }
    const int &v28() const { return m_28; }
    const int &v32() const { return m_32; }
    const int &v36() const { return m_36; }
    const int &v40() const { return m_40; }
    const int &v44() const { return m_44; }
    const int &v48() const { return m_48; }
    const CarParkingSystemValueB &v52() const { return m_52; }
    const CarParkingSystemValueC &v68() const { return m_68; }
    const int &v84() const { return m_84; }
    const int &v88() const { return m_88; }
    const int &v92() const { return m_92; }
    const CarParkingSystemValueD &v96() const { return m_96; }
    const int &v108() const { return m_108; }
    const int &v112() const { return m_112; }
    const int &v116() const { return m_116; }
    const int &v120() const { return m_120; }
    const int &v124() const { return m_124; }

    CarParkingSystemValueA m_0;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    CarParkingSystemValueB m_52;
    CarParkingSystemValueC m_68;
    int m_84;
    int m_88;
    int m_92;
    CarParkingSystemValueD m_96;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
};

class CarParkingSystemMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CarParkingSystemData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    CarParkingSystemData m_data;
};

class CSPHCarParkingSystemProxy {
public:
    void handleMessage(const CarParkingSystemMessage &message) __asm__("FUN_0915e8b8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    CarParkingSystemValueA m_100;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
    CarParkingSystemValueB m_152;
    CarParkingSystemValueC m_168;
    int m_184;
    int m_188;
    int m_192;
    CarParkingSystemValueD m_196;
    int m_208;
    int m_212;
    int m_216;
    char m_220[72];
    int m_292;
    int m_296;
};

void CSPHCarParkingSystemProxy::handleMessage(const CarParkingSystemMessage &message)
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
                m_128 = message.data().v28();
                break;
            case 0xc0000002:
                m_132 = message.data().v32();
                break;
            case 0xc0000003:
                m_136 = message.data().v36();
                break;
            case 0xc0000004:
                m_140 = message.data().v40();
                break;
            case 0xc0000005:
                m_144 = message.data().v44();
                break;
            case 0xc0000006:
                m_148 = message.data().v48();
                break;
            case 0xc0000007:
                m_152 = message.data().v52();
                break;
            case 0xc0000008:
                m_168 = message.data().v68();
                break;
            case 0xc0000009:
                m_184 = message.data().v84();
                break;
            case 0xc000000a:
                m_188 = message.data().v88();
                break;
            case 0xc000000b:
                m_192 = message.data().v92();
                break;
            case 0xc000000c:
                m_196 = message.data().v96();
                break;
            case 0xc000000d:
                m_208 = message.data().v108();
                break;
            case 0xc000000e:
                m_212 = message.data().v112();
                break;
            case 0xc000000f:
                m_216 = message.data().v116();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_292 = message.data().v120();
                break;
            case 0x80000001:
                m_292 = message.data().v120();
                break;
            case 0x80000002:
                m_296 = message.data().v124();
                break;
            case 0x80000003:
                m_296 = message.data().v124();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
