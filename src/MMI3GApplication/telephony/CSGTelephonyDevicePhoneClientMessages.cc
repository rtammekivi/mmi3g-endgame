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

extern const char sCSGTelephonyDevicePhoneClientBaseCpp[] __asm__("s_099706f4");

enum { Valid = 2 };

struct CSGTelephonyDevicePhoneProxy {
    char m_0[100];
    int m_value100;
    int m_value104;
    char m_108[12];
    int m_value120;
    char m_124[16];
    int m_value140;
    int m_value144;
    char m_148[4];
    int m_value152;
    int m_value156;
    char m_160[156];
    int m_value316;
    int m_value320;
    char m_324[32];
    int m_value356;
    int m_value360;
    int m_value364;
    int m_value368;
    int m_value372;
    int m_value376;
    int m_state380;
    int m_state384;
    int m_state388;
    int m_state392;
    int m_state396;
    int m_state400;
    int m_state404;
    int m_state408;
    int m_state412;
    int m_state416;
    int m_state420;
    int m_state424;
    int m_state428;
    int m_state432;
    int m_state436;
    int m_state440;
    int m_state444;
    int m_state448;
    int m_state452;
    int m_state456;
    int m_state460;
    int m_state464;
    int m_state468;
    int m_state472;
    int m_state476;
    int m_state480;
    int m_state484;
    int m_state488;
    int m_state492;
    int m_state496;
    int m_state500;
    int m_state504;
    int m_state508;
    int m_state512;
    int m_state516;
    int m_state520;
    int m_state524;
    int m_state528;
    int m_state532;
    int m_state536;
    int m_state540;
    int m_state544;
    int m_state548;
    int m_state552;
    int m_state556;
    int m_state560;
    int m_state564;
    int m_value568;
    int m_value572;
    int m_value576;
    int m_value580;
    int m_value584;
    int m_value588;
    char m_592[28];
    int m_value620;
    int m_value624;
    int m_value628;
    char m_632[4];
    int m_value636;
    int m_value640;
    int m_value644;
    int m_value648;
    int m_value652;
    int m_value656;
    char m_660[12];
    int m_value672;
    int m_value676;
    int m_value680;
    int m_value684;
    int m_value688;
    int m_value692;
    int m_value696;
    int m_value700;
    int m_value704;
    int m_value708;
    int m_value712;
    int m_value716;
    int m_value720;
    int m_value724;
    int m_value728;
    int m_value732;
    int m_value736;
};

class CSGTelephonyDevicePhoneClientBase {
public:
    virtual ~CSGTelephonyDevicePhoneClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fe1790");
    virtual void onAttribute0(const int &value, const int &state);
    virtual void onAttribute1(const int &value, const int &state);
    virtual void onAttribute3(const int &value, const int &state);
    virtual void onAttribute2(const int &value, const int &state);
    virtual void onAttribute4(const int &value, const int &state);
    virtual void onAttribute5(const int &value, const int &state);
    virtual void onAttribute6(const int &value, const int &state);
    virtual void onAttribute7(const int &value, const int &state);
    virtual void onAttribute8(const int &value, const int &state);
    virtual void onAttribute9(const int &value, const int &state);
    virtual void onAttribute10(const int &value, const int &state);
    virtual void onAttribute11(const int &value, const int &state);
    virtual void onAttribute12(const int &value, const int &state);
    virtual void onAttribute13(const int &value, const int &state);
    virtual void onAttribute14(const int &value, const int &state);
    virtual void onRequest0Rejected(int reason);
    virtual void onResponse0(const int &value0, int value1);
    virtual void onRequest1Rejected(int reason);
    virtual void onResponse1(const int &value0, const int &value1);
    virtual void onRequest2Rejected(int reason);
    virtual void onResponse2(const int &value0, const int &value1);
    virtual void onRequest23Rejected(int reason);
    virtual void onRequest3Rejected(int reason);
    virtual void onResponse3(const int &value0, int value1, const int &value2, const int &value3);
    virtual void onRequest22Rejected(int reason);
    virtual void onRequest4Rejected(int reason);
    virtual void onResponse4(const int &value0, int value1);
    virtual void onRequest5Rejected(int reason);
    virtual void onResponse5(const int &value0);
    virtual void onRequest6Rejected(int reason);
    virtual void onResponse6(const int &value0, int value1);
    virtual void onRequest7Rejected(int reason);
    virtual void onResponse7(const int &value0, const int &value1);
    virtual void onRequest8Rejected(int reason);
    virtual void onResponse8(const int &value0, int value1, int value2, int value3, int value4);
    virtual void onRequest9Rejected(int reason);
    virtual void onResponse9(const int &value0);
    virtual void onRequest10Rejected(int reason);
    virtual void onResponse10(const int &value0, int value1, const int &value2);
    virtual void onRequest11Rejected(int reason);
    virtual void onResponse11(const int &value0);
    virtual void onResponse12(const int &value0, const int &value1);
    virtual void onRequest12Rejected(int reason);
    virtual void onResponse13(const int &value0);
    virtual void onResponse14(const int &value0, const int &value1);
    virtual void onRequest13Rejected(int reason);
    virtual void onResponse15(const int &value0);
    virtual void onResponse16(const int &value0, const int &value1, const int &value2);
    virtual void onRequest24Rejected(int reason);
    virtual void onRequest15Rejected(int reason);
    virtual void onResponse19(const int &value0);
    virtual void onResponse20(const int &value0, const int &value1, const int &value2, int value3, const int &value4,
                              int value5);
    virtual void onRequest16Rejected(int reason);
    virtual void onResponse21(const int &value0, const int &value1);
    virtual void onResponse22(const int &value0);
    virtual void onRequest17Rejected(int reason);
    virtual void onResponse23(const int &value0);
    virtual void onResponse26(const int &value0);
    virtual void onResponse27(const int &value0);
    virtual void onResponse28(const int &value0);
    virtual void onResponse24(const int &value0, const int &value1);
    virtual void onResponse25(const int &value0, int value1, int value2);
    virtual void onRequest14Rejected(int reason);
    virtual void onResponse17(const int &value0);
    virtual void onResponse18(const int &value0);
    virtual void onRequest18Rejected(int reason);
    virtual void onResponse29(const int &value0);
    virtual void onRequest19Rejected(int reason);
    virtual void onResponse30(const int &value0);
    virtual void onResponse31(const int &value0);
    virtual void onRequest20Rejected(int reason);
    virtual void onResponse32(const int &value0);
    virtual void onRequest21Rejected(int reason);
    virtual void onResponse33(const int &value0, const int &value1);
    virtual void onRequest25Rejected(int reason);
    virtual void onResponse34(int value0, const int &value1, const int &value2);
    virtual void onRequest26Rejected(int reason);
    virtual void onResponse35(const int &value0, const int &value1);
    virtual void onRequest27Rejected(int reason);
    virtual void onResponse36(const int &value0, const int &value1);
    virtual void onRequest28Rejected(int reason);
    virtual void onResponse37(const int &value0, const int &value1);
    virtual void onRequest29Rejected(int reason);
    virtual void onResponse38(int value0, const int &value1, const int &value2);
    virtual void onRequest30Rejected(int reason);
    virtual void onResponse39(const int &value0, const int &value1);
    virtual void onRequest31Rejected(int reason);
    virtual void onResponse40(const int &value0, const int &value1);
    virtual void onRequest32Rejected(int reason);
    virtual void onResponse41(const int &value0, const int &value1);
    virtual void onRequest33Rejected(int reason);
    virtual void onResponse42(const int &value0, const int &value1);
    virtual void onRequest34Rejected(int reason);
    virtual void onResponse43(const int &value0, const int &value1);
    virtual void onRequest35Rejected(int reason);
    virtual void onResponse44(const int &value0, const int &value1);
    virtual void onRequest36Rejected(int reason);
    virtual void onResponse45(const int &value0, const int &value1);
    virtual void onRequest37Rejected(int reason);
    virtual void onResponse46(const int &value0, const int &value1);
    virtual void onRequest38Rejected(int reason);
    virtual void onResponse47(const int &value0, const int &value1);
    virtual void onRequest39Rejected(int reason);
    virtual void onResponse48(const int &value0, const int &value1);
    virtual void onRequest40Rejected(int reason);
    virtual void onResponse49(const int &value0, const int &value1);
    virtual void onRequest41Rejected(int reason);
    virtual void onResponse50(const int &value0);
    virtual void onRequestFailed(unsigned id);

private:
    void onResponse(int type, unsigned id) __attribute__((always_inline));

    char m_4[16];
    CSGTelephonyDevicePhoneProxy *m_proxy;
    int m_sequence;
};

inline void CSGTelephonyDevicePhoneClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000025:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse37(value0, value1);
                return;
            }
        }
        break;
    case 0x80000022:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state556;
            const int &value0 = m_proxy->m_value736;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state564;
            const int &value1 = m_proxy->m_value568;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state560;
            const int &value2 = m_proxy->m_value580;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse34(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state444;
            const int &value1 = m_proxy->m_value576;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse1(value0, value1);
                return;
            }
        }
        break;
    case 0x80000007:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state464;
            const int &value1 = m_proxy->m_value628;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse7(value0, value1);
                return;
            }
        }
        break;
    case 0x80000006:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state460;
            const int &value1 = m_proxy->m_value624;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse6(value0, value1);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state440;
            const int &value1 = m_proxy->m_value572;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse0(value0, value1);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state456;
            const int &value1 = m_proxy->m_value620;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse4(value0, value1);
                return;
            }
        }
        break;
    case 0x80000023:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse35(value0, value1);
                return;
            }
        }
        break;
    case 0x80000024:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse36(value0, value1);
                return;
            }
        }
        break;
    case 0x80000027:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse39(value0, value1);
                return;
            }
        }
        break;
    case 0x80000031:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse49(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse45(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002e:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse46(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002f:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse47(value0, value1);
                return;
            }
        }
        break;
    case 0x80000030:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse48(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse44(value0, value1);
                return;
            }
        }
        break;
    case 0x80000026:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state556;
            const int &value0 = m_proxy->m_value736;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state564;
            const int &value1 = m_proxy->m_value568;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state560;
            const int &value2 = m_proxy->m_value580;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse38(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000011:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse17(value0);
                return;
            }
        }
        break;
    case 0x80000012:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse18(value0);
                return;
            }
        }
        break;
    case 0x8000002a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse42(value0, value1);
                return;
            }
        }
        break;
    case 0x80000029:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse41(value0, value1);
                return;
            }
        }
        break;
    case 0x8000002b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse43(value0, value1);
                return;
            }
        }
        break;
    case 0x8000000a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state484;
            const int &value1 = m_proxy->m_value652;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state488;
            const int &value2 = m_proxy->m_value656;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse10(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state448;
            const int &value1 = m_proxy->m_value584;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state452;
            const int &value2 = m_proxy->m_value588;
            bool valid2 = valid1 && state2 == Valid;
            int state3 = m_proxy->m_state560;
            const int &value3 = m_proxy->m_value580;
            bool valid3 = valid2 && state3 == Valid;
            if (valid3) {
                onResponse3(value0, value1, value2, value3);
                return;
            }
        }
        break;
    case 0x80000021:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state552;
            const int &value0 = m_proxy->m_value732;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state564;
            const int &value1 = m_proxy->m_value568;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse33(value0, value1);
                return;
            }
        }
        break;
    case 0x80000008:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state468;
            const int &value1 = m_proxy->m_value636;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state472;
            const int &value2 = m_proxy->m_value640;
            bool valid2 = valid1 && state2 == Valid;
            int state3 = m_proxy->m_state476;
            const int &value3 = m_proxy->m_value644;
            bool valid3 = valid2 && state3 == Valid;
            int state4 = m_proxy->m_state480;
            const int &value4 = m_proxy->m_value648;
            bool valid4 = valid3 && state4 == Valid;
            if (valid4) {
                onResponse8(value0, value1, value2, value3, value4);
                return;
            }
        }
        break;
    case 0x8000001f:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state548;
            const int &value0 = m_proxy->m_value728;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse31(value0);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse5(value0);
                return;
            }
        }
        break;
    case 0x80000028:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse40(value0, value1);
                return;
            }
        }
        break;
    case 0x8000001a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse26(value0);
                return;
            }
        }
        break;
    case 0x8000000d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse13(value0);
                return;
            }
        }
        break;
    case 0x8000000e:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state492;
            const int &value1 = m_proxy->m_value680;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse14(value0, value1);
                return;
            }
        }
        break;
    case 0x8000001b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse27(value0);
                return;
            }
        }
        break;
    case 0x8000001c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse28(value0);
                return;
            }
        }
        break;
    case 0x8000000f:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse15(value0);
                return;
            }
        }
        break;
    case 0x80000010:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state496;
            const int &value1 = m_proxy->m_value684;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state512;
            const int &value2 = m_proxy->m_value676;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse16(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000013:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse19(value0);
                return;
            }
        }
        break;
    case 0x80000014:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state544;
            const int &value1 = m_proxy->m_value688;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state504;
            const int &value2 = m_proxy->m_value692;
            bool valid2 = valid1 && state2 == Valid;
            int state3 = m_proxy->m_state508;
            const int &value3 = m_proxy->m_value696;
            bool valid3 = valid2 && state3 == Valid;
            int state4 = m_proxy->m_state512;
            const int &value4 = m_proxy->m_value676;
            bool valid4 = valid3 && state4 == Valid;
            int state5 = m_proxy->m_state516;
            const int &value5 = m_proxy->m_value700;
            bool valid5 = valid4 && state5 == Valid;
            if (valid5) {
                onResponse20(value0, value1, value2, value3, value4, value5);
                return;
            }
        }
        break;
    case 0x8000000b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse11(value0);
                return;
            }
        }
        break;
    case 0x8000000c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state500;
            const int &value0 = m_proxy->m_value672;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state512;
            const int &value1 = m_proxy->m_value676;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse12(value0, value1);
                return;
            }
        }
        break;
    case 0x80000015:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state520;
            const int &value1 = m_proxy->m_value704;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse21(value0, value1);
                return;
            }
        }
        break;
    case 0x80000016:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state520;
            const int &value0 = m_proxy->m_value704;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse22(value0);
                return;
            }
        }
        break;
    case 0x80000017:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse23(value0);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state560;
            const int &value1 = m_proxy->m_value580;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse2(value0, value1);
                return;
            }
        }
        break;
    case 0x8000001e:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse30(value0);
                return;
            }
        }
        break;
    case 0x80000032:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse50(value0);
                return;
            }
        }
        break;
    case 0x8000001d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse29(value0);
                return;
            }
        }
        break;
    case 0x80000009:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse9(value0);
                return;
            }
        }
        break;
    case 0x80000018:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state524;
            const int &value0 = m_proxy->m_value708;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state528;
            const int &value1 = m_proxy->m_value712;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse24(value0, value1);
                return;
            }
        }
        break;
    case 0x80000019:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state532;
            const int &value0 = m_proxy->m_value716;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state536;
            const int &value1 = m_proxy->m_value720;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state540;
            const int &value2 = m_proxy->m_value724;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse25(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000020:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state564;
            const int &value0 = m_proxy->m_value568;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse32(value0);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGTelephonyDevicePhoneClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(774, sCSGTelephonyDevicePhoneClientBaseCpp);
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
            state = m_proxy->m_state380;
            onAttribute0(m_proxy->m_value100, state);
            break;
        case 0xc0000001:
            state = m_proxy->m_state384;
            onAttribute1(m_proxy->m_value104, state);
            break;
        case 0xc0000003:
            state = m_proxy->m_state392;
            onAttribute3(m_proxy->m_value120, state);
            break;
        case 0xc0000002:
            state = m_proxy->m_state388;
            onAttribute2(m_proxy->m_value140, state);
            break;
        case 0xc0000004:
            state = m_proxy->m_state396;
            onAttribute4(m_proxy->m_value144, state);
            break;
        case 0xc0000005:
            state = m_proxy->m_state400;
            onAttribute5(m_proxy->m_value152, state);
            break;
        case 0xc0000006:
            state = m_proxy->m_state404;
            onAttribute6(m_proxy->m_value156, state);
            break;
        case 0xc0000007:
            state = m_proxy->m_state408;
            onAttribute7(m_proxy->m_value316, state);
            break;
        case 0xc0000008:
            state = m_proxy->m_state412;
            onAttribute8(m_proxy->m_value320, state);
            break;
        case 0xc0000009:
            state = m_proxy->m_state416;
            onAttribute9(m_proxy->m_value356, state);
            break;
        case 0xc000000a:
            state = m_proxy->m_state420;
            onAttribute10(m_proxy->m_value360, state);
            break;
        case 0xc000000b:
            state = m_proxy->m_state424;
            onAttribute11(m_proxy->m_value364, state);
            break;
        case 0xc000000c:
            state = m_proxy->m_state428;
            onAttribute12(m_proxy->m_value368, state);
            break;
        case 0xc000000d:
            state = m_proxy->m_state432;
            onAttribute13(m_proxy->m_value372, state);
            break;
        case 0xc000000e:
            state = m_proxy->m_state436;
            onAttribute14(m_proxy->m_value376, state);
            break;
        }
        break;
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        switch (id) {
        case 28:
            onRequest28Rejected(type);
            break;
        case 25:
            onRequest25Rejected(type);
            break;
        case 1:
            onRequest1Rejected(type);
            break;
        case 7:
            onRequest7Rejected(type);
            break;
        case 6:
            onRequest6Rejected(type);
            break;
        case 0:
            onRequest0Rejected(type);
            break;
        case 4:
            onRequest4Rejected(type);
            break;
        case 26:
            onRequest26Rejected(type);
            break;
        case 27:
            onRequest27Rejected(type);
            break;
        case 30:
            onRequest30Rejected(type);
            break;
        case 40:
            onRequest40Rejected(type);
            break;
        case 36:
            onRequest36Rejected(type);
            break;
        case 37:
            onRequest37Rejected(type);
            break;
        case 38:
            onRequest38Rejected(type);
            break;
        case 39:
            onRequest39Rejected(type);
            break;
        case 35:
            onRequest35Rejected(type);
            break;
        case 29:
            onRequest29Rejected(type);
            break;
        case 14:
            onRequest14Rejected(type);
            break;
        case 33:
            onRequest33Rejected(type);
            break;
        case 32:
            onRequest32Rejected(type);
            break;
        case 34:
            onRequest34Rejected(type);
            break;
        case 10:
            onRequest10Rejected(type);
            break;
        case 3:
            onRequest3Rejected(type);
            break;
        case 22:
            onRequest22Rejected(type);
            break;
        case 21:
            onRequest21Rejected(type);
            break;
        case 8:
            onRequest8Rejected(type);
            break;
        case 5:
            onRequest5Rejected(type);
            break;
        case 31:
            onRequest31Rejected(type);
            break;
        case 12:
            onRequest12Rejected(type);
            break;
        case 13:
            onRequest13Rejected(type);
            break;
        case 24:
            onRequest24Rejected(type);
            break;
        case 15:
            onRequest15Rejected(type);
            break;
        case 11:
            onRequest11Rejected(type);
            break;
        case 16:
            onRequest16Rejected(type);
            break;
        case 17:
            onRequest17Rejected(type);
            break;
        case 2:
            onRequest2Rejected(type);
            break;
        case 23:
            onRequest23Rejected(type);
            break;
        case 19:
            onRequest19Rejected(type);
            break;
        case 41:
            onRequest41Rejected(type);
            break;
        case 18:
            onRequest18Rejected(type);
            break;
        case 9:
            onRequest9Rejected(type);
            break;
        case 20:
            onRequest20Rejected(type);
            break;
        }
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
