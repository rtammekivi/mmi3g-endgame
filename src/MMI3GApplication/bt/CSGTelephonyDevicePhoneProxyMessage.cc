/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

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

class CCallList {
public:
    CCallList &operator=(const CCallList &other) __asm__("FUN_084d3ea0");

private:
    int m_0[4];
};

class CNetworkOperator {
public:
    CNetworkOperator &operator=(const CNetworkOperator &other) __asm__("FUN_08f7bf68");

private:
    int m_0[5];
};

class CNameVersion {
public:
    CNameVersion &operator=(const CNameVersion &other) __asm__("FUN_08f7c098");

private:
    int m_0[2];
};

class CSupplementaryService {
public:
    CSupplementaryService &operator=(const CSupplementaryService &other) __asm__("FUN_08f7cb00");

private:
    int m_0[40];
};

class CUssdMessage {
public:
    CUssdMessage &operator=(const CUssdMessage &other) __asm__("FUN_08f7c156");

private:
    int m_0[9];
};

class CRingtoneProperties {
public:
    CRingtoneProperties &operator=(const CRingtoneProperties &other) __asm__("FUN_084d3f74");

private:
    int m_0[8];
};

class CSGTelephonyDevicePhoneProxyData {
public:
    const int &value100() const { return m_value100; }
    const CCallList &calls104() const { return m_calls104; }
    const CNetworkOperator &operator120() const { return m_operator120; }
    const int &value140() const { return m_value140; }
    const CNameVersion &version144() const { return m_version144; }
    const int &value152() const { return m_value152; }
    const CSupplementaryService &service156() const { return m_service156; }
    const int &value316() const { return m_value316; }
    const CUssdMessage &ussd320() const { return m_ussd320; }
    const int &value356() const { return m_value356; }
    const int &value360() const { return m_value360; }
    const int &value364() const { return m_value364; }
    const int &value368() const { return m_value368; }
    const int &value372() const { return m_value372; }
    const int &value376() const { return m_value376; }
    const int &result() const { return m_result; }
    const int &value572() const { return m_value572; }
    const int &value576() const { return m_value576; }
    const int &reason() const { return m_reason; }
    const int &value584() const { return m_value584; }
    const CRingtoneProperties &operators588() const { return m_operators588; }
    const int &value620() const { return m_value620; }
    const int &value624() const { return m_value624; }
    const CNameVersion &version628() const { return m_version628; }
    const int &value636() const { return m_value636; }
    const int &value640() const { return m_value640; }
    const int &value644() const { return m_value644; }
    const int &value648() const { return m_value648; }
    const int &value652() const { return m_value652; }
    const CHBPairList &pairs656() const { return m_pairs656; }
    const int &callResult() const { return m_callResult; }
    const int &callReason() const { return m_callReason; }
    const int &value680() const { return m_value680; }
    const int &value684() const { return m_value684; }
    const int &value688() const { return m_value688; }
    const CHBString &text692() const { return m_text692; }
    const int &value696() const { return m_value696; }
    const int &value700() const { return m_value700; }
    const CHBString &text704() const { return m_text704; }
    const int &value708() const { return m_value708; }
    const int &value712() const { return m_value712; }
    const CHBString &text716() const { return m_text716; }
    const int &value720() const { return m_value720; }
    const int &value724() const { return m_value724; }
    const CHBString &text728() const { return m_text728; }
    const CHBString &text732() const { return m_text732; }
    const int &value736() const { return m_value736; }

private:
    int m_value100;
    CCallList m_calls104;
    CNetworkOperator m_operator120;
    int m_value140;
    CNameVersion m_version144;
    int m_value152;
    CSupplementaryService m_service156;
    int m_value316;
    CUssdMessage m_ussd320;
    int m_value356;
    int m_value360;
    int m_value364;
    int m_value368;
    int m_value372;
    int m_value376;
    int m_result;
    int m_value572;
    int m_value576;
    int m_reason;
    int m_value584;
    CRingtoneProperties m_operators588;
    int m_value620;
    int m_value624;
    CNameVersion m_version628;
    int m_value636;
    int m_value640;
    int m_value644;
    int m_value648;
    int m_value652;
    CHBPairList m_pairs656;
    int m_callResult;
    int m_callReason;
    int m_value680;
    int m_value684;
    int m_value688;
    CHBString m_text692;
    int m_value696;
    int m_value700;
    CHBString m_text704;
    int m_value708;
    int m_value712;
    CHBString m_text716;
    int m_value720;
    int m_value724;
    CHBString m_text728;
    CHBString m_text732;
    int m_value736;
};

class CSGTelephonyDevicePhoneProxyMessage : public CHBProxyMessage {
public:
    const CSGTelephonyDevicePhoneProxyData &data() const { return m_data; }

private:
    CSGTelephonyDevicePhoneProxyData m_data;
};

class CSGTelephonyDevicePhoneProxy : public CHBProxy {
public:
    void handleMessage(const CSGTelephonyDevicePhoneProxyMessage &message) __asm__("FUN_084d89cc");

private:
    int m_value100;
    CCallList m_calls104;
    CNetworkOperator m_operator120;
    int m_value140;
    CNameVersion m_version144;
    int m_value152;
    CSupplementaryService m_service156;
    int m_value316;
    CUssdMessage m_ussd320;
    int m_value356;
    int m_value360;
    int m_value364;
    int m_value368;
    int m_value372;
    int m_value376;
    char m_pad380[188];
    int m_result;
    int m_value572;
    int m_value576;
    int m_reason;
    int m_value584;
    CRingtoneProperties m_operators588;
    int m_value620;
    int m_value624;
    CNameVersion m_version628;
    int m_value636;
    int m_value640;
    int m_value644;
    int m_value648;
    int m_value652;
    CHBPairList m_pairs656;
    int m_callResult;
    int m_callReason;
    int m_value680;
    int m_value684;
    int m_value688;
    CHBString m_text692;
    int m_value696;
    int m_value700;
    CHBString m_text704;
    int m_value708;
    int m_value712;
    CHBString m_text716;
    int m_value720;
    int m_value724;
    CHBString m_text728;
    CHBString m_text732;
    int m_value736;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09cdeaa0");

void CSGTelephonyDevicePhoneProxy::handleMessage(const CSGTelephonyDevicePhoneProxyMessage &message)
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
            case 0xc0000001:
                m_calls104 = message.data().calls104();
                break;
            case 0xc0000003:
                m_operator120 = message.data().operator120();
                break;
            case 0xc0000002:
                m_value140 = message.data().value140();
                break;
            case 0xc0000004:
                m_version144 = message.data().version144();
                break;
            case 0xc0000005:
                m_value152 = message.data().value152();
                break;
            case 0xc0000006:
                m_service156 = message.data().service156();
                break;
            case 0xc0000007:
                m_value316 = message.data().value316();
                break;
            case 0xc0000008:
                m_ussd320 = message.data().ussd320();
                break;
            case 0xc0000009:
                m_value356 = message.data().value356();
                break;
            case 0xc000000a:
                m_value360 = message.data().value360();
                break;
            case 0xc000000b:
                m_value364 = message.data().value364();
                break;
            case 0xc000000c:
                m_value368 = message.data().value368();
                break;
            case 0xc000000d:
                m_value372 = message.data().value372();
                break;
            case 0xc000000e:
                m_value376 = message.data().value376();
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
                m_value572 = message.data().value572();
                break;
            case 0x80000001:
                m_result = message.data().result();
                m_value576 = message.data().value576();
                break;
            case 0x80000002:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000003:
                m_result = message.data().result();
                m_value584 = message.data().value584();
                m_operators588 = message.data().operators588();
                m_reason = message.data().reason();
                break;
            case 0x80000004:
                m_result = message.data().result();
                m_value620 = message.data().value620();
                break;
            case 0x80000005:
                m_result = message.data().result();
                break;
            case 0x80000006:
                m_result = message.data().result();
                m_value624 = message.data().value624();
                break;
            case 0x80000007:
                m_result = message.data().result();
                m_version628 = message.data().version628();
                break;
            case 0x80000008:
                m_result = message.data().result();
                m_value636 = message.data().value636();
                m_value640 = message.data().value640();
                m_value644 = message.data().value644();
                m_value648 = message.data().value648();
                break;
            case 0x80000009:
                m_result = message.data().result();
                break;
            case 0x8000000a:
                m_result = message.data().result();
                m_value652 = message.data().value652();
                m_pairs656 = message.data().pairs656();
                break;
            case 0x8000000b:
                m_result = message.data().result();
                break;
            case 0x8000000c:
                m_callResult = message.data().callResult();
                m_callReason = message.data().callReason();
                break;
            case 0x8000000d:
                m_result = message.data().result();
                break;
            case 0x8000000e:
                m_callResult = message.data().callResult();
                m_value680 = message.data().value680();
                break;
            case 0x8000000f:
                m_result = message.data().result();
                break;
            case 0x80000010:
                m_callResult = message.data().callResult();
                m_value684 = message.data().value684();
                m_callReason = message.data().callReason();
                break;
            case 0x80000013:
                m_result = message.data().result();
                break;
            case 0x80000014:
                m_callResult = message.data().callResult();
                m_value688 = message.data().value688();
                m_text692 = message.data().text692();
                m_value696 = message.data().value696();
                m_callReason = message.data().callReason();
                m_value700 = message.data().value700();
                break;
            case 0x80000015:
                m_result = message.data().result();
                m_text704 = message.data().text704();
                break;
            case 0x80000016:
                m_text704 = message.data().text704();
                break;
            case 0x80000017:
                m_result = message.data().result();
                break;
            case 0x8000001a:
                m_callResult = message.data().callResult();
                break;
            case 0x8000001b:
                m_callResult = message.data().callResult();
                break;
            case 0x8000001c:
                m_callResult = message.data().callResult();
                break;
            case 0x80000018:
                m_value708 = message.data().value708();
                m_value712 = message.data().value712();
                break;
            case 0x80000019:
                m_text716 = message.data().text716();
                m_value720 = message.data().value720();
                m_value724 = message.data().value724();
                break;
            case 0x80000011:
                m_result = message.data().result();
                break;
            case 0x80000012:
                m_callResult = message.data().callResult();
                break;
            case 0x8000001d:
                m_result = message.data().result();
                break;
            case 0x8000001e:
                m_result = message.data().result();
                break;
            case 0x8000001f:
                m_text728 = message.data().text728();
                break;
            case 0x80000020:
                m_result = message.data().result();
                break;
            case 0x80000021:
                m_text732 = message.data().text732();
                m_result = message.data().result();
                break;
            case 0x80000022:
                m_value736 = message.data().value736();
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000023:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000024:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000025:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000026:
                m_value736 = message.data().value736();
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000027:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000028:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000029:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x8000002a:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x8000002b:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x8000002c:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x8000002d:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x8000002e:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x8000002f:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000030:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000031:
                m_result = message.data().result();
                m_reason = message.data().reason();
                break;
            case 0x80000032:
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
