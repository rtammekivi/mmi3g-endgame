/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBStub.h"

#pragma interface

enum { REQUEST_FLAG = 0x80000000, ATTRIBUTE_FLAG = 0xc0000000, REQUEST_REJECTED = CHBStubMessage::RequestRejected, REQUEST_CANCELLED };

class CHBRequestAttributeMap {
public:
    unsigned attributeOf(unsigned request) const { return m_attributes[request]; }

private:
    int m_0[7];
    const unsigned *m_attributes;
};

extern const CHBRequestAttributeMap windowAttributes __asm__("d_09a6ca3c");
extern const CHBRequestAttributeMap dataAttributes __asm__("d_09a6cab4");

class CTmcMessageDirectory {
public:
    CTmcMessageDirectory &operator=(const CTmcMessageDirectory &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

class CTmcMessageRequests {
public:
    CTmcMessageRequests &operator=(const CTmcMessageRequests &other) __asm__("FUN_080de1d4");

private:
    int m_0[8];
};

class CTmcWindowEvents {
public:
    CTmcWindowEvents &operator=(const CTmcWindowEvents &other) __asm__("FUN_080ec240");

private:
    int m_0[49];
};

class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &other) __asm__("FUN_0806d09c");

private:
    short m_0[3];
};

struct CHBProxyMessage {
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");

    int m_0[8];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
    int m_44[2];
    int m_requestId;
};

struct CSGTmcWindowMessage : public CHBProxyMessage {
    struct Data {
        int m_first;
        CTmcWindowEvents m_events;
        int m_offset;
        int m_count;
        int m_size;
    } m_data;
};

struct CSGTmcWindowResponse : public CHBProxyMessage {
    int m_first;
    int m_count;
    CTmcMessageDirectory m_directory;
};

class CHBProxyBase {
protected:
    void setAttributeState(unsigned id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned id, unsigned request, unsigned type, int sequence) __asm__("FUN_08093a20");
    void track(unsigned request, int id, int listener) __asm__("FUN_08094130");

    int m_0[4];
    int m_lastId;
    int m_20[4];
    CInterfaceVersion m_version;
};

class CSGTmcWindowProxy : public CHBProxyBase {
public:
    void handleMessage(const CSGTmcWindowResponse &message) __asm__("FUN_080ebd14");
    int requestSetWindowPane(int listener, const CTmcWindowEvents &events, int offset, int count, int size) __asm__("FUN_080ec284");

private:
    CSGTmcWindowMessage *createMessage(int kind) __asm__("FUN_080eba40");
    void post(CSGTmcWindowMessage *message) __asm__("FUN_08093164");

    int m_44[17];
    int m_first;
    int m_count;
    CTmcMessageDirectory m_directory;
};

void CSGTmcWindowProxy::handleMessage(const CSGTmcWindowResponse &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned attribute = id;
    int isValid = 0;
    switch (type) {
    case CHBStubMessage::Response:
        isValid = 1;
    case CHBStubMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case REQUEST_FLAG:
                m_first = message.m_first;
                m_count = message.m_count;
                m_directory = message.m_directory;
                break;
            }
        }
        break;
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED: {
        unsigned requested = windowAttributes.attributeOf(id);
        if (requested < ATTRIBUTE_FLAG) {
            setAttributeState(requested, 1);
            attribute = requested;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}

int CSGTmcWindowProxy::requestSetWindowPane(int listener, const CTmcWindowEvents &events, const int offset, const int count, const int size)
{
    track(REQUEST_FLAG | 2, ++m_lastId, listener);
    CSGTmcWindowMessage *message = createMessage(1);
    CSGTmcWindowMessage::Data &data = message->m_data;
    data.m_events = events;
    data.m_offset = offset;
    data.m_count = count;
    data.m_size = size;
    message->m_requestId = m_lastId;
    post(message);
    return m_lastId;
}

struct CSGTmcDataResponse : public CHBProxyMessage {
    const int &clientId() const { return m_clientId; }
    const int &error() const { return m_error; }

    int m_version;
    CTmcMessageRequests m_requests;
    int m_clientId;
    int m_error;
};

class CSGTmcDataProxy : public CHBProxyBase {
public:
    void handleMessage(const CSGTmcDataResponse &message) __asm__("FUN_080f02f4");

private:
    int m_44[14];
    int m_interfaceVersion;
    int m_104[4];
    CTmcMessageRequests m_requests;
    int m_clientId;
    int m_error;
};

void CSGTmcDataProxy::handleMessage(const CSGTmcDataResponse &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned attribute = id;
    int isValid = 0;
    switch (type) {
    case CHBStubMessage::Attribute:
        isValid = 1;
    case CHBStubMessage::AttributeError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_interfaceVersion = message.m_version;
                break;
            }
        }
        break;
    case CHBStubMessage::Response:
        isValid = 1;
    case CHBStubMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case REQUEST_FLAG:
                m_requests = message.m_requests;
                m_clientId = message.clientId();
                break;
            case REQUEST_FLAG | 1:
                m_error = message.error();
                break;
            }
        }
        break;
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED: {
        unsigned requested = dataAttributes.attributeOf(id);
        if (requested < ATTRIBUTE_FLAG) {
            setAttributeState(requested, 1);
            attribute = requested;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}

extern const CHBRequestAttributeMap mapWindowAttributes __asm__("d_09a6c740");

class CSGMapWindow {
public:
    CSGMapWindow &operator=(const CSGMapWindow &other) __asm__("FUN_080d1930");

private:
    int m_0[8];
};

struct CSGMapWindowResponse : public CHBProxyMessage {
    int m_windowId;
    CSGMapWindow m_window;
};

class CSGMapWindowProxy : public CHBProxyBase {
public:
    void handleMessage(const CSGMapWindowResponse &message) __asm__("FUN_080d1de8");

private:
    int m_44[16];
    int m_windowId;
    CSGMapWindow m_window;
};

void CSGMapWindowProxy::handleMessage(const CSGMapWindowResponse &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned attribute = id;
    int isValid = 0;
    switch (type) {
    case CHBStubMessage::Response:
        isValid = 1;
    case CHBStubMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case REQUEST_FLAG:
                m_windowId = message.m_windowId;
                break;
            case REQUEST_FLAG | 1:
                m_windowId = message.m_windowId;
                m_window = message.m_window;
                break;
            case REQUEST_FLAG | 2:
                m_windowId = message.m_windowId;
                break;
            case REQUEST_FLAG | 3: {
                int result = message.m_windowId;
                break;
            }
            case REQUEST_FLAG | 4: {
                int result = message.m_windowId;
                break;
            }
            }
        }
        break;
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED: {
        unsigned requested = mapWindowAttributes.attributeOf(id);
        if (requested < ATTRIBUTE_FLAG) {
            setAttributeState(requested, 1);
            attribute = requested;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}

extern const CHBRequestAttributeMap commandAttributes __asm__("d_09a6cb04");

class CTmcCountryName {
public:
    CTmcCountryName &operator=(const CTmcCountryName &other) __asm__("FUN_080f1678");

private:
    short m_code;
    int m_name;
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

struct CTmcCommandAttributes {
    const char &isActive() const { return m_isActive; }
    const int &sourceCount() const { return m_sourceCount; }
    const int &first() const { return m_first; }
    const int &last() const { return m_last; }
    const int &v44() const { return m_44; }
    const int &v48() const { return m_48; }
    const char &v52() const { return m_52; }

    char m_isActive;
    CTmcCountryName m_country;
    int m_sourceCount;
    CTmcEventList m_tables;
    int m_first;
    int m_last;
    int m_44;
    int m_48;
    char m_52;
};

struct CSGTmcCmdCtrlMessage : public CHBProxyMessage {
    CTmcCommandAttributes m_attributes;
    CTmcEventRange m_range;
};

class CSGTmcCmdCtrlProxy : public CHBProxyBase {
public:
    void handleMessage(const CSGTmcCmdCtrlMessage &message) __asm__("FUN_080f2f8c");

private:
    int m_44[14];
    CTmcCommandAttributes m_attributes;
    int m_156[10];
    CTmcEventRange m_range;
};

void CSGTmcCmdCtrlProxy::handleMessage(const CSGTmcCmdCtrlMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned attribute = id;
    int isValid = 0;
    switch (type) {
    case CHBStubMessage::Attribute:
        isValid = 1;
    case CHBStubMessage::AttributeError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_attributes.m_isActive = message.m_attributes.isActive();
                break;
            case 0xc0000001:
                m_attributes.m_country = message.m_attributes.m_country;
                break;
            case 0xc0000002:
                m_attributes.m_sourceCount = message.m_attributes.sourceCount();
                break;
            case 0xc0000003:
                m_attributes.m_tables = message.m_attributes.m_tables;
                break;
            case 0xc0000004:
                m_attributes.m_first = message.m_attributes.first();
                break;
            case 0xc0000005:
                m_attributes.m_last = message.m_attributes.last();
                break;
            case 0xc0000006:
                m_attributes.m_44 = message.m_attributes.v44();
                break;
            case 0xc0000007:
                m_attributes.m_48 = message.m_attributes.v48();
                break;
            case 0xc0000008:
                m_attributes.m_52 = message.m_attributes.v52();
                break;
            }
        }
        break;
    case CHBStubMessage::Response:
        isValid = 1;
    case CHBStubMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case REQUEST_FLAG:
                m_range = message.m_range;
                break;
            }
        }
        break;
    case REQUEST_REJECTED:
    case REQUEST_CANCELLED: {
        unsigned requested = commandAttributes.attributeOf(id);
        if (requested < ATTRIBUTE_FLAG) {
            setAttributeState(requested, 1);
            attribute = requested;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
