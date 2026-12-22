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

extern const char sCSGTelephonyDeviceDialUpClientBaseCpp[] __asm__("s_0996ff04");

enum { Valid = 2 };

struct CSGTelephonyDeviceDialUpProxy {
    char m_0[100];
    int m_value100;
    char m_104[4];
    int m_state108;
    int m_state112;
    int m_state116;
    int m_value120;
    int m_value124;
};

class CSGTelephonyDeviceDialUpClientBase {
public:
    virtual ~CSGTelephonyDeviceDialUpClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdd008");
    virtual void onAttribute0(const int &value, const int &state);
    virtual void onRequest0Rejected(int reason);
    virtual void onResponse0(const int &value0);
    virtual void onRequest2Rejected(int reason);
    virtual void onResponse3(const int &value0);
    virtual void onRequest1Rejected(int reason);
    virtual void onResponse1(const int &value0);
    virtual void onResponse2();
    virtual void onRequest3Rejected(int reason);
    virtual void onResponse4(const int &value0, const int &value1);
    virtual void onRequestFailed(unsigned id);

private:
    void onResponse(int type, unsigned id);

    char m_4[16];
    CSGTelephonyDeviceDialUpProxy *m_proxy;
    int m_sequence;
};

inline void CSGTelephonyDeviceDialUpClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state112;
            const int &value0 = m_proxy->m_value120;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse1(value0);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            onResponse2();
            return;
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state112;
            const int &value0 = m_proxy->m_value120;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state116;
            const int &value1 = m_proxy->m_value124;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse4(value0, value1);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state112;
            const int &value0 = m_proxy->m_value120;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse0(value0);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state112;
            const int &value0 = m_proxy->m_value120;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse3(value0);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGTelephonyDeviceDialUpClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(172, sCSGTelephonyDeviceDialUpClientBaseCpp);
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
            state = m_proxy->m_state108;
            onAttribute0(m_proxy->m_value100, state);
            break;
        }
        break;
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        switch (id) {
        case 1:
            onRequest1Rejected(type);
            break;
        case 3:
            onRequest3Rejected(type);
            break;
        case 0:
            onRequest0Rejected(type);
            break;
        case 2:
            onRequest2Rejected(type);
            break;
        }
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
