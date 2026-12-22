/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_version[3];
};

class CHddMgrDebugNotification {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");

    const int &debugModeResult() const { return m_debugModeResult; }
    const int &error() const { return m_error; }
    const int &stateResult() const { return m_stateResult; }
    const int &driveStatusResult() const { return m_driveStatusResult; }
    const int &temperatureResult() const { return m_temperatureResult; }
    const int &heightResult() const { return m_heightResult; }

    int m_0[8];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    int m_44[3];
    int m_debugMode;
    int m_debugModeResult;
    int m_error;
    int m_stateResult;
    int m_driveStatusResult;
    int m_temperatureResult;
    int m_heightResult;
};

struct CHddMgrDebugInterface {
    int m_0[7];
    const unsigned *m_responseIds;
};

extern const CHddMgrDebugInterface hddMgrDebugInterface __asm__("d_09cdfb48");

class CHddMgrDebugProxy {
public:
    void handleMessage(const CHddMgrDebugNotification &message) __asm__("FUN_085383d8");

private:
    void setState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned originalId, unsigned type, int sequence) __asm__("FUN_08093a20");

    int m_0[9];
    CInterfaceVersion m_version;
    char m_42[58];
    int m_debugMode;
    int m_104[7];
    int m_debugModeResult;
    int m_error;
    int m_stateResult;
    int m_driveStatusResult;
    int m_temperatureResult;
    int m_heightResult;
};

void CHddMgrDebugProxy::handleMessage(const CHddMgrDebugNotification &message)
{
    unsigned type = message.m_type;
    unsigned originalId = message.m_id;
    unsigned id = originalId;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setState(originalId, valid ? 2 : 1);
        if (valid) {
            switch (originalId) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_debugMode = message.m_debugMode;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setState(originalId, valid ? 2 : 1);
        if (valid) {
            switch (originalId) {
            case 0x80000001:
                m_debugModeResult = message.debugModeResult();
                m_error = message.error();
                break;
            case 0x80000000:
                m_stateResult = message.stateResult();
                m_error = message.error();
                break;
            case 0x80000002:
                m_driveStatusResult = message.driveStatusResult();
                m_error = message.error();
                break;
            case 0x80000003:
                m_temperatureResult = message.temperatureResult();
                m_error = message.error();
                break;
            case 0x80000004:
                m_heightResult = message.heightResult();
                m_error = message.error();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned response = hddMgrDebugInterface.m_responseIds[originalId];
        if (response <= 0xbfffffff) {
            setState(response, 1);
            id = response;
        }
        break;
    }
    }
    dispatch(id, originalId, type, message.m_sequence);
}
