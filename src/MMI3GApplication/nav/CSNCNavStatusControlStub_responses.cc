/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN24SNavStatusControlMessagenwEj=0x0807e738 _ZN24SNavStatusControlMessageC1ERKijj=0x081cdb34 */
#include "CSNCNavStatusControlData.h"
#include "CSNCNavStubMessage.h"

struct SNavStatusControlMessage {
    enum { MAXIMUM = 512 };

    SNavStatusControlMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavStatusControlData m_data;
};

class CSNCNavStatusControlStub : public CSNCNavStubBase {
public:
    void respondDatabaseLanguage(const CNavFunctionState &language, const unsigned char &result) __asm__("FUN_08e4edf4");
    void respondUserInterfaceLanguage(const CNavFunctionState &language, const unsigned char &result) __asm__("FUN_08e4eeb4");
};

void CSNCNavStatusControlStub::respondDatabaseLanguage(const CNavFunctionState &language, const unsigned char &result)
{
    int target = findClient(0x80000002);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavStatusControlMessage *message = new SNavStatusControlMessage(address, SNavStatusControlMessage::MAXIMUM, 0x80000002);
        CSNCNavStatusControlData &data = message->m_data;
        data.m_232 = language;
        data.m_240 = result;
        respond(target, message);
    }
}

void CSNCNavStatusControlStub::respondUserInterfaceLanguage(const CNavFunctionState &language, const unsigned char &result)
{
    int target = findClient(0x80000001);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavStatusControlMessage *message = new SNavStatusControlMessage(address, SNavStatusControlMessage::MAXIMUM, 0x80000001);
        CSNCNavStatusControlData &data = message->m_data;
        data.m_232 = language;
        data.m_240 = result;
        respond(target, message);
    }
}
