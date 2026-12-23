/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBString.h"

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &version) __asm__("FUN_0806d09c");

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CTmcEventList {
public:
    CTmcEventList &operator=(const CTmcEventList &other) __asm__("FUN_080eda8c");

private:
    int m_0[5];
};

class CTmcEventRange {
public:
    CTmcEventRange &operator=(const CTmcEventRange &other) __asm__("FUN_080ed91c");

private:
    int m_0[9];
};

class CTmcMessageDetails {
public:
    CTmcMessageDetails &operator=(const CTmcMessageDetails &other) __asm__("FUN_080ec240");

private:
    int m_0[8];
};

struct CSGTmcWndCmdAttributes {
    const int &first() const { return m_first; }
    const int &last() const { return m_last; }
    const int &selection() const { return m_selection; }
    const CTmcMessageDetails &details() const { return m_details; }

    int m_state;
    short m_count;
    CHBString m_name;
    int m_first;
    CTmcEventList m_events;
    int m_last;
    int m_selection;
    bool m_available;
    CTmcEventRange m_range;
    CTmcMessageDetails m_details;
};

class CSGTmcWndCmdNotification {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const CSGTmcWndCmdAttributes &attributes() const { return m_attributes; }

    char m_0[32];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    int m_status;
    int m_48[2];
    CSGTmcWndCmdAttributes m_attributes;
};

struct CHBProxyInfo {
    char m_0[28];
    const unsigned *m_attributes;
};

extern const CHBProxyInfo proxyInfo __asm__("d_09d0f480");

class CSGTmcWndCmdProxy {
public:
    void handleMessage(const CSGTmcWndCmdNotification &message) __asm__("FUN_08d5f5a0");

private:
    enum State { INVALID = 1, VALID = 2 };

    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");

    char m_0[36];
    CInterfaceVersion m_version;
    char m_42[58];
    int m_state;
    short m_count;
    CHBString m_name;
    int m_first;
    CTmcEventList m_events;
    int m_last;
    int m_selection;
    bool m_available;
    int m_148[10];
    CTmcEventRange m_range;
    CTmcMessageDetails m_details;
};

void CSGTmcWndCmdProxy::handleMessage(const CSGTmcWndCmdNotification &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? VALID : INVALID);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_state = message.attributes().m_state;
                break;
            case 0xc0000001:
                m_count = message.attributes().m_count;
                break;
            case 0xc0000002:
                m_name = message.attributes().m_name;
                break;
            case 0xc0000003:
                m_first = message.attributes().first();
                break;
            case 0xc0000004:
                m_events = message.attributes().m_events;
                break;
            case 0xc0000005:
                m_last = message.attributes().last();
                break;
            case 0xc0000006:
                m_selection = message.attributes().selection();
                break;
            case 0xc0000007:
                m_available = message.attributes().m_available;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? VALID : INVALID);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_range = message.attributes().m_range;
                break;
            case 0x80000001:
                m_details = message.attributes().details();
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned mapped = proxyInfo.m_attributes[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, INVALID);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
