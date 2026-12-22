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

extern const char sCSGVCardClientBaseCpp[] __asm__("s_099700a0");

enum { Valid = 2 };

struct CSGVCardProxy {
    char m_0[100];
    int m_state100;
    int m_state104;
    int m_state108;
    int m_state112;
    int m_state116;
    int m_state120;
    int m_state124;
    int m_state128;
    int m_value132;
    int m_value136;
    int m_value140;
    int m_value144;
    int m_value148;
    int m_value152;
    int m_value156;
    int m_value160;
};

class CSGVCardClientBase {
public:
    virtual ~CSGVCardClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdde74");
    virtual void onRequest0Rejected(int reason);
    virtual void onResponse0(const int &value0);
    virtual void onRequest1Rejected(int reason);
    virtual void onResponse1(const int &value0, int value1);
    virtual void onResponse2(int value0);
    virtual void onResponse3(const int &value0, int value1, int value2);
    virtual void onRequest2Rejected(int reason);
    virtual void onResponse4(const int &value0);
    virtual void onResponse5(int value0);
    virtual void onRequestFailed(unsigned id);

private:
    void onResponse(int type, unsigned id);

    char m_4[16];
    CSGVCardProxy *m_proxy;
    int m_sequence;
};

inline void CSGVCardClientBase::onResponse(int type, unsigned id)
{
    switch (id) {
    case 0x80000001:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state100;
            const int &value0 = m_proxy->m_value132;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state104;
            const int &value1 = m_proxy->m_value136;
            bool valid1 = valid0 && state1 == Valid;
            if (valid1) {
                onResponse1(value0, value1);
                return;
            }
        }
        break;
    case 0x80000004:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state116;
            const int &value0 = m_proxy->m_value156;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse4(value0);
                return;
            }
        }
        break;
    case 0x80000000:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state100;
            const int &value0 = m_proxy->m_value132;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse0(value0);
                return;
            }
        }
        break;
    case 0x80000005:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state120;
            const int &value0 = m_proxy->m_value160;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse5(value0);
                return;
            }
        }
        break;
    case 0x80000002:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state108;
            const int &value0 = m_proxy->m_value140;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            if (valid0) {
                onResponse2(value0);
                return;
            }
        }
        break;
    case 0x80000003:
        if (type == CHBMessage::Response) {
            int state0 = m_proxy->m_state112;
            const int &value0 = m_proxy->m_value144;
            bool valid = true;
            bool valid0 = valid && state0 == Valid;
            int state1 = m_proxy->m_state124;
            const int &value1 = m_proxy->m_value148;
            bool valid1 = valid0 && state1 == Valid;
            int state2 = m_proxy->m_state128;
            const int &value2 = m_proxy->m_value152;
            bool valid2 = valid1 && state2 == Valid;
            if (valid2) {
                onResponse3(value0, value1, value2);
                return;
            }
        }
        break;
    }
    onRequestFailed(id);
}

void CSGVCardClientBase::onMessage(CHBMessage *msg)
{
    if (m_proxy == 0) {
        hbAssertFailed(165, sCSGVCardClientBaseCpp);
        return;
    }
    int type = msg->m_type;
    unsigned id = msg->m_id;
    m_sequence = msg->m_sequence;
    switch (type) {
    case CHBMessage::RequestRejected:
    case CHBMessage::RequestCancelled:
        switch (id) {
        case 1:
            onRequest1Rejected(type);
            break;
        case 2:
            onRequest2Rejected(type);
            break;
        case 0:
            onRequest0Rejected(type);
            break;
        }
        break;
    case CHBMessage::Response:
    case CHBMessage::RequestError:
        onResponse(type, id);
        break;
    }
}
