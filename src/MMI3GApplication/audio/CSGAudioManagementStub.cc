/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CSGAudioManagementMessagenwEj=0x0807e738 _ZN25CSGAudioManagementMessageC1ERK10CHBProcessij=0x08391e80 */
#include "CHBStub.h"

struct SAudioConnections {
    SAudioConnections &operator=(const SAudioConnections &other) __asm__("FUN_0838ea88");

    int m_0[3];
};

struct SAudioSourceStates {
    SAudioSourceStates &operator=(const SAudioSourceStates &other) __asm__("FUN_0838e8b2");

    int m_0[3];
};

struct SAudioSinkStates {
    SAudioSinkStates &operator=(const SAudioSinkStates &other) __asm__("FUN_0838e902");

    int m_0[3];
};

struct SAudioVolumes {
    SAudioVolumes &operator=(const SAudioVolumes &other) __asm__("FUN_0838e952");

    int m_0[3];
};

struct SAudioSoundSettings {
    SAudioSoundSettings &operator=(const SAudioSoundSettings &other) __asm__("FUN_0838e9a2");

    int m_0[3];
};

struct SAudioAmpFeatures {
    SAudioAmpFeatures &operator=(const SAudioAmpFeatures &other) __asm__("FUN_0838e9f2");

    int m_0[3];
};

struct SAudioEntertainmentSources {
    SAudioEntertainmentSources &operator=(const SAudioEntertainmentSources &other) __asm__("FUN_0838ea42");

    int m_0[3];
};

struct SAudioDeviceStates {
    SAudioDeviceStates &operator=(const SAudioDeviceStates &other) __asm__("FUN_0838f674");

    int m_0[3];
};

class CSGAudioManagementPayload {
public:
    void setMainConnection(const int &value) { m_mainConnection = value; }
    void setConnections(const SAudioConnections &value) { m_connections = value; }
    void setSourceStates(const SAudioSourceStates &value) { m_sourceStates = value; }
    void setSinkStates(const SAudioSinkStates &value) { m_sinkStates = value; }
    void setVolumes(const SAudioVolumes &value) { m_volumes = value; }
    void setSoundSettings(const SAudioSoundSettings &value) { m_soundSettings = value; }
    void setAmpFeatures(const SAudioAmpFeatures &value) { m_ampFeatures = value; }
    void setEntertainmentSources(const SAudioEntertainmentSources &value) { m_entertainmentSources = value; }
    void setDeviceStates(const SAudioDeviceStates &value) { m_deviceStates = value; }

private:
    int m_mainConnection;
    SAudioConnections m_connections;
    SAudioSourceStates m_sourceStates;
    SAudioSinkStates m_sinkStates;
    SAudioVolumes m_volumes;
    SAudioSoundSettings m_soundSettings;
    SAudioAmpFeatures m_ampFeatures;
    SAudioEntertainmentSources m_entertainmentSources;
    SAudioDeviceStates m_deviceStates;
};

class CSGAudioManagementMessage : public CHBStubMessage {
public:
    CSGAudioManagementMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    CSGAudioManagementPayload &payload() { return m_payload; }

private:
    CSGAudioManagementPayload m_payload;
    int m_156[9];
};

class CSGAudioManagementStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_0838f6b4");
    void notifyAttribute(unsigned id) __asm__("FUN_0838fd7c");

    const int &mainConnection() const { return m_mainConnection; }
    const SAudioConnections &connections() const { return m_connections; }
    const SAudioSourceStates &sourceStates() const { return m_sourceStates; }
    const SAudioSinkStates &sinkStates() const { return m_sinkStates; }
    const SAudioVolumes &volumes() const { return m_volumes; }
    const SAudioSoundSettings &soundSettings() const { return m_soundSettings; }
    const SAudioAmpFeatures &ampFeatures() const { return m_ampFeatures; }
    const SAudioEntertainmentSources &entertainmentSources() const { return m_entertainmentSources; }
    const SAudioDeviceStates &deviceStates() const { return m_deviceStates; }

private:
    CSGAudioManagementMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_0838f338");

    int m_mainConnection;
    SAudioConnections m_connections;
    SAudioSourceStates m_sourceStates;
    SAudioSinkStates m_sinkStates;
    SAudioVolumes m_volumes;
    SAudioSoundSettings m_soundSettings;
    SAudioAmpFeatures m_ampFeatures;
    SAudioEntertainmentSources m_entertainmentSources;
    SAudioDeviceStates m_deviceStates;
    int m_208[4];
    int m_attributeState[9];
};

void CSGAudioManagementStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned response = id;
    switch (id) {
    case 0xc0000005:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000007:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[4] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[5] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_attributeState[6] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000006:
        m_attributeState[7] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000008:
        m_attributeState[8] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 31:
        response = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 32:
        response = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(response);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGAudioManagementMessage(receiver, kind, id));
    }
}

void CSGAudioManagementStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000005:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setMainConnection(mainConnection());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000007:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setConnections(connections());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_attributeState[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setSourceStates(sourceStates());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setSinkStates(sinkStates());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000002:
        m_attributeState[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setVolumes(volumes());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000003:
        m_attributeState[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setSoundSettings(soundSettings());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000004:
        m_attributeState[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAmpFeatures(ampFeatures());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000006:
        m_attributeState[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setEntertainmentSources(entertainmentSources());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000008:
        m_attributeState[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAudioManagementMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setDeviceStates(deviceStates());
            sendAttribute(client, msg);
        }
        break;
    }
}
