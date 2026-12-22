/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBString.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_0;
    short m_2;
    short m_4;
};

class BluetoothValueA {
public:
    BluetoothValueA &operator=(const BluetoothValueA &other) __asm__("FUN_09075624");

private:
    int m_0[7];
};

class BluetoothValueB {
public:
    BluetoothValueB &operator=(const BluetoothValueB &other) __asm__("FUN_09135000");

private:
    int m_0[8];
};

class BluetoothValueC {
public:
    BluetoothValueC &operator=(const BluetoothValueC &other) __asm__("FUN_087f8600");

private:
    int m_0[9];
};

class BluetoothValueD {
public:
    BluetoothValueD &operator=(const BluetoothValueD &other) __asm__("FUN_09132ed8");

private:
    int m_0[4];
};

class BluetoothValueE {
public:
    BluetoothValueE &operator=(const BluetoothValueE &other) __asm__("FUN_09132f90");

private:
    int m_0[3];
};

class BluetoothValueF {
public:
    BluetoothValueF &operator=(const BluetoothValueF &other) __asm__("FUN_09133010");

private:
    int m_0[3];
};

class BluetoothValueG {
public:
    BluetoothValueG &operator=(const BluetoothValueG &other) __asm__("FUN_09133090");

private:
    int m_0[3];
};

class CFieldA {
public:
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

struct BluetoothReplyMap {
    char m_0[28];
    unsigned *m_ids;
};

extern BluetoothReplyMap replyMap __asm__("d_09d803c8");

struct BluetoothData {
    const int &v0() const { return m_0; }
    const int &v4() const { return m_4; }
    const BluetoothValueA &v8() const { return m_8; }
    const BluetoothValueB &v36() const { return m_36; }
    const BluetoothValueC &v68() const { return m_68; }
    const BluetoothValueD &v104() const { return m_104; }
    const BluetoothValueE &v120() const { return m_120; }
    const CHBString &v132() const { return m_132; }
    const int &v136() const { return m_136; }
    const BluetoothValueF &v140() const { return m_140; }
    const int &v152() const { return m_152; }
    const int &v156() const { return m_156; }
    const BluetoothValueG &v160() const { return m_160; }
    const CHBString &v172() const { return m_172; }
    const CHBString &v176() const { return m_176; }
    const int &v180() const { return m_180; }
    const int &v184() const { return m_184; }
    const CFieldA &v188() const { return m_188; }
    const int &v204() const { return m_204; }

    int m_0;
    int m_4;
    BluetoothValueA m_8;
    BluetoothValueB m_36;
    BluetoothValueC m_68;
    BluetoothValueD m_104;
    BluetoothValueE m_120;
    CHBString m_132;
    int m_136;
    BluetoothValueF m_140;
    int m_152;
    int m_156;
    BluetoothValueG m_160;
    CHBString m_172;
    CHBString m_176;
    int m_180;
    int m_184;
    CFieldA m_188;
    int m_204;
};

class BluetoothMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const BluetoothData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    BluetoothData m_data;
};

class CSPHBluetoothProxy {
public:
    void handleMessage(const BluetoothMessage &message) __asm__("FUN_09136844");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    int m_100;
    int m_104;
    BluetoothValueA m_108;
    BluetoothValueB m_136;
    BluetoothValueC m_168;
    BluetoothValueD m_204;
    BluetoothValueE m_220;
    CHBString m_232;
    int m_236;
    BluetoothValueF m_240;
    int m_252;
    int m_256;
    BluetoothValueG m_260;
    char m_272[76];
    CHBString m_348;
    CHBString m_352;
    int m_356;
    int m_360;
    CFieldA m_364;
    int m_380;
};

void CSPHBluetoothProxy::handleMessage(const BluetoothMessage &message)
{
    unsigned id = message.m_36;
    unsigned request = id;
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
            case 0xc0000001:
                m_100 = message.data().v0();
                break;
            case 0xc0000003:
                m_104 = message.data().v4();
                break;
            case 0xc0000000:
                m_108 = message.data().v8();
                break;
            case 0xc0000004:
                m_136 = message.data().v36();
                break;
            case 0xc0000005:
                m_168 = message.data().v68();
                break;
            case 0xc0000006:
                m_204 = message.data().v104();
                break;
            case 0xc0000007:
                m_220 = message.data().v120();
                break;
            case 0xc0000002:
                m_232 = message.data().v132();
                break;
            case 0xc0000008:
                m_236 = message.data().v136();
                break;
            case 0xc0000009:
                m_240 = message.data().v140();
                break;
            case 0xc000000a:
                m_252 = message.data().v152();
                break;
            case 0xc000000b:
                m_256 = message.data().v156();
                break;
            case 0xc000000c:
                m_260 = message.data().v160();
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
            case 0x80000001:
                m_348 = message.data().v172();
                m_352 = message.data().v176();
                m_356 = message.data().v180();
                m_360 = message.data().v184();
                break;
            case 0x80000006:
                m_360 = message.data().v184();
                break;
            case 0x80000002:
                m_348 = message.data().v172();
                m_356 = message.data().v180();
                m_360 = message.data().v184();
                break;
            case 0x80000005:
                m_348 = message.data().v172();
                m_352 = message.data().v176();
                m_364 = message.data().v188();
                m_360 = message.data().v184();
                break;
            case 0x80000004:
                m_380 = message.data().v204();
                m_360 = message.data().v184();
                break;
            case 0x80000007:
                m_360 = message.data().v184();
                break;
            case 0x80000000:
                m_348 = message.data().v172();
                m_352 = message.data().v176();
                m_360 = message.data().v184();
                break;
            case 0x80000003:
                m_348 = message.data().v172();
                m_352 = message.data().v176();
                m_360 = message.data().v184();
                break;
            case 0x80000008:
                m_360 = message.data().v184();
                break;
            case 0x8000000a:
                m_360 = message.data().v184();
                break;
            case 0x80000009:
                m_360 = message.data().v184();
                break;
            case 0x8000000b:
                m_360 = message.data().v184();
                break;
            case 0x8000000c:
                m_360 = message.data().v184();
                break;
            case 0x8000000d:
                m_360 = message.data().v184();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = replyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_40);
}
