/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CSGSoundMessageC1ERK10CHBProcessij=0x08397474 */
#include "CHBStub.h"
#include "CSGSoundPayload.h"

class CSGSoundMessage : public CHBStubMessage {
public:
    CSGSoundMessage(const CHBProcess &process, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    CSGSoundPayload &payload() { return m_payload; }

private:
    CSGSoundPayload m_payload;
};

class CSGSoundStub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_08393fbc");
    void sendNames(const CHBString &name0, const CHBString &name1, const CHBString &name2, const CHBString &name3,
                   const CHBString &name4) __asm__("FUN_08393ed0");

    const CSoundAttribute0 &attribute0() const { return m_attribute0; }
    const CSoundAttribute1 &attribute1() const { return m_attribute1; }
    const CSoundAttribute3 &attribute3() const { return m_attribute3; }
    const CSoundLevel &attribute4() const { return m_attribute4; }
    const CSoundLevel &attribute5() const { return m_attribute5; }
    const CSoundLevel &attribute6() const { return m_attribute6; }
    const CSoundLevel &attribute7() const { return m_attribute7; }
    const CSoundLevel &attribute8() const { return m_attribute8; }
    const CSoundLevel &attribute9() const { return m_attribute9; }
    const CSoundLevel &attribute10() const { return m_attribute10; }
    const CSoundLevel &attribute20() const { return m_attribute20; }
    const CSoundLevel &attribute11() const { return m_attribute11; }
    const CSoundAttribute12 &attribute12() const { return m_attribute12; }
    const int &attribute13() const { return m_attribute13; }
    const CSoundRange &attribute2() const { return m_attribute2; }
    const CSoundTable &attribute14() const { return m_attribute14; }
    const CSoundAttribute15 &attribute15() const { return m_attribute15; }
    const CSoundRange &attribute16() const { return m_attribute16; }
    const CSoundTable &attribute17() const { return m_attribute17; }
    const CSoundRange &attribute18() const { return m_attribute18; }
    const CSoundRange &attribute19() const { return m_attribute19; }
    const CSoundTable &attribute21() const { return m_attribute21; }

private:
    CSGSoundMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08393ad0");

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
    int m_attributeState[22];
};

void CSGSoundStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute3(attribute3());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute4(attribute4());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000005:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute5(attribute5());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute6(attribute6());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute7(attribute7());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute8(attribute8());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000009:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute9(attribute9());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000a:
        m_attributeState[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute10(attribute10());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000014:
        m_attributeState[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute20(attribute20());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000b:
        m_attributeState[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute11(attribute11());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000c:
        m_attributeState[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute12(attribute12());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000d:
        m_attributeState[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute13(attribute13());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute2(attribute2());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000e:
        m_attributeState[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute14(attribute14());
            sendAttribute(client, msg);
        }
        break;
    case 0xc000000f:
        m_attributeState[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute15(attribute15());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000010:
        m_attributeState[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute16(attribute16());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000011:
        m_attributeState[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute17(attribute17());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000012:
        m_attributeState[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute18(attribute18());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000013:
        m_attributeState[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute19(attribute19());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000015:
        m_attributeState[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGSoundMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute21(attribute21());
            sendAttribute(client, msg);
        }
        break;
    }
}

void CSGSoundStub::sendNames(const CHBString &name0, const CHBString &name1, const CHBString &name2,
                             const CHBString &name3, const CHBString &name4)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CSGSoundMessage *msg = new CSGSoundMessage(process, CHBStubMessage::Response, 0x80000000);
        CSGSoundPayload &payload = msg->payload();
        payload.setName0(name0);
        payload.setName1(name1);
        payload.setName2(name2);
        payload.setName3(name3);
        payload.setName4(name4);
        sendResponse(client, msg);
    }
}
