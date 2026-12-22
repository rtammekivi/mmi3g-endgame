/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"
#include "CHBString.h"

extern CHBProxyRequestMap requestMap __asm__("d_09d7697c");

class CSGBrowserListenerProxyPayload {
public:
    const int &result() const { return m_result; }
    const int &position() const { return m_position; }
    const int &count() const { return m_count; }
    const int &total() const { return m_total; }
    const CHBString &name() const { return m_name; }
    const CHBString &path() const { return m_path; }
    const CHBString &title() const { return m_title; }
    const int &handle() const { return m_handle; }
    const int &state() const { return m_state; }
    const int &mode() const { return m_mode; }

private:
    int m_result;
    int m_position;
    int m_count;
    int m_total;
    CHBString m_name;
    CHBString m_path;
    CHBString m_title;
    int m_handle;
    int m_state;
    int m_mode;
};

class CSGBrowserListenerProxyMessage : public CHBProxyMessage {
public:
    const CSGBrowserListenerProxyPayload &payload() const { return m_payload; }

private:
    CSGBrowserListenerProxyPayload m_payload;
};

class CSGBrowserListenerProxy : public CHBProxy {
public:
    void handleMessage(const CSGBrowserListenerProxyMessage &msg) __asm__("FUN_08f64bc0");

private:
    char m_pad[40];
    int m_result;
    int m_position;
    int m_count;
    int m_total;
    CHBString m_name;
    CHBString m_path;
    CHBString m_title;
    int m_handle;
    int m_state;
    int m_mode;
};

void CSGBrowserListenerProxy::handleMessage(const CSGBrowserListenerProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
    unsigned responseId = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000007:
                m_result = msg.payload().result();
                break;
            case 0x80000005:
                m_position = msg.payload().position();
                m_count = msg.payload().count();
                m_total = msg.payload().total();
                break;
            case 0x80000000:
                m_name = msg.payload().name();
                m_result = msg.payload().result();
                break;
            case 0x80000001:
                m_path = msg.payload().path();
                m_title = msg.payload().title();
                m_result = msg.payload().result();
                break;
            case 0x80000003:
                m_handle = msg.payload().handle();
                break;
            case 0x80000004:
                m_name = msg.payload().name();
                m_handle = msg.payload().handle();
                break;
            case 0x80000006:
                m_state = msg.payload().state();
                break;
            case 0x80000008:
                m_mode = msg.payload().mode();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned request = requestMap.m_responseIds[id];
        if (request < 0xc0000000) {
            setAttributeState(request, 1);
            responseId = request;
        }
        break;
    }
    }
    dispatch(responseId, id, type, msg.m_sequence);
}
