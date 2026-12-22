/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"
#include "CHBString.h"

extern CHBProxyRequestMap requestMap __asm__("d_09d769cc");

struct CSGBrowserVersion {
    CSGBrowserVersion &operator=(const CSGBrowserVersion &v) __asm__("FUN_08f66b9c");
    int m_0[2];
};

struct CSGBrowserStatus {
    CSGBrowserStatus &operator=(const CSGBrowserStatus &v) __asm__("FUN_08f66bee");
    int m_0[2];
};

class CSGBrowserProxyPayload {
public:
    const CSGBrowserVersion &version() const { return m_version; }
    const CSGBrowserStatus &status() const { return m_status; }
    const int &list() const { return m_list; }
    const int &selection() const { return m_selection; }
    const int &entries() const { return m_entries; }
    const int &cursor() const { return m_cursor; }
    const int &position() const { return m_position; }
    const int &count() const { return m_count; }
    const CHBString &path() const { return m_path; }
    const CHBString &name() const { return m_name; }
    const int &info() const { return m_info; }
    const int &filter() const { return m_filter; }
    const int &result() const { return m_result; }
    const int &order() const { return m_order; }
    const int &state() const { return m_state; }
    const int &mode() const { return m_mode; }

private:
    CSGBrowserVersion m_version;
    CSGBrowserStatus m_status;
    int m_list;
    int m_selection;
    int m_entries;
    int m_cursor;
    int m_position;
    int m_count;
    CHBString m_path;
    CHBString m_name;
    int m_info;
    int m_filter;
    int m_result;
    int m_order;
    int m_state;
    int m_mode;
};

class CSGBrowserProxyMessage : public CHBProxyMessage {
public:
    const CSGBrowserProxyPayload &payload() const { return m_payload; }

private:
    CSGBrowserProxyPayload m_payload;
};

class CSGBrowserProxy : public CHBProxy {
public:
    void handleMessage(const CSGBrowserProxyMessage &msg) __asm__("FUN_08f6aa3c");

private:
    CSGBrowserVersion m_browserVersion;
    CSGBrowserStatus m_status;
    char m_pad[64];
    int m_list;
    int m_selection;
    int m_entries;
    int m_cursor;
    int m_position;
    int m_count;
    CHBString m_path;
    CHBString m_name;
    int m_info;
    int m_filter;
    int m_result;
    int m_order;
    int m_state;
    int m_mode;
};

void CSGBrowserProxy::handleMessage(const CSGBrowserProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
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
                m_version = msg.interfaceVersion();
                break;
            case 0xc0000000:
                m_browserVersion = msg.payload().version();
                break;
            case 0xc0000001:
                m_status = msg.payload().status();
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
            case 0x8000000b:
                m_list = msg.payload().list();
                break;
            case 0x80000008:
                m_selection = msg.payload().selection();
                break;
            case 0x80000007:
                m_entries = msg.payload().entries();
                break;
            case 0x8000000a:
                m_cursor = msg.payload().cursor();
                break;
            case 0x8000000d:
                m_position = msg.payload().position();
                m_count = msg.payload().count();
                m_path = msg.payload().path();
                break;
            case 0x80000002:
                m_name = msg.payload().name();
                break;
            case 0x80000001:
                m_info = msg.payload().info();
                break;
            case 0x80000009:
                m_filter = msg.payload().filter();
                break;
            case 0x80000000:
                m_result = msg.payload().result();
                break;
            case 0x8000000c:
                m_order = msg.payload().order();
                break;
            case 0x8000000e:
                m_state = msg.payload().state();
                break;
            case 0x80000006:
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
