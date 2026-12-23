/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN23SNavSpeechOutputMessagenwEj=0x0807e738 _ZN23SNavSpeechOutputMessageC1ERKijj=0x081cf3b0 */
#include "CHBString.h"
#include "CSNCNavStubMessage.h"

struct CProxyHandle {
    int m_0[3];
};

class CNavSpeechLanguage {
public:
    virtual ~CNavSpeechLanguage();

private:
    unsigned char m_language;
    unsigned char m_region;
    unsigned short m_variant;
};

class CNavSpeakerList {
public:
    CNavSpeakerList &operator=(const CNavSpeakerList &other) __asm__("FUN_08e32958");

private:
    int m_0[16];
};

class CSNCNavSpeechOutputData {
public:
    char m_0[64];
    CNavSpeechLanguage m_64;
    unsigned char m_72;
    CProxyHandle m_76;
    CNavSpeakerList m_88;
    char m_152[16];
};

struct SNavSpeechOutputMessage {
    enum { MAXIMUM = 512 };

    SNavSpeechOutputMessage(const int &address, unsigned maximum, unsigned id);
    void *operator new(unsigned size) throw();

    char m_header[56];
    CSNCNavSpeechOutputData m_data;
};

class CSNCNavSpeechOutputStub : public CSNCNavStubBase {
public:
    void respondSpeakerList(const CProxyHandle &client, const CNavSpeechLanguage &language, const CNavSpeakerList &speakers) __asm__("FUN_08e50250");
    void respondLanguage(const CNavSpeechLanguage &language, const unsigned char &result) __asm__("FUN_08e50324");
};

void CSNCNavSpeechOutputStub::respondSpeakerList(const CProxyHandle &client, const CNavSpeechLanguage &language, const CNavSpeakerList &speakers)
{
    int target = findClient(0x80000001);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavSpeechOutputMessage *message = new SNavSpeechOutputMessage(address, SNavSpeechOutputMessage::MAXIMUM, 0x80000001);
        CSNCNavSpeechOutputData &data = message->m_data;
        data.m_76 = client;
        data.m_64 = language;
        data.m_88 = speakers;
        respond(target, message);
    }
}

void CSNCNavSpeechOutputStub::respondLanguage(const CNavSpeechLanguage &language, const unsigned char &result)
{
    int target = findClient(0x80000000);
    if (target >= 0) {
        const int &address = m_clients.at(target).m_address;
        SNavSpeechOutputMessage *message = new SNavSpeechOutputMessage(address, SNavSpeechOutputMessage::MAXIMUM, 0x80000000);
        CSNCNavSpeechOutputData &data = message->m_data;
        data.m_64 = language;
        data.m_72 = result;
        respond(target, message);
    }
}
