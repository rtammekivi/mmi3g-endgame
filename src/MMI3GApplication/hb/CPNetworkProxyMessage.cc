/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

struct NetworkAttributes {
    const CHBPairList &v0() const { return m_0; }
    const CStringList &v16() const { return m_16; }
    const short &v32() const { return m_32; }
    const int &v36() const { return m_36; }
    const CHBString &v40() const { return m_40; }
    const CHBString &v44() const { return m_44; }
    const int &v48() const { return m_48; }
    const CHBString &v52() const { return m_52; }
    const int &v56() const { return m_56; }
    const CStringList &v60() const { return m_60; }
    const int &v76() const { return m_76; }
    const short &v80() const { return m_80; }
    const CStringList &v84() const { return m_84; }
    const CStringList &v100() const { return m_100; }
    const CHBPairList &v116() const { return m_116; }
    const int &v132() const { return m_132; }
    const CHBString &v136() const { return m_136; }
    const CHBString &v140() const { return m_140; }
    const CHBString &v144() const { return m_144; }
    const char &v148() const { return m_148; }
    const int &v152() const { return m_152; }

    CHBPairList m_0;
    CStringList m_16;
    short m_32;
    int m_36;
    CHBString m_40;
    CHBString m_44;
    int m_48;
    CHBString m_52;
    int m_56;
    CStringList m_60;
    int m_76;
    short m_80;
    CStringList m_84;
    CStringList m_100;
    CHBPairList m_116;
    int m_132;
    CHBString m_136;
    CHBString m_140;
    CHBString m_144;
    char m_148;
    int m_152;
};

class NetworkMessage {
public:
    const CHBPairList &v56() const { return m_56.m_0; }
    const CStringList &v72() const { return m_56.m_16; }
    const short &v88() const { return m_56.m_32; }
    const int &v92() const { return m_56.m_36; }
    const CHBString &v96() const { return m_56.m_40; }
    const CHBString &v100() const { return m_56.m_44; }
    const int &v104() const { return m_56.m_48; }
    const CHBString &v108() const { return m_56.m_52; }
    const int &v112() const { return m_56.m_56; }
    const CStringList &v116() const { return m_56.m_60; }
    const int &v132() const { return m_56.m_76; }
    const short &v136() const { return m_56.m_80; }
    const CStringList &v140() const { return m_56.m_84; }
    const CStringList &v156() const { return m_56.m_100; }
    const CHBPairList &v172() const { return m_56.m_116; }
    const int &v188() const { return m_56.m_132; }
    const CHBString &v192() const { return m_56.m_136; }
    const CHBString &v196() const { return m_56.m_140; }
    const CHBString &v200() const { return m_56.m_144; }
    const char &v204() const { return m_56.m_148; }
    const int &v208() const { return m_56.m_152; }
    const NetworkAttributes &attributes() const { return m_56; }

    char m_0[32];
    unsigned m_32;
    unsigned m_36;
    int m_40;
    char m_44[12];
    NetworkAttributes m_56;
};

class CPNetworkProxy {
public:
    void handleMessage(const NetworkMessage &message) __asm__("FUN_087241a8");

private:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[184];
    CHBPairList m_184;
    CStringList m_200;
    short m_216;
    int m_220;
    CHBString m_224;
    CHBString m_228;
    int m_232;
    CHBString m_236;
    int m_240;
    CStringList m_244;
    int m_260;
    short m_264;
    CStringList m_268;
    CStringList m_284;
    CHBPairList m_300;
    int m_316;
    CHBString m_320;
    CHBString m_324;
    CHBString m_328;
    char m_332;
    int m_336;
};

struct NetworkEventMap {
    char m_0[28];
    unsigned *m_ids;
};

extern const NetworkEventMap eventMap __asm__("d_09cf6550");

void CPNetworkProxy::handleMessage(const NetworkMessage &message)
{
    unsigned id = message.m_36;
    unsigned attribute = id;
    unsigned type = message.m_32;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_184 = message.attributes().v0();
                m_200 = message.attributes().v16();
                break;
            case 0x80000001:
                m_216 = message.attributes().v32();
                break;
            case 0x80000002:
                m_220 = message.attributes().v36();
                m_224 = message.attributes().v40();
                m_228 = message.attributes().v44();
                m_232 = message.attributes().v48();
                m_236 = message.attributes().v52();
                m_240 = message.attributes().v56();
                m_244 = message.attributes().v60();
                m_260 = message.attributes().v76();
                m_264 = message.attributes().v80();
                m_268 = message.attributes().v84();
                break;
            case 0x80000003:
                m_284 = message.attributes().v100();
                m_300 = message.attributes().v116();
                break;
            case 0x80000004:
                m_316 = message.attributes().v132();
                m_320 = message.attributes().v136();
                m_324 = message.attributes().v140();
                m_328 = message.attributes().v144();
                m_332 = message.attributes().v148();
                m_336 = message.attributes().v152();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = eventMap.m_ids[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_40);
}
