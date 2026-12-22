/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBProxy.h"

class CSGDisplayManagementMessage : public CHBProxyMessage {
public:
    const int &getDisplay() const { return m_display; }
    const int &getWidth() const { return m_width; }
    const int &getHeight() const { return m_height; }
    const int &getDisplayable() const { return m_displayable; }
    const int &getResult() const { return m_result; }
    const int &getContext() const { return m_context; }
    const int &getValue1() const { return m_value1; }
    const int &getValue2() const { return m_value2; }
    const int &getValue3() const { return m_value3; }
    const int &getValue4() const { return m_value4; }

private:
    int m_display;
    int m_width;
    int m_height;
    int m_displayable;
    int m_result;
    int m_context;
    int m_value1;
    int m_value2;
    int m_value3;
    int m_value4;
};

class CSGDisplayManagementResponseProxy : public CHBProxy {
public:
    void handleMessage(const CSGDisplayManagementMessage &message) __asm__("FUN_085f5d0c");

private:
    static CHBProxyRequestMap s_requests __asm__("d_09ce2884");

    int m_100[10];
    int m_display;
    int m_width;
    int m_height;
    int m_displayable;
    int m_result;
    int m_context;
    int m_value1;
    int m_value2;
    int m_value3;
    int m_value4;
};

void CSGDisplayManagementResponseProxy::handleMessage(const CSGDisplayManagementMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned responseId = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000002:
                m_display = message.getDisplay();
                m_width = message.getWidth();
                m_height = message.getHeight();
                break;
            case 0x80000003:
                m_displayable = message.getDisplayable();
                m_result = message.getResult();
                break;
            case 0x80000000:
                m_display = message.getDisplay();
                m_result = message.getResult();
                break;
            case 0x80000001:
                m_display = message.getDisplay();
                m_result = message.getResult();
                break;
            case 0x80000004:
                m_result = message.getResult();
                m_context = message.getContext();
                break;
            case 0x80000005:
                m_display = message.getDisplay();
                m_result = message.getResult();
                m_value1 = message.getValue1();
                break;
            case 0x80000006:
                m_display = message.getDisplay();
                m_result = message.getResult();
                m_value2 = message.getValue2();
                break;
            case 0x80000007:
                m_display = message.getDisplay();
                m_result = message.getResult();
                m_value3 = message.getValue3();
                break;
            case 0x80000008:
                m_display = message.getDisplay();
                m_result = message.getResult();
                m_value4 = message.getValue4();
                break;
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
