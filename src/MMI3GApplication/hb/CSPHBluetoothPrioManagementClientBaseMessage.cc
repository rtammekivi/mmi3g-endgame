/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_099d2fdc");

struct CSPHBluetoothPrioManagementValue100 {
    int m_0;
};

struct CSPHBluetoothPrioManagementValue104 {
    int m_0;
};

struct CSPHBluetoothPrioManagementValue108 {
    int m_0;
};

struct CSPHBluetoothPrioManagementValue112 {
    int m_0[4];
};

struct CSPHBluetoothPrioManagementValue128 {
    int m_0;
};

enum CSPHBluetoothPrioManagementState {
    cSPHBluetoothPrioManagementStateMax = 0x7fffffff
};

class CSPHBluetoothPrioManagementClientBaseBroker {
public:
    int m_0[25];
    CSPHBluetoothPrioManagementValue100 m_100;
    CSPHBluetoothPrioManagementValue104 m_104;
    CSPHBluetoothPrioManagementValue108 m_108;
    CSPHBluetoothPrioManagementValue112 m_112;
    CSPHBluetoothPrioManagementValue128 m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148;
};

class CSPHBluetoothPrioManagementClientBase {
public:
    virtual ~CSPHBluetoothPrioManagementClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0913b0a4");
    virtual void vf3(const CSPHBluetoothPrioManagementValue100 &value1, const CSPHBluetoothPrioManagementState &state, int value3);
    virtual void vf4(const CSPHBluetoothPrioManagementValue104 &value1, const CSPHBluetoothPrioManagementState &state, int value3);
    virtual void vf5(const CSPHBluetoothPrioManagementValue108 &value1, const CSPHBluetoothPrioManagementState &state, int value3);
    virtual void vf6(const CSPHBluetoothPrioManagementValue112 &value1, const CSPHBluetoothPrioManagementState &state, int value3);
    virtual void vf7(const CSPHBluetoothPrioManagementValue128 &value1, const CSPHBluetoothPrioManagementState &state, int value3);
    virtual void vf8(int id);
    virtual void vf9(int id);

private:
    int m_4[4];
    CSPHBluetoothPrioManagementClientBaseBroker *m_broker;
    int m_24;
};

void CSPHBluetoothPrioManagementClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(158, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    CSPHBluetoothPrioManagementState value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (CSPHBluetoothPrioManagementState)m_broker->m_132;
            vf3(m_broker->m_100, value, code);
            break;
        case 0xc0000001:
            value = (CSPHBluetoothPrioManagementState)m_broker->m_136;
            vf4(m_broker->m_104, value, code);
            break;
        case 0xc0000002:
            value = (CSPHBluetoothPrioManagementState)m_broker->m_140;
            vf5(m_broker->m_108, value, code);
            break;
        case 0xc0000003:
            value = (CSPHBluetoothPrioManagementState)m_broker->m_144;
            vf6(m_broker->m_112, value, code);
            break;
        case 0xc0000004:
            value = (CSPHBluetoothPrioManagementState)m_broker->m_148;
            vf7(m_broker->m_128, value, code);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x0:
            vf8(id);
            break;
        case 0x1:
            vf9(id);
            break;
        }
        break;
    }
}
