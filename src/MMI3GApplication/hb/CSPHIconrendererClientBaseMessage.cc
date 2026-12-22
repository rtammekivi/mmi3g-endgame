/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0998b164");

static inline bool isValid(const int &state) { return state == 2; }

struct IconRenderingInformation {
    int m_0[5];
};

class CSPHIconrendererClientBaseBroker {
public:
    int m_0[25];
    int m_resourceIdState;
    int m_renderingInformationState;
    int m_resourceId;
    IconRenderingInformation m_renderingInformation;
};

class CSPHIconrendererClientBase {
public:
    virtual ~CSPHIconrendererClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0905e48c");
    virtual void requestTMCEventIconFailed(int id);
    virtual void requestPOIIconFailed(int id);
    virtual void requestRoadIconFailed(int id);
    virtual void responseTMCEventIcon(int resourceId);
    virtual void responsePOIIcon(int resourceId);
    virtual void responseRoadIcon(int resourceId, const IconRenderingInformation &information);
    virtual void responseUnknown(int id);

private:
    int m_4[4];
    CSPHIconrendererClientBaseBroker *m_broker;
    int m_24;
};

void CSPHIconrendererClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(147, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    bool handled;
    switch (id) {
    case 0x202:
    case 0x203:
        break;
    case 0x204:
    case 0x205:
        switch ((unsigned)code) {
        case 0x2:
            requestRoadIconFailed(id);
            break;
        case 0x1:
            requestPOIIconFailed(id);
            break;
        case 0x0:
            requestTMCEventIconFailed(id);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        handled = false;
        switch ((unsigned)code) {
        case 0x80000002:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_resourceIdState;
                const int &first = m_broker->m_resourceId;
                valid = valid && isValid(firstState);
                int secondState = m_broker->m_renderingInformationState;
                const IconRenderingInformation &second = m_broker->m_renderingInformation;
                valid = valid && isValid(secondState);
                if (valid) {
                    responseRoadIcon(first, second);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_resourceIdState;
                const int &first = m_broker->m_resourceId;
                valid = valid && isValid(firstState);
                if (valid) {
                    responsePOIIcon(first);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (id == 0x200) {
                bool valid = true;
                int firstState = m_broker->m_resourceIdState;
                const int &first = m_broker->m_resourceId;
                valid = valid && isValid(firstState);
                if (valid) {
                    responseTMCEventIcon(first);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            responseUnknown(code);
        break;
    }
}
