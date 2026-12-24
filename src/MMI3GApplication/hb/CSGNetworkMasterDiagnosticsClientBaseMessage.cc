/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09a1a5b4");

enum ENetworkMasterDiagnosticsState {
    NetworkMasterDiagnosticsStateMax = 0x7fffffff
};

struct CNetworkMasterDiagnosticsValue100 {
    int m_0;
};

struct CNetworkMasterDiagnosticsValue104 {
    int m_0;
};

struct CNetworkMasterDiagnosticsValue108 {
    int m_0;
};

struct CNetworkMasterDiagnosticsValue112 {
    int m_0;
};

struct CNetworkMasterDiagnosticsValue116 {
    int m_0;
};

struct CNetworkMasterDiagnosticsValue120 {
    int m_0;
};

struct CNetworkMasterDiagnosticsValue152 {
    int m_0;
};

class CSGNetworkMasterDiagnosticsBroker {
public:
    char m_0[100];
    CNetworkMasterDiagnosticsValue100 m_100;
    CNetworkMasterDiagnosticsValue104 m_104;
    CNetworkMasterDiagnosticsValue108 m_108;
    CNetworkMasterDiagnosticsValue112 m_112;
    CNetworkMasterDiagnosticsValue116 m_116;
    CNetworkMasterDiagnosticsValue120 m_120;
    int m_states[6];
    int m_responseStates[1];
    CNetworkMasterDiagnosticsValue152 m_152;
};

class CSGNetworkMasterDiagnosticsClientBase {
public:
    virtual ~CSGNetworkMasterDiagnosticsClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09373bb0");
    virtual void onValue100(const CNetworkMasterDiagnosticsValue100 &value, const ENetworkMasterDiagnosticsState &state);
    virtual void onValue104(const CNetworkMasterDiagnosticsValue104 &value, const ENetworkMasterDiagnosticsState &state);
    virtual void onValue108(const CNetworkMasterDiagnosticsValue108 &value, const ENetworkMasterDiagnosticsState &state);
    virtual void onValue112(const CNetworkMasterDiagnosticsValue112 &value, const ENetworkMasterDiagnosticsState &state);
    virtual void onValue116(const CNetworkMasterDiagnosticsValue116 &value, const ENetworkMasterDiagnosticsState &state);
    virtual void onValue120(const CNetworkMasterDiagnosticsValue120 &value, const ENetworkMasterDiagnosticsState &state);
    virtual void onCommand0(int id);
    virtual void onCommand1(int id);
    virtual void onResponse0(const CNetworkMasterDiagnosticsValue152 &result);
    virtual void responseInvalid(int code);

private:
    int m_4[4];
    CSGNetworkMasterDiagnosticsBroker *m_broker;
    int m_24;
};

void CSGNetworkMasterDiagnosticsClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(171, sourceFile);
        return;
    }
    int id = msg->m_id;
    unsigned code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    ENetworkMasterDiagnosticsState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch (code) {
        case 0xc0000003:
            value = (ENetworkMasterDiagnosticsState)m_broker->m_states[3];
            onValue100(m_broker->m_100, value);
            break;
        case 0xc0000002:
            value = (ENetworkMasterDiagnosticsState)m_broker->m_states[2];
            onValue104(m_broker->m_104, value);
            break;
        case 0xc0000001:
            value = (ENetworkMasterDiagnosticsState)m_broker->m_states[1];
            onValue108(m_broker->m_108, value);
            break;
        case 0xc0000004:
            value = (ENetworkMasterDiagnosticsState)m_broker->m_states[4];
            onValue112(m_broker->m_112, value);
            break;
        case 0xc0000005:
            value = (ENetworkMasterDiagnosticsState)m_broker->m_states[5];
            onValue116(m_broker->m_116, value);
            break;
        case 0xc0000000:
            value = (ENetworkMasterDiagnosticsState)m_broker->m_states[0];
            onValue120(m_broker->m_120, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (code) {
        case 0:
            onCommand0(id);
            break;
        case 1:
            onCommand1(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        switch (code) {
        case 0x80000000:
            if (id == 0x200) {
                int state = m_broker->m_responseStates[0];
                const CNetworkMasterDiagnosticsValue152 &result = m_broker->m_152;
                if (state == 2) {
                    onResponse0(result);
                    return;
                }
            }
            break;
        }
        responseInvalid(code);
        break;
    }
}
