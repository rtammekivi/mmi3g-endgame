/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

class CSPDiagSerMessage : public CHBProxyMessage {
public:
    const int &getStatus() const { return m_status; }
    const int &getResult() const { return m_result; }
    const int &getValue() const { return m_value; }

private:
    int m_status;
    int m_result;
    int m_value;
};

class CSPDiagSerProxy : public CHBProxy {
public:
    void handleMessage(const CSPDiagSerMessage &message) __asm__("FUN_085f3934");

private:
    static CHBProxyRequestMap s_requests __asm__("d_09ce2834");

    int m_status;
    int m_104[3];
    int m_result;
    int m_value;
};

void CSPDiagSerProxy::handleMessage(const CSPDiagSerMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned responseId = id;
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
                m_status = message.getStatus();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000) {
                m_result = message.getResult();
                m_value = message.getValue();
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned attribute = s_requests.m_responseIds[id];
        if (attribute < 0xc0000000) {
            setAttributeState(attribute, 1);
            responseId = attribute;
        }
        break;
    }
    }
    dispatch(responseId, id, type, message.m_sequence);
}
