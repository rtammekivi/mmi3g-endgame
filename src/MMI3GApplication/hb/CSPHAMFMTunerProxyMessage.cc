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

class AMFMTunerValueA {
public:
    AMFMTunerValueA &operator=(const AMFMTunerValueA &other) __asm__("FUN_090734c4");

private:
    int m_0[4];
};

class AMFMTunerValueB {
public:
    AMFMTunerValueB &operator=(const AMFMTunerValueB &other) __asm__("FUN_0912aacc");

private:
    int m_0[7];
};

class CHBLogDevInfo {
public:
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");

private:
    int m_0[4];
};

class AMFMTunerValueC {
public:
    AMFMTunerValueC &operator=(const AMFMTunerValueC &other) __asm__("FUN_0912ae90");

private:
    int m_0[8];
};

class AMFMTunerValueD {
public:
    AMFMTunerValueD &operator=(const AMFMTunerValueD &other) __asm__("FUN_090737f4");

private:
    int m_0[2];
};

class AMFMTunerValueE {
public:
    AMFMTunerValueE &operator=(const AMFMTunerValueE &other) __asm__("FUN_09073b14");

private:
    int m_0[7];
};

class AMFMTunerValueF {
public:
    AMFMTunerValueF &operator=(const AMFMTunerValueF &other) __asm__("FUN_09073eb0");

private:
    int m_0[15];
};

struct AMFMTunerData {
    const AMFMTunerValueA &v0() const { return m_0; }
    const AMFMTunerValueB &v16() const { return m_16; }
    const CHBLogDevInfo &v44() const { return m_44; }
    const CHBLogDevInfo &v60() const { return m_60; }
    const AMFMTunerValueC &v76() const { return m_76; }
    const AMFMTunerValueD &v108() const { return m_108; }
    const int &v116() const { return m_116; }
    const int &v120() const { return m_120; }
    const short &v124() const { return m_124; }
    const int &v128() const { return m_128; }
    const int &v132() const { return m_132; }
    const AMFMTunerValueE &v136() const { return m_136; }
    const AMFMTunerValueF &v164() const { return m_164; }
    const int &v224() const { return m_224; }
    const int &v228() const { return m_228; }
    const int &v232() const { return m_232; }
    const int &v236() const { return m_236; }
    const int &v240() const { return m_240; }

    AMFMTunerValueA m_0;
    AMFMTunerValueB m_16;
    CHBLogDevInfo m_44;
    CHBLogDevInfo m_60;
    AMFMTunerValueC m_76;
    AMFMTunerValueD m_108;
    int m_116;
    int m_120;
    short m_124;
    int m_128;
    int m_132;
    AMFMTunerValueE m_136;
    AMFMTunerValueF m_164;
    int m_224;
    int m_228;
    int m_232;
    int m_236;
    int m_240;
};

class AMFMTunerMessage {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const AMFMTunerData &data() const { return m_data; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    AMFMTunerData m_data;
};

class CSPHAMFMTunerProxy {
public:
    void handleMessage(const AMFMTunerMessage &message) __asm__("FUN_0912c2f4");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_36;
    char m_42[58];
    AMFMTunerValueA m_100;
    AMFMTunerValueB m_116;
    CHBLogDevInfo m_144;
    CHBLogDevInfo m_160;
    AMFMTunerValueC m_176;
    AMFMTunerValueD m_208;
    int m_216;
    int m_220;
    short m_224;
    int m_228;
    int m_232;
    AMFMTunerValueE m_236;
    AMFMTunerValueF m_264;
    char m_324[72];
    int m_396;
    int m_400;
    int m_404;
    int m_408;
    int m_412;
};

void CSPHAMFMTunerProxy::handleMessage(const AMFMTunerMessage &message)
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
            case 0xc0000002:
                m_116 = message.data().v16();
                break;
            case 0xc0000008:
                m_144 = message.data().v44();
                break;
            case 0xc0000009:
                m_160 = message.data().v60();
                break;
            case 0xc0000006:
                m_176 = message.data().v76();
                break;
            case 0xc0000007:
                m_208 = message.data().v108();
                break;
            case 0xc0000001:
                m_216 = message.data().v116();
                break;
            case 0xc0000003:
                m_220 = message.data().v120();
                break;
            case 0xc0000004:
                m_224 = message.data().v124();
                break;
            case 0xc0000005:
                m_228 = message.data().v128();
                break;
            case 0xc000000a:
                m_232 = message.data().v132();
                break;
            case 0xc000000b:
                m_236 = message.data().v136();
                break;
            case 0xc000000c:
                m_264 = message.data().v164();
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
            case 0x80000003:
                m_396 = message.data().v224();
                break;
            case 0x80000004:
                m_400 = message.data().v228();
                break;
            case 0x80000000:
                m_404 = message.data().v232();
                break;
            case 0x80000001:
                m_408 = message.data().v236();
                break;
            case 0x80000002:
                m_412 = message.data().v240();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_40);
}
