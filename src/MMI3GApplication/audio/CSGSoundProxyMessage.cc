/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"
#include "CSGSoundPayload.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cd9740");

class CSGSoundProxyMessage : public CHBProxyMessage {
public:
    const CSGSoundPayload &payload() const { return m_payload; }

private:
    CSGSoundPayload m_payload;
};

class CSGSoundProxy : public CHBProxy {
public:
    void handleMessage(const CSGSoundProxyMessage &msg) __asm__("FUN_0839604c");

private:
    CSoundAttribute0 m_attribute0;
    CSoundAttribute1 m_attribute1;
    CSoundAttribute3 m_attribute3;
    CSoundLevel m_attribute4;
    CSoundLevel m_attribute5;
    CSoundLevel m_attribute6;
    CSoundLevel m_attribute7;
    CSoundLevel m_attribute8;
    CSoundLevel m_attribute9;
    CSoundLevel m_attribute10;
    CSoundLevel m_attribute20;
    CSoundLevel m_attribute11;
    CSoundAttribute12 m_attribute12;
    int m_attribute13;
    CSoundRange m_attribute2;
    CSoundTable m_attribute14;
    CSoundAttribute15 m_attribute15;
    CSoundRange m_attribute16;
    CSoundTable m_attribute17;
    CSoundRange m_attribute18;
    CSoundRange m_attribute19;
    CSoundTable m_attribute21;
    char m_pad[132];
    CHBString m_name0;
    CHBString m_name1;
    CHBString m_name2;
    CHBString m_name3;
    CHBString m_name4;
    int m_sink;
    int m_source;
    CSoundLevel m_level0;
    CSoundLevel m_level1;
    CSoundLevel m_level2;
    CSoundLevel m_level3;
};

void CSGSoundProxy::handleMessage(const CSGSoundProxyMessage &msg)
{
    unsigned id = msg.m_id;
    unsigned responseId = id;
    unsigned type = msg.m_type;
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
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
                break;
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
                break;
            case 0xc0000007:
                m_attribute7 = msg.payload().attribute7();
                break;
            case 0xc0000008:
                m_attribute8 = msg.payload().attribute8();
                break;
            case 0xc0000009:
                m_attribute9 = msg.payload().attribute9();
                break;
            case 0xc000000a:
                m_attribute10 = msg.payload().attribute10();
                break;
            case 0xc0000014:
                m_attribute20 = msg.payload().attribute20();
                break;
            case 0xc000000b:
                m_attribute11 = msg.payload().attribute11();
                break;
            case 0xc000000c:
                m_attribute12 = msg.payload().attribute12();
                break;
            case 0xc000000d:
                m_attribute13 = msg.payload().attribute13();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc000000e:
                m_attribute14 = msg.payload().attribute14();
                break;
            case 0xc000000f:
                m_attribute15 = msg.payload().attribute15();
                break;
            case 0xc0000010:
                m_attribute16 = msg.payload().attribute16();
                break;
            case 0xc0000011:
                m_attribute17 = msg.payload().attribute17();
                break;
            case 0xc0000012:
                m_attribute18 = msg.payload().attribute18();
                break;
            case 0xc0000013:
                m_attribute19 = msg.payload().attribute19();
                break;
            case 0xc0000015:
                m_attribute21 = msg.payload().attribute21();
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
            case 0x80000000:
                m_name0 = msg.payload().name0();
                m_name1 = msg.payload().name1();
                m_name2 = msg.payload().name2();
                m_name3 = msg.payload().name3();
                m_name4 = msg.payload().name4();
                break;
            case 0x80000001:
                m_sink = msg.payload().sink();
                m_source = msg.payload().source();
                m_level0 = msg.payload().level0();
                break;
            case 0x80000005:
                m_sink = msg.payload().sink();
                m_source = msg.payload().source();
                m_level0 = msg.payload().level0();
                break;
            case 0x80000002:
                m_sink = msg.payload().sink();
                m_source = msg.payload().source();
                m_level1 = msg.payload().level1();
                break;
            case 0x80000003:
                m_sink = msg.payload().sink();
                m_source = msg.payload().source();
                m_level2 = msg.payload().level2();
                break;
            case 0x80000004:
                m_sink = msg.payload().sink();
                m_source = msg.payload().source();
                m_level3 = msg.payload().level3();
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
