/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"
#include "CHBString.h"

struct CSPSpeechHMINotification : public CHBProxyMessage {
    const CHBString &answer() const { return m_answer; }

    int m_state;
    CHBString m_answer;
};

class CSPSpeechHMIProxy : public CHBProxy {
public:
    void handleMessage(const CSPSpeechHMINotification &message) __asm__("FUN_089c9a34");

private:
    int m_state;
    int m_104[2];
    CHBString m_answer;
};

void CSPSpeechHMIProxy::handleMessage(const CSPSpeechHMINotification &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_state = message.m_state;
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_answer = message.m_answer;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
