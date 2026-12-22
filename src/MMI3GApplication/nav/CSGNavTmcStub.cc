/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBStub.h"

#pragma interface

class CTmcEventList {
public:
    CTmcEventList &operator=(const CTmcEventList &other) __asm__("FUN_080eda8c");

private:
    int m_0[5];
};

class CTmcLocationFilter {
public:
    CTmcLocationFilter &operator=(const CTmcLocationFilter &other) __asm__("FUN_0810d90c");

private:
    int m_0[7];
};

struct CSGNavTmcAttributes {
    int m_status;
    CTmcLocationFilter m_filter;
    unsigned short m_country;
    CHBString m_countryName;
    int m_sourceCount;
    CTmcEventList m_events;
};

class CSGNavTmcMessage : public CHBStubMessage {
public:
    CSGNavTmcAttributes &attributes() { return m_attributes; }

private:
    CSGNavTmcAttributes m_attributes;
};

class CSGNavTmcStub : public CHBStub {
public:
    void sendAttributes(unsigned id) __asm__("FUN_0810db74");

private:
    CSGNavTmcMessage *createMessage(const CHBStubClient &client) __asm__("FUN_0810d6d0");
    const int &status() const { return m_attributes.m_status; }
    const CTmcLocationFilter &filter() const { return m_attributes.m_filter; }
    const unsigned short &country() const { return m_attributes.m_country; }
    const CHBString &countryName() const { return m_attributes.m_countryName; }
    const int &sourceCount() const { return m_attributes.m_sourceCount; }
    const CTmcEventList &events() const { return m_attributes.m_events; }

    CSGNavTmcAttributes m_attributes;
    int m_states[6];
};

void CSGNavTmcStub::sendAttributes(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavTmcMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_status = status();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavTmcMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_filter = filter();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavTmcMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_country = country();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000004:
        m_states[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavTmcMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_countryName = countryName();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000003:
        m_states[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavTmcMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_sourceCount = sourceCount();
            sendAttribute(client, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGNavTmcMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_events = events();
            sendAttribute(client, message);
        }
        break;
    }
}
