/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN24SNavLocationInputMessagenwEj=0x0807e738 _ZN24SNavLocationInputMessageC1ERKijj=0x081d954c */
#include "CSNCNavLocationInputData.h"
#include "CSNCNavStubMessage.h"

struct SNavLocationInputMessage {
    enum { MAXIMUM = 512 };

    SNavLocationInputMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavLocationInputData m_data;
};

class CSNCNavLocationInputStub : public CSNCNavStubBase {
public:
    void respondListPosition(const CProxyHandle &client, const int &first, const int &count, const int &total) __asm__("FUN_08e55410");
    void respondListEntry(const CProxyHandle &client, const int &list, const int &index, const int &count, const int &total, const unsigned char &kind, const CNavValue8e3a194 &entry) __asm__("FUN_08e554d8");
    void respondSelection(const CProxyHandle &client, const unsigned char &result, const CNavSelectionCriteria &location, const CHBByteList &criteria) __asm__("FUN_08e555d4");
    void respondSpellerText(const CProxyHandle &client, const CHBString &text, const CHBString &characters, const int &count) __asm__("FUN_08e5576c");
    void respondCandidateList(const CProxyHandle &client, const unsigned char &kind, const unsigned char &result, const CHBStringList &names, const CHBByteList &criteria) __asm__("FUN_08e55844");
    void respondListSize(const CProxyHandle &client, const int &list, const int &size) __asm__("FUN_08e55930");
    void respondLocation(const CProxyHandle &client, const CNavSelectionCriteria &location) __asm__("FUN_08e559ec");
};

void CSNCNavLocationInputStub::respondListPosition(const CProxyHandle &client, const int &first, const int &count, const int &total)
{
    int target = findClient(0x80000008);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x80000008);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_452 = first;
        data.m_456 = count;
        data.m_460 = total;
        respond(target, message);
    }
}

void CSNCNavLocationInputStub::respondListEntry(const CProxyHandle &client, const int &list, const int &index, const int &count, const int &total, const unsigned char &kind, const CNavValue8e3a194 &entry)
{
    int target = findClient(0x8000000d);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x8000000d);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_328 = list;
        data.m_332 = index;
        data.m_336 = count;
        data.m_340 = total;
        data.m_344 = kind;
        data.m_348 = entry;
        respond(target, message);
    }
}

void CSNCNavLocationInputStub::respondSelection(const CProxyHandle &client, const unsigned char &result, const CNavSelectionCriteria &location, const CHBByteList &criteria)
{
    int target = findClient(0x80000007);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x80000007);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_252 = result;
        data.m_256 = location;
        data.m_312 = criteria;
        respond(target, message);
    }
}

void CSNCNavLocationInputStub::respondSpellerText(const CProxyHandle &client, const CHBString &text, const CHBString &characters, const int &count)
{
    int target = findClient(0x80000005);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x80000005);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_184 = text;
        data.m_188 = characters;
        data.m_192 = count;
        respond(target, message);
    }
}

void CSNCNavLocationInputStub::respondCandidateList(const CProxyHandle &client, const unsigned char &kind, const unsigned char &result, const CHBStringList &names, const CHBByteList &criteria)
{
    int target = findClient(0x80000004);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x80000004);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_148 = kind;
        data.m_149 = result;
        data.m_152 = names;
        data.m_168 = criteria;
        respond(target, message);
    }
}

void CSNCNavLocationInputStub::respondListSize(const CProxyHandle &client, const int &list, const int &size)
{
    int target = findClient(0x80000003);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x80000003);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_140 = list;
        data.m_144 = size;
        respond(target, message);
    }
}

void CSNCNavLocationInputStub::respondLocation(const CProxyHandle &client, const CNavSelectionCriteria &location)
{
    int target = findClient(0x80000002);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavLocationInputMessage *message = new SNavLocationInputMessage(address, SNavLocationInputMessage::MAXIMUM, 0x80000002);
        CSNCNavLocationInputData &data = message->m_data;
        data.m_36 = client;
        data.m_84 = location;
        respond(target, message);
    }
}
