/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CTmcEventListC1Ev=0x080e3b00 _ZN10CTmcHandleC1Ev=0x080d4244 _ZN14CTmcEventRangeC1Ev=0x080d4d3c _ZN16CTmcEventDetailsC1Ev=0x080dd394 _ZN15CTmcCountryNameC1Ev=0x080f165c _ZN19CTmcWindowParameterC1ERKS_=0x080eebe0 _ZN20CTmcCommandParameterC1ERKS_=0x080f39e0 _ZN14CTmcDataAnswernwEj=0x0807e738 _ZN14CTmcDataAnswerC1ERK10CHBProcessij=0x080f0be0 */
#include "CHBString.h"
#include "CHBStub.h"

#pragma interface

class CTmcEventList {
public:
    CTmcEventList();
    CTmcEventList &operator=(const CTmcEventList &other) __asm__("FUN_080eda8c");

private:
    int m_0[5];
};

class CTmcHandle {
public:
    CTmcHandle();

private:
    int m_value;
};

class CTmcEventRange {
public:
    CTmcEventRange();
    CTmcEventRange &operator=(const CTmcEventRange &other) __asm__("FUN_080ed91c");

private:
    int m_0[9];
};

class CTmcEventDetails {
public:
    CTmcEventDetails();
    CTmcEventDetails &operator=(const CTmcEventDetails &other) __asm__("FUN_080ec240");

private:
    int m_0[49];
};

class CTmcCountryName {
public:
    CTmcCountryName();
    CTmcCountryName &operator=(const CTmcCountryName &other) __asm__("FUN_080f1678");

private:
    short m_code;
    CHBString m_name;
};

class CTmcWindowAttributes {
public:
    int m_clientCount;
    unsigned short m_country;
    CHBString m_countryName;
    int m_sources;
    CTmcEventList m_events;
    CTmcHandle m_first;
    CTmcHandle m_last;
    char m_isActive;
};

class CTmcWindowParameter : public CTmcWindowAttributes {
public:
    CTmcWindowParameter(const CTmcWindowParameter &other);

private:
    CTmcEventRange m_range;
    CTmcEventDetails m_details;
};

CTmcWindowParameter::CTmcWindowParameter(const CTmcWindowParameter &other)
{
    *this = other;
}

class CTmcCommandAttributes {
public:
    char m_isActive;
    CTmcCountryName m_country;
    int m_sourceCount;
    CTmcEventList m_tables;
    CTmcHandle m_first;
    CTmcHandle m_last;
    int m_44;
    int m_48;
    char m_52;
};

class CTmcCommandParameter : public CTmcCommandAttributes {
public:
    CTmcCommandParameter(const CTmcCommandParameter &other);

private:
    CTmcEventRange m_range;
};

CTmcCommandParameter::CTmcCommandParameter(const CTmcCommandParameter &other)
{
    *this = other;
}

class CTmcWindowMessage : public CHBStubMessage {
public:
    CTmcWindowAttributes &attributes() { return m_attributes; }

private:
    CTmcWindowAttributes m_attributes;
};

class CTmcCommandMessage : public CHBStubMessage {
public:
    CTmcCommandAttributes &attributes() { return m_attributes; }

private:
    CTmcCommandAttributes m_attributes;
};

class CSGTmcWindowStub : public CHBStub {
public:
    void sendAttributes(unsigned id) __asm__("FUN_080edacc");

private:
    CTmcWindowMessage *createMessage(const CHBStubClient &client) __asm__("FUN_080ed594");
    const int &clientCount() const { return m_attributes.m_clientCount; }
    const unsigned short &country() const { return m_attributes.m_country; }
    const CHBString &countryName() const { return m_attributes.m_countryName; }
    const int &sources() const { return m_attributes.m_sources; }
    const CTmcEventList &events() const { return m_attributes.m_events; }
    const CTmcHandle &first() const { return m_attributes.m_first; }
    const CTmcHandle &last() const { return m_attributes.m_last; }
    const char &isActive() const { return m_attributes.m_isActive; }

    CTmcWindowAttributes m_attributes;
    int m_states[8];
};

void CSGTmcWindowStub::sendAttributes(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_clientCount = clientCount();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_country = country();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_countryName = countryName();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000003:
        m_states[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_sources = sources();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000004:
        m_states[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_events = events();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_first = first();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000006:
        m_states[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_last = last();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000007:
        m_states[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcWindowMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_isActive = isActive();
            sendAttribute(client, message);
        }
        break;
    }
}

class CSGTmcCmdCtrlStub : public CHBStub {
public:
    void sendAttributes(unsigned id) __asm__("FUN_080f2070");

private:
    CTmcCommandMessage *createMessage(const CHBStubClient &client) __asm__("FUN_080f1e54");
    const char &isActive() const { return m_attributes.m_isActive; }
    const CTmcCountryName &country() const { return m_attributes.m_country; }
    const int &sourceCount() const { return m_attributes.m_sourceCount; }
    const CTmcEventList &tables() const { return m_attributes.m_tables; }
    const CTmcHandle &first() const { return m_attributes.m_first; }
    const CTmcHandle &last() const { return m_attributes.m_last; }
    const int &v44() const { return m_attributes.m_44; }
    const int &v48() const { return m_attributes.m_48; }
    const char &v52() const { return m_attributes.m_52; }

    CTmcCommandAttributes m_attributes;
    int m_states[9];
};

void CSGTmcCmdCtrlStub::sendAttributes(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_isActive = isActive();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_country = country();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_sourceCount = sourceCount();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000003:
        m_states[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_tables = tables();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000004:
        m_states[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_first = first();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_last = last();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000006:
        m_states[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_44 = v44();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000007:
        m_states[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_48 = v48();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000008:
        m_states[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CTmcCommandMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_52 = v52();
            sendAttribute(client, message);
        }
        break;
    }
}

class CTmcMessageRequests {
public:
    CTmcMessageRequests &operator=(const CTmcMessageRequests &other) __asm__("FUN_080de1d4");

private:
    int m_0[8];
};

class CTmcDataAnswer : public CHBStubMessage {
public:
    static void *operator new(unsigned size) throw();
    CTmcDataAnswer(const CHBProcess &process, int type, unsigned id);

    struct Data {
        int m_version;
        CTmcMessageRequests m_requests;
        int m_clientId;
        int m_error;
    } m_data;
};

class CSGTmcDataStub : public CHBStub {
public:
    void responseGetDetails(const CTmcMessageRequests &requests, const int &clientId) __asm__("FUN_080efa78");
};

void CSGTmcDataStub::responseGetDetails(const CTmcMessageRequests &requests, const int &clientId)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        CTmcDataAnswer *answer = new CTmcDataAnswer(m_clients.at(client).m_process, CHBStubMessage::Response, 0x80000000);
        CTmcDataAnswer::Data &data = answer->m_data;
        data.m_requests = requests;
        data.m_clientId = clientId;
        sendResponse(client, answer);
    }
}
