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

extern const char sCSGBluetoothDeviceClientBaseCpp[] __asm__("s_0996eee4");

enum { Valid = 2 };

struct CSGBluetoothDeviceProxy {
    char m_0[100];
    int m_state100;
    int m_state104;
    int m_state108;
    int m_state112;
    int m_state116;
    int m_state120;
    int m_state124;
    int m_state128;
    int m_state132;
    int m_state136;
    int m_value140;
    int m_value144;
    int m_value148;
    char m_152[32];
    int m_value184;
    char m_188[12];
    int m_value200;
    char m_204[12];
    int m_value216;
    char m_220[16];
    int m_value236;
    int m_value240;
    char m_244[16];
    int m_value260;
    int m_value264;
};

class CSGBluetoothDeviceClientBase {
public:
    virtual ~CSGBluetoothDeviceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fd1a64");
    virtual void onRequest4Rejected(int reason);
    virtual void onResponse6(const int &value0);
    virtual void onRequest5Rejected(int reason);
    virtual void onResponse7(const int &value0);
    virtual void onRequest0Rejected(int reason);
    virtual void onResponse0(const int &value0, const int &value1);
    virtual void onRequest3Rejected(int reason);
    virtual void onResponse3(const int &value0, const int &value1, const int &value2);
    virtual void onRequest1Rejected(int reason);
    virtual void onResponse1(const int &value0);
    virtual void onRequest2Rejected(int reason);
    virtual void onResponse2(const int &value0);
    virtual void onResponse4();
    virtual void onResponse5(const int &value0, const int &value1);
    virtual void onRequest6Rejected(int reason);
    virtual void onResponse8(const int &value0);
    virtual void onRequest7Rejected(int reason);
    virtual void onResponse9(const int &value0);
    virtual void onRequest8Rejected(int reason);
    virtual void onResponse10(const int &value0, const int &value1);
    virtual void onRequest9Rejected(int reason);
    virtual void onResponse11(const int &value0, const int &value1);
    virtual void onResponse12(const int &value0, const int &value1);
    virtual void onResponse13(const int &value0);
    virtual void onRequestFailed(unsigned id);

private:
    void onResponse(int type, unsigned id);

    char m_4[16];
    CSGBluetoothDeviceProxy *m_proxy;
    int m_sequence;
};

inline void CSGBluetoothDeviceClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state104;
            const int &value0 = m_proxy->m_value144;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse2(value0);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state136;
            const int &value0 = m_proxy->m_value216;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state116;
            const int &value1 = m_proxy->m_value236;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse5(value0, value1);
                return;
            }
        }
        break;
    case 0x80000007:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state128;
            const int &value0 = m_proxy->m_value140;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse7(value0);
                return;
            }
        }
        break;
    case 0x80000006:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state128;
            const int &value0 = m_proxy->m_value140;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse6(value0);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state104;
            const int &value0 = m_proxy->m_value144;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state100;
            const int &value1 = m_proxy->m_value148;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse0(value0, value1);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state104;
            const int &value0 = m_proxy->m_value144;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state108;
            const int &value1 = m_proxy->m_value184;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state112;
            const int &value2 = m_proxy->m_value200;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse3(value0, value1, value2);
                return;
            }
        }
        break;
    case 0x8000000a:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state120;
            const int &value0 = m_proxy->m_value240;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state128;
            const int &value1 = m_proxy->m_value140;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse10(value0, value1);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            onResponse4();
            return;
        }
        break;
    case 0x8000000d:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state136;
            const int &value0 = m_proxy->m_value216;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse13(value0);
                return;
            }
        }
        break;
    case 0x8000000c:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state136;
            const int &value0 = m_proxy->m_value216;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state132;
            const int &value1 = m_proxy->m_value264;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse12(value0, value1);
                return;
            }
        }
        break;
    case 0x80000008:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state128;
            const int &value0 = m_proxy->m_value140;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse8(value0);
                return;
            }
        }
        break;
    case 0x8000000b:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state124;
            const int &value0 = m_proxy->m_value260;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state128;
            const int &value1 = m_proxy->m_value140;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse11(value0, value1);
                return;
            }
        }
        break;
    case 0x80000009:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state128;
            const int &value0 = m_proxy->m_value140;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse9(value0);
                return;
            }
        }
        break;
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state104;
            const int &value0 = m_proxy->m_value144;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse1(value0);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGBluetoothDeviceClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(255, sCSGBluetoothDeviceClientBaseCpp);
        return;
    }
    int type = msg->m_type;
    unsigned id = msg->m_id;
    m_sequence = msg->m_sequence;
    switch (type) {
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        switch (id) {
        case 2:
            onRequest2Rejected(type);
            break;
        case 5:
            onRequest5Rejected(type);
            break;
        case 4:
            onRequest4Rejected(type);
            break;
        case 0:
            onRequest0Rejected(type);
            break;
        case 3:
            onRequest3Rejected(type);
            break;
        case 8:
            onRequest8Rejected(type);
            break;
        case 6:
            onRequest6Rejected(type);
            break;
        case 9:
            onRequest9Rejected(type);
            break;
        case 7:
            onRequest7Rejected(type);
            break;
        case 1:
            onRequest1Rejected(type);
            break;
        }
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
