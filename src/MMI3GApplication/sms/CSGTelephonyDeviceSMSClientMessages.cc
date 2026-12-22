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

extern const char sCSGTelephonyDeviceSMSClientBaseCpp[] __asm__("s_09970318");

enum { Valid = 2 };

struct CSGTelephonyDeviceSMSProxy {
    char m_0[100];
    int m_value100;
    int m_value104;
    int m_value108;
    int m_value112;
    int m_value116;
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
    int m_value212;
    int m_value216;
    char m_220[12];
    int m_value232;
    char m_236[12];
    int m_value248;
    char m_252[12];
    int m_value264;
    char m_268[12];
    int m_value280;
    char m_284[12];
    int m_value296;
    char m_300[12];
    int m_value312;
    char m_316[12];
    int m_value328;
    int m_value332;
    int m_value336;
    int m_value340;
    int m_value344;
    int m_value348;
    int m_value352;
    int m_value356;
    int m_value360;
    int m_value364;
};

class CSGTelephonyDeviceSMSClientBase {
public:
    virtual ~CSGTelephonyDeviceSMSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdf78c");
    virtual void onAttribute0(const int &value, const int &state);
    virtual void onAttribute4(const int &value, const int &state);
    virtual void onAttribute1(const int &value, const int &state);
    virtual void onAttribute2(const int &value, const int &state);
    virtual void onAttribute3(const int &value, const int &state);
    virtual void onRequest2Rejected(int reason);
    virtual void onResponse1(const int &value0);
    virtual void onRequest3Rejected(int reason);
    virtual void onResponse2(const int &value0, const int &value1, const int &value2);
    virtual void onRequest4Rejected(int reason);
    virtual void onResponse3(const int &value0, const int &value1, const int &value2);
    virtual void onRequest5Rejected(int reason);
    virtual void onResponse4(const int &value0, const int &value1, const int &value2, const int &value3);
    virtual void onRequest0Rejected(int reason);
    virtual void onResponse0(const int &value0, const int &value1);
    virtual void onRequest1Rejected(int reason);
    virtual void onRequest6Rejected(int reason);
    virtual void onResponse5(const int &value0, const int &value1);
    virtual void onResponse6(int value0);
    virtual void onRequest7Rejected(int reason);
    virtual void onResponse7(const int &value0, int value1);
    virtual void onRequest8Rejected(int reason);
    virtual void onResponse8(const int &value0);
    virtual void onRequest9Rejected(int reason);
    virtual void onResponse9(const int &value0, int value1, int value2);
    virtual void onResponse10(int value0, const int &value1);
    virtual void onRequest10Rejected(int reason);
    virtual void onResponse11(const int &value0);
    virtual void onRequest11Rejected(int reason);
    virtual void onResponse12(const int &value0, int value1, const int &value2);
    virtual void onRequest12Rejected(int reason);
    virtual void onResponse13(const int &value0);
    virtual void onRequestFailed(unsigned id);

private:
    void onResponse(int type, unsigned id);

    char m_4[16];
    CSGTelephonyDeviceSMSProxy *m_proxy;
    int m_sequence;
};

inline void CSGTelephonyDeviceSMSClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x8000000b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state196;
            const int &value0 = m_proxy->m_value356;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse11(value0);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state156;
            const int &value1 = m_proxy->m_value312;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse0(value0, value1);
                return;
            }
        }
        break;
    case 0x80000006:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state164;
            const int &value0 = m_proxy->m_value328;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse6(value0);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state140;
            const int &value1 = m_proxy->m_value216;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state160;
            const int &value2 = m_proxy->m_value232;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse2(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state144;
            const int &value1 = m_proxy->m_value264;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state148;
            const int &value2 = m_proxy->m_value280;
            bool valid2 = valid1 && state2 == Valid;
            int state3 = m_proxy->m_state152;
            const int &value3 = m_proxy->m_value296;
            bool valid3 = valid2 && state3 == Valid;
            if (valid3) {
                onResponse4(value0, value1, value2, value3);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state140;
            const int &value1 = m_proxy->m_value216;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state168;
            const int &value2 = m_proxy->m_value248;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse3(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x80000009:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state176;
            const int &value0 = m_proxy->m_value336;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state172;
            const int &value1 = m_proxy->m_value340;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state188;
            const int &value2 = m_proxy->m_value344;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse9(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x8000000c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state200;
            const int &value0 = m_proxy->m_value360;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state204;
            const int &value1 = m_proxy->m_value364;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state208;
            const int &value2 = m_proxy->m_value212;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse12(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x8000000a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state180;
            const int &value0 = m_proxy->m_value348;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state184;
            const int &value1 = m_proxy->m_value352;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse10(value0, value1);
                return;
            }
        }
        break;
    case 0x80000007:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state192;
            const int &value1 = m_proxy->m_value332;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse7(value0, value1);
                return;
            }
        }
        break;
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse1(value0);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state160;
            const int &value1 = m_proxy->m_value232;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse5(value0, value1);
                return;
            }
        }
        break;
    case 0x80000008:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse8(value0);
                return;
            }
        }
        break;
    case 0x8000000d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state208;
            const int &value0 = m_proxy->m_value212;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse13(value0);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGTelephonyDeviceSMSClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(308, sCSGTelephonyDeviceSMSClientBaseCpp);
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
            state = m_proxy->m_state120;
            onAttribute0(m_proxy->m_value100, state);
            break;
        case 0xc0000004:
            state = m_proxy->m_state136;
            onAttribute4(m_proxy->m_value104, state);
            break;
        case 0xc0000001:
            state = m_proxy->m_state124;
            onAttribute1(m_proxy->m_value108, state);
            break;
        case 0xc0000002:
            state = m_proxy->m_state128;
            onAttribute2(m_proxy->m_value112, state);
            break;
        case 0xc0000003:
            state = m_proxy->m_state132;
            onAttribute3(m_proxy->m_value116, state);
            break;
        }
        break;
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        switch (id) {
        case 10:
            onRequest10Rejected(type);
            break;
        case 0:
            onRequest0Rejected(type);
            break;
        case 1:
            onRequest1Rejected(type);
            break;
        case 3:
            onRequest3Rejected(type);
            break;
        case 5:
            onRequest5Rejected(type);
            break;
        case 4:
            onRequest4Rejected(type);
            break;
        case 9:
            onRequest9Rejected(type);
            break;
        case 11:
            onRequest11Rejected(type);
            break;
        case 7:
            onRequest7Rejected(type);
            break;
        case 2:
            onRequest2Rejected(type);
            break;
        case 6:
            onRequest6Rejected(type);
            break;
        case 8:
            onRequest8Rejected(type);
            break;
        case 12:
            onRequest12Rejected(type);
            break;
        }
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
