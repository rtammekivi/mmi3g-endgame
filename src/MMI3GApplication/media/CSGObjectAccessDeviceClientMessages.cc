/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  */
#pragma interface

struct CHBMessage {
    enum { Response = 0x200, RequestError, Attribute, AttributeError, RequestRejected, RequestCancelled };

    char m_0[24];
    int m_type;
    unsigned m_id;
    int m_sequence;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sCSGObjectAccessDeviceClientBaseCpp[] __asm__("s_0996fe80");

enum { Valid = 2 };

struct CSGObjectAccessDeviceProxy {
    char m_0[100];
    int m_value100;
    int m_state104;
    int m_state108;
    int m_state112;
    int m_state116;
    int m_state120;
    int m_state124;
    int m_state128;
    int m_state132;
    int m_state136;
    int m_state140;
    int m_state144;
    int m_state148;
    int m_state152;
    int m_state156;
    int m_state160;
    int m_state164;
    int m_state168;
    int m_state172;
    int m_state176;
    int m_state180;
    int m_state184;
    int m_state188;
    int m_state192;
    int m_state196;
    int m_state200;
    int m_state204;
    int m_state208;
    int m_state212;
    int m_state216;
    int m_state220;
    int m_state224;
    int m_state228;
    int m_state232;
    int m_value236;
    int m_value240;
    int m_value244;
    char m_248[12];
    int m_value260;
    int m_value264;
    int m_value268;
    int m_value272;
    char m_276[12];
    int m_value288;
    int m_value292;
    int m_value296;
    int m_value300;
    int m_value304;
    char m_308[12];
    int m_value320;
    int m_value324;
    int m_value328;
    int m_value332;
    int m_value336;
    char m_340[12];
    int m_value352;
    int m_value356;
    int m_value360;
    int m_value364;
    char m_368[12];
    int m_value380;
    int m_value384;
    int m_value388;
    int m_value392;
    char m_396[12];
    int m_value408;
    char m_412[12];
    int m_value424;
    char m_428[12];
    int m_value440;
    int m_value444;
    char m_448[12];
    int m_value460;
    char m_464[12];
    int m_value476;
    int m_value480;
};

class CSGObjectAccessDeviceClientBase {
public:
    virtual ~CSGObjectAccessDeviceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdbc64");
    virtual void onAttribute0(const int &value, const int &state);
    virtual void onRequest0Rejected(int reason);
    virtual void onResponse0(const int &value0, const int &value1);
    virtual void onRequest1Rejected(int reason);
    virtual void onResponse1(const int &value0, const int &value1);
    virtual void onRequest2Rejected(int reason);
    virtual void onResponse2(const int &value0, const int &value1);
    virtual void onRequest3Rejected(int reason);
    virtual void onResponse3(const int &value0, const int &value1);
    virtual void onRequest4Rejected(int reason);
    virtual void onResponse4(const int &value0);
    virtual void onRequest5Rejected(int reason);
    virtual void onResponse5(const int &value0, const int &value1);
    virtual void onRequest6Rejected(int reason);
    virtual void onResponse6(const int &value0);
    virtual void onRequest7Rejected(int reason);
    virtual void onResponse7(const int &value0);
    virtual void onRequest8Rejected(int reason);
    virtual void onResponse8(const int &value0, const int &value1);
    virtual void onRequest14Rejected(int reason);
    virtual void onResponse14(const int &value0, const int &value1);
    virtual void onRequest15Rejected(int reason);
    virtual void onResponse15(const int &value0, const int &value1, const int &value2, const int &value3);
    virtual void onRequest16Rejected(int reason);
    virtual void onResponse16(const int &value0);
    virtual void onRequest17Rejected(int reason);
    virtual void onResponse17(const int &value0, const int &value1);
    virtual void onRequest18Rejected(int reason);
    virtual void onResponse18(const int &value0);
    virtual void onRequest19Rejected(int reason);
    virtual void onResponse19(const int &value0);
    virtual void onRequest9Rejected(int reason);
    virtual void onResponse9(const int &value0, const int &value1);
    virtual void onRequest20Rejected(int reason);
    virtual void onResponse20(const int &value0, const int &value1);
    virtual void onRequest21Rejected(int reason);
    virtual void onResponse21(const int &value0, const int &value1, const int &value2);
    virtual void onRequest53Rejected(int reason);
    virtual void onResponse53(const int &value0, const int &value1);
    virtual void onRequest22Rejected(int reason);
    virtual void onResponse22(const int &value0);
    virtual void onRequest23Rejected(int reason);
    virtual void onResponse23(const int &value0, const int &value1);
    virtual void onRequest24Rejected(int reason);
    virtual void onResponse24(const int &value0);
    virtual void onRequest25Rejected(int reason);
    virtual void onResponse25(const int &value0);
    virtual void onRequest10Rejected(int reason);
    virtual void onResponse10(const int &value0, const int &value1);
    virtual void onRequest26Rejected(int reason);
    virtual void onResponse26(const int &value0, const int &value1);
    virtual void onRequest27Rejected(int reason);
    virtual void onResponse27(const int &value0, const int &value1);
    virtual void onRequest28Rejected(int reason);
    virtual void onResponse28(const int &value0);
    virtual void onRequest29Rejected(int reason);
    virtual void onResponse29(const int &value0, const int &value1);
    virtual void onRequest30Rejected(int reason);
    virtual void onResponse30(const int &value0);
    virtual void onRequest31Rejected(int reason);
    virtual void onResponse31(const int &value0);
    virtual void onRequest11Rejected(int reason);
    virtual void onResponse11(const int &value0, const int &value1);
    virtual void onRequest32Rejected(int reason);
    virtual void onResponse32(const int &value0, const int &value1);
    virtual void onRequest33Rejected(int reason);
    virtual void onResponse33(const int &value0, const int &value1, const int &value2, const int &value3,
                              const int &value4);
    virtual void onRequest34Rejected(int reason);
    virtual void onResponse34(const int &value0);
    virtual void onRequest35Rejected(int reason);
    virtual void onResponse35(const int &value0, const int &value1);
    virtual void onRequest36Rejected(int reason);
    virtual void onResponse36(const int &value0);
    virtual void onRequest37Rejected(int reason);
    virtual void onResponse37(const int &value0);
    virtual void onRequest50Rejected(int reason);
    virtual void onResponse50(const int &value0, const int &value1);
    virtual void onRequest51Rejected(int reason);
    virtual void onResponse51(const int &value0, const int &value1);
    virtual void onRequest12Rejected(int reason);
    virtual void onResponse12(const int &value0, const int &value1);
    virtual void onRequest49Rejected(int reason);
    virtual void onResponse49(const int &value0, const int &value1, const int &value2);
    virtual void onRequest38Rejected(int reason);
    virtual void onResponse38(const int &value0, const int &value1);
    virtual void onRequest13Rejected(int reason);
    virtual void onResponse13(const int &value0, const int &value1);
    virtual void onRequest39Rejected(int reason);
    virtual void onResponse39(const int &value0, const int &value1);
    virtual void onRequest40Rejected(int reason);
    virtual void onResponse40(const int &value0, const int &value1);
    virtual void onRequest41Rejected(int reason);
    virtual void onResponse41(const int &value0);
    virtual void onRequest42Rejected(int reason);
    virtual void onResponse42(const int &value0);
    virtual void onRequest43Rejected(int reason);
    virtual void onResponse43(const int &value0, const int &value1);
    virtual void onRequest44Rejected(int reason);
    virtual void onResponse44(const int &value0);
    virtual void onRequest52Rejected(int reason);
    virtual void onResponse52(const int &value0);
    virtual void onRequest45Rejected(int reason);
    virtual void onResponse45(const int &value0);
    virtual void onRequest46Rejected(int reason);
    virtual void onResponse46(const int &value0, const int &value1, const int &value2);
    virtual void onRequest47Rejected(int reason);
    virtual void onResponse47(const int &value0, const int &value1);
    virtual void onRequest48Rejected(int reason);
    virtual void onResponse48(const int &value0, const int &value1);
    virtual void onRequest54Rejected(int reason);
    virtual void onResponse54(const int &value0);
    virtual void onRequestFailed(unsigned id);

private:
    void onResponse(int type, unsigned id) __attribute__((always_inline));

    char m_4[16];
    CSGObjectAccessDeviceProxy *m_proxy;
    int m_sequence;
};

inline void CSGObjectAccessDeviceClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000031:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state204;
            const int &value1 = m_proxy->m_value392;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state188;
            const int &value2 = m_proxy->m_value408;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse49(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x8000000c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state136;
            const int &value1 = m_proxy->m_value388;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse12(value0, value1);
                return;
            }
        }
        break;
    case 0x80000026:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state192;
            const int &value1 = m_proxy->m_value424;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse38(value0, value1);
                return;
            }
        }
        break;
    case 0x80000036:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse54(value0);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state164;
            const int &value1 = m_proxy->m_value264;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse5(value0, value1);
                return;
            }
        }
        break;
    case 0x80000006:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse6(value0);
                return;
            }
        }
        break;
    case 0x80000007:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse7(value0);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state116;
            const int &value1 = m_proxy->m_value260;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse2(value0, value1);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state108;
            const int &value1 = m_proxy->m_value240;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse0(value0, value1);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state164;
            const int &value1 = m_proxy->m_value264;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse3(value0, value1);
                return;
            }
        }
        break;
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state112;
            const int &value1 = m_proxy->m_value244;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse1(value0, value1);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse4(value0);
                return;
            }
        }
        break;
    case 0x80000017:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state216;
            const int &value1 = m_proxy->m_value328;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse23(value0, value1);
                return;
            }
        }
        break;
    case 0x80000018:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse24(value0);
                return;
            }
        }
        break;
    case 0x80000019:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse25(value0);
                return;
            }
        }
        break;
    case 0x80000015:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state168;
            const int &value1 = m_proxy->m_value320;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state228;
            const int &value2 = m_proxy->m_value324;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse21(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000009:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state124;
            const int &value1 = m_proxy->m_value300;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse9(value0, value1);
                return;
            }
        }
        break;
    case 0x80000014:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state148;
            const int &value1 = m_proxy->m_value304;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse20(value0, value1);
                return;
            }
        }
        break;
    case 0x80000035:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state228;
            const int &value1 = m_proxy->m_value324;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse53(value0, value1);
                return;
            }
        }
        break;
    case 0x80000016:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse22(value0);
                return;
            }
        }
        break;
    case 0x80000011:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state176;
            const int &value1 = m_proxy->m_value296;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse17(value0, value1);
                return;
            }
        }
        break;
    case 0x80000012:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse18(value0);
                return;
            }
        }
        break;
    case 0x80000013:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse19(value0);
                return;
            }
        }
        break;
    case 0x8000000f:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state164;
            const int &value1 = m_proxy->m_value264;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state212;
            const int &value2 = m_proxy->m_value288;
            bool valid2 = valid1 && state2 == Valid;
            int state3 = m_proxy->m_state220;
            const int &value3 = m_proxy->m_value292;
            bool valid3 = valid2 && state3 == Valid;
            if (valid3) {
                onResponse15(value0, value1, value2, value3);
                return;
            }
        }
        break;
    case 0x80000008:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state120;
            const int &value1 = m_proxy->m_value268;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse8(value0, value1);
                return;
            }
        }
        break;
    case 0x8000000e:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state144;
            const int &value1 = m_proxy->m_value272;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse14(value0, value1);
                return;
            }
        }
        break;
    case 0x80000010:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse16(value0);
                return;
            }
        }
        break;
    case 0x8000002b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state200;
            const int &value1 = m_proxy->m_value476;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse43(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse44(value0);
                return;
            }
        }
        break;
    case 0x8000002d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse45(value0);
                return;
            }
        }
        break;
    case 0x80000034:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse52(value0);
                return;
            }
        }
        break;
    case 0x80000028:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state196;
            const int &value1 = m_proxy->m_value460;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse40(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002e:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state204;
            const int &value1 = m_proxy->m_value392;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state208;
            const int &value2 = m_proxy->m_value480;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse46(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x8000000d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state140;
            const int &value1 = m_proxy->m_value440;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse13(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002f:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state208;
            const int &value1 = m_proxy->m_value480;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse47(value0, value1);
                return;
            }
        }
        break;
    case 0x80000030:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state208;
            const int &value1 = m_proxy->m_value480;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse48(value0, value1);
                return;
            }
        }
        break;
    case 0x80000027:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state160;
            const int &value1 = m_proxy->m_value444;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse39(value0, value1);
                return;
            }
        }
        break;
    case 0x80000029:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse41(value0);
                return;
            }
        }
        break;
    case 0x8000002a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse42(value0);
                return;
            }
        }
        break;
    case 0x8000001d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state180;
            const int &value1 = m_proxy->m_value356;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse29(value0, value1);
                return;
            }
        }
        break;
    case 0x8000001e:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse30(value0);
                return;
            }
        }
        break;
    case 0x8000001f:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse31(value0);
                return;
            }
        }
        break;
    case 0x8000001b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state172;
            const int &value1 = m_proxy->m_value352;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse27(value0, value1);
                return;
            }
        }
        break;
    case 0x8000000a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state128;
            const int &value1 = m_proxy->m_value332;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse10(value0, value1);
                return;
            }
        }
        break;
    case 0x8000001a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state152;
            const int &value1 = m_proxy->m_value336;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse26(value0, value1);
                return;
            }
        }
        break;
    case 0x8000001c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse28(value0);
                return;
            }
        }
        break;
    case 0x80000023:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state184;
            const int &value1 = m_proxy->m_value384;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse35(value0, value1);
                return;
            }
        }
        break;
    case 0x80000032:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state224;
            const int &value0 = m_proxy->m_value380;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state232;
            const int &value1 = m_proxy->m_value236;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse50(value0, value1);
                return;
            }
        }
        break;
    case 0x80000024:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse36(value0);
                return;
            }
        }
        break;
    case 0x80000025:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse37(value0);
                return;
            }
        }
        break;
    case 0x80000021:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state176;
            const int &value1 = m_proxy->m_value296;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state180;
            const int &value2 = m_proxy->m_value356;
            bool valid2 = valid1 && state2 == Valid;
            int state3 = m_proxy->m_state220;
            const int &value3 = m_proxy->m_value292;
            bool valid3 = valid2 && state3 == Valid;
            int state4 = m_proxy->m_state224;
            const int &value4 = m_proxy->m_value380;
            bool valid4 = valid3 && state4 == Valid;
            if (valid4) {
                onResponse33(value0, value1, value2, value3, value4);
                return;
            }
        }
        break;
    case 0x8000000b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state132;
            const int &value1 = m_proxy->m_value360;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse11(value0, value1);
                return;
            }
        }
        break;
    case 0x80000020:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state156;
            const int &value1 = m_proxy->m_value364;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse32(value0, value1);
                return;
            }
        }
        break;
    case 0x80000033:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state224;
            const int &value0 = m_proxy->m_value380;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state232;
            const int &value1 = m_proxy->m_value236;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse51(value0, value1);
                return;
            }
        }
        break;
    case 0x80000022:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state232;
            const int &value0 = m_proxy->m_value236;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse34(value0);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGObjectAccessDeviceClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(778, sCSGObjectAccessDeviceClientBaseCpp);
        return;
    }
    int type = msg->m_type;
    unsigned id = msg->m_id;
    m_sequence = msg->m_sequence;
    int state;
    switch (type) {
    case CHBMessage::Attribute:
    case CHBMessage::AttributeError:
        switch (id) {
        case 0xc0000000:
            state = m_proxy->m_state104;
            onAttribute0(m_proxy->m_value100, state);
            break;
        }
        break;
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        switch (id) {
        case 49:
            onRequest49Rejected(type);
            break;
        case 12:
            onRequest12Rejected(type);
            break;
        case 38:
            onRequest38Rejected(type);
            break;
        case 54:
            onRequest54Rejected(type);
            break;
        case 5:
            onRequest5Rejected(type);
            break;
        case 6:
            onRequest6Rejected(type);
            break;
        case 7:
            onRequest7Rejected(type);
            break;
        case 2:
            onRequest2Rejected(type);
            break;
        case 0:
            onRequest0Rejected(type);
            break;
        case 3:
            onRequest3Rejected(type);
            break;
        case 1:
            onRequest1Rejected(type);
            break;
        case 4:
            onRequest4Rejected(type);
            break;
        case 23:
            onRequest23Rejected(type);
            break;
        case 24:
            onRequest24Rejected(type);
            break;
        case 25:
            onRequest25Rejected(type);
            break;
        case 21:
            onRequest21Rejected(type);
            break;
        case 9:
            onRequest9Rejected(type);
            break;
        case 20:
            onRequest20Rejected(type);
            break;
        case 53:
            onRequest53Rejected(type);
            break;
        case 22:
            onRequest22Rejected(type);
            break;
        case 17:
            onRequest17Rejected(type);
            break;
        case 18:
            onRequest18Rejected(type);
            break;
        case 19:
            onRequest19Rejected(type);
            break;
        case 15:
            onRequest15Rejected(type);
            break;
        case 8:
            onRequest8Rejected(type);
            break;
        case 14:
            onRequest14Rejected(type);
            break;
        case 16:
            onRequest16Rejected(type);
            break;
        case 43:
            onRequest43Rejected(type);
            break;
        case 44:
            onRequest44Rejected(type);
            break;
        case 45:
            onRequest45Rejected(type);
            break;
        case 52:
            onRequest52Rejected(type);
            break;
        case 40:
            onRequest40Rejected(type);
            break;
        case 46:
            onRequest46Rejected(type);
            break;
        case 13:
            onRequest13Rejected(type);
            break;
        case 47:
            onRequest47Rejected(type);
            break;
        case 48:
            onRequest48Rejected(type);
            break;
        case 39:
            onRequest39Rejected(type);
            break;
        case 41:
            onRequest41Rejected(type);
            break;
        case 42:
            onRequest42Rejected(type);
            break;
        case 29:
            onRequest29Rejected(type);
            break;
        case 30:
            onRequest30Rejected(type);
            break;
        case 31:
            onRequest31Rejected(type);
            break;
        case 27:
            onRequest27Rejected(type);
            break;
        case 10:
            onRequest10Rejected(type);
            break;
        case 26:
            onRequest26Rejected(type);
            break;
        case 28:
            onRequest28Rejected(type);
            break;
        case 35:
            onRequest35Rejected(type);
            break;
        case 50:
            onRequest50Rejected(type);
            break;
        case 36:
            onRequest36Rejected(type);
            break;
        case 37:
            onRequest37Rejected(type);
            break;
        case 33:
            onRequest33Rejected(type);
            break;
        case 11:
            onRequest11Rejected(type);
            break;
        case 32:
            onRequest32Rejected(type);
            break;
        case 51:
            onRequest51Rejected(type);
            break;
        case 34:
            onRequest34Rejected(type);
            break;
        }
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
