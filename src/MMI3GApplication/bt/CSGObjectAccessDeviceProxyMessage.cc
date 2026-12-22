/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CHBPairList {
public:
    CHBPairList &operator=(const CHBPairList &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CIdList {
public:
    CIdList &operator=(const CIdList &other) __asm__("FUN_084c602c");

private:
    int m_0[4];
};

class CSGObjectAccessDeviceProxyData {
public:
    const int &value100() const { return m_value100; }
    const int &result() const { return m_result; }
    const int &value240() const { return m_value240; }
    const CStringList &texts244() const { return m_texts244; }
    const CHBString &text260() const { return m_text260; }
    const int &value264() const { return m_value264; }
    const int &value268() const { return m_value268; }
    const CStringList &texts272() const { return m_texts272; }
    const CHBString &text288() const { return m_text288; }
    const CHBString &text292() const { return m_text292; }
    const int &value296() const { return m_value296; }
    const int &value300() const { return m_value300; }
    const CStringList &texts304() const { return m_texts304; }
    const CHBString &text320() const { return m_text320; }
    const CHBString &text324() const { return m_text324; }
    const int &value328() const { return m_value328; }
    const int &value332() const { return m_value332; }
    const CStringList &texts336() const { return m_texts336; }
    const CHBString &text352() const { return m_text352; }
    const int &value356() const { return m_value356; }
    const int &value360() const { return m_value360; }
    const CStringList &texts364() const { return m_texts364; }
    const int &value380() const { return m_value380; }
    const int &value384() const { return m_value384; }
    const int &value388() const { return m_value388; }
    const CStringList &texts392() const { return m_texts392; }
    const CHBPairList &pairs408() const { return m_pairs408; }
    const CHBPairList &pairs424() const { return m_pairs424; }
    const int &value440() const { return m_value440; }
    const CStringList &texts444() const { return m_texts444; }
    const CHBPairList &pairs460() const { return m_pairs460; }
    const int &value476() const { return m_value476; }
    const CIdList &ids480() const { return m_ids480; }

private:
    int m_value100;
    int m_result;
    int m_value240;
    CStringList m_texts244;
    CHBString m_text260;
    int m_value264;
    int m_value268;
    CStringList m_texts272;
    CHBString m_text288;
    CHBString m_text292;
    int m_value296;
    int m_value300;
    CStringList m_texts304;
    CHBString m_text320;
    CHBString m_text324;
    int m_value328;
    int m_value332;
    CStringList m_texts336;
    CHBString m_text352;
    int m_value356;
    int m_value360;
    CStringList m_texts364;
    int m_value380;
    int m_value384;
    int m_value388;
    CStringList m_texts392;
    CHBPairList m_pairs408;
    CHBPairList m_pairs424;
    int m_value440;
    CStringList m_texts444;
    CHBPairList m_pairs460;
    int m_value476;
    CIdList m_ids480;
};

class CSGObjectAccessDeviceProxyMessage : public CHBProxyMessage {
public:
    const CSGObjectAccessDeviceProxyData &data() const { return m_data; }

private:
    CSGObjectAccessDeviceProxyData m_data;
};

class CSGObjectAccessDeviceProxy : public CHBProxy {
public:
    void handleMessage(const CSGObjectAccessDeviceProxyMessage &message) __asm__("FUN_084c9150");

private:
    int m_value100;
    char m_pad104[132];
    int m_result;
    int m_value240;
    CStringList m_texts244;
    CHBString m_text260;
    int m_value264;
    int m_value268;
    CStringList m_texts272;
    CHBString m_text288;
    CHBString m_text292;
    int m_value296;
    int m_value300;
    CStringList m_texts304;
    CHBString m_text320;
    CHBString m_text324;
    int m_value328;
    int m_value332;
    CStringList m_texts336;
    CHBString m_text352;
    int m_value356;
    int m_value360;
    CStringList m_texts364;
    int m_value380;
    int m_value384;
    int m_value388;
    CStringList m_texts392;
    CHBPairList m_pairs408;
    CHBPairList m_pairs424;
    int m_value440;
    CStringList m_texts444;
    CHBPairList m_pairs460;
    int m_value476;
    CIdList m_ids480;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09cde988");

void CSGObjectAccessDeviceProxy::handleMessage(const CSGObjectAccessDeviceProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned response = id;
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
                m_value100 = message.data().value100();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_result = message.data().result();
                m_value240 = message.data().value240();
                break;
            case 0x80000001:
                m_result = message.data().result();
                m_texts244 = message.data().texts244();
                break;
            case 0x80000002:
                m_result = message.data().result();
                m_text260 = message.data().text260();
                break;
            case 0x80000003:
                m_result = message.data().result();
                m_value264 = message.data().value264();
                break;
            case 0x80000004:
                m_result = message.data().result();
                break;
            case 0x80000005:
                m_result = message.data().result();
                m_value264 = message.data().value264();
                break;
            case 0x80000006:
                m_result = message.data().result();
                break;
            case 0x80000007:
                m_result = message.data().result();
                break;
            case 0x80000008:
                m_result = message.data().result();
                m_value268 = message.data().value268();
                break;
            case 0x8000000e:
                m_result = message.data().result();
                m_texts272 = message.data().texts272();
                break;
            case 0x8000000f:
                m_result = message.data().result();
                m_value264 = message.data().value264();
                m_text288 = message.data().text288();
                m_text292 = message.data().text292();
                break;
            case 0x80000010:
                m_result = message.data().result();
                break;
            case 0x80000011:
                m_result = message.data().result();
                m_value296 = message.data().value296();
                break;
            case 0x80000012:
                m_result = message.data().result();
                break;
            case 0x80000013:
                m_result = message.data().result();
                break;
            case 0x80000009:
                m_result = message.data().result();
                m_value300 = message.data().value300();
                break;
            case 0x80000014:
                m_result = message.data().result();
                m_texts304 = message.data().texts304();
                break;
            case 0x80000015:
                m_result = message.data().result();
                m_text320 = message.data().text320();
                m_text324 = message.data().text324();
                break;
            case 0x80000035:
                m_result = message.data().result();
                m_text324 = message.data().text324();
                break;
            case 0x80000016:
                m_result = message.data().result();
                break;
            case 0x80000017:
                m_result = message.data().result();
                m_value328 = message.data().value328();
                break;
            case 0x80000018:
                m_result = message.data().result();
                break;
            case 0x80000019:
                m_result = message.data().result();
                break;
            case 0x8000000a:
                m_result = message.data().result();
                m_value332 = message.data().value332();
                break;
            case 0x8000001a:
                m_result = message.data().result();
                m_texts336 = message.data().texts336();
                break;
            case 0x8000001b:
                m_result = message.data().result();
                m_text352 = message.data().text352();
                break;
            case 0x8000001c:
                m_result = message.data().result();
                break;
            case 0x8000001d:
                m_result = message.data().result();
                m_value356 = message.data().value356();
                break;
            case 0x8000001e:
                m_result = message.data().result();
                break;
            case 0x8000001f:
                m_result = message.data().result();
                break;
            case 0x8000000b:
                m_result = message.data().result();
                m_value360 = message.data().value360();
                break;
            case 0x80000020:
                m_result = message.data().result();
                m_texts364 = message.data().texts364();
                break;
            case 0x80000021:
                m_result = message.data().result();
                m_value296 = message.data().value296();
                m_value356 = message.data().value356();
                m_text292 = message.data().text292();
                m_value380 = message.data().value380();
                break;
            case 0x80000022:
                m_result = message.data().result();
                break;
            case 0x80000023:
                m_result = message.data().result();
                m_value384 = message.data().value384();
                break;
            case 0x80000024:
                m_result = message.data().result();
                break;
            case 0x80000025:
                m_result = message.data().result();
                break;
            case 0x80000032:
                m_value380 = message.data().value380();
                m_result = message.data().result();
                break;
            case 0x80000033:
                m_value380 = message.data().value380();
                m_result = message.data().result();
                break;
            case 0x8000000c:
                m_result = message.data().result();
                m_value388 = message.data().value388();
                break;
            case 0x80000031:
                m_result = message.data().result();
                m_texts392 = message.data().texts392();
                m_pairs408 = message.data().pairs408();
                break;
            case 0x80000026:
                m_result = message.data().result();
                m_pairs424 = message.data().pairs424();
                break;
            case 0x8000000d:
                m_result = message.data().result();
                m_value440 = message.data().value440();
                break;
            case 0x80000027:
                m_result = message.data().result();
                m_texts444 = message.data().texts444();
                break;
            case 0x80000028:
                m_result = message.data().result();
                m_pairs460 = message.data().pairs460();
                break;
            case 0x80000029:
                m_result = message.data().result();
                break;
            case 0x8000002a:
                m_result = message.data().result();
                break;
            case 0x8000002b:
                m_result = message.data().result();
                m_value476 = message.data().value476();
                break;
            case 0x8000002c:
                m_result = message.data().result();
                break;
            case 0x80000034:
                m_result = message.data().result();
                break;
            case 0x8000002d:
                m_result = message.data().result();
                break;
            case 0x8000002e:
                m_result = message.data().result();
                m_texts392 = message.data().texts392();
                m_ids480 = message.data().ids480();
                break;
            case 0x8000002f:
                m_result = message.data().result();
                m_ids480 = message.data().ids480();
                break;
            case 0x80000030:
                m_result = message.data().result();
                m_ids480 = message.data().ids480();
                break;
            case 0x80000036:
                m_result = message.data().result();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
