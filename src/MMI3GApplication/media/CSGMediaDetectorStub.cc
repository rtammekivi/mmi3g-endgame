/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBStub.h"

struct CMountpointList {
    CMountpointList &operator=(const CMountpointList &list) __asm__("FUN_084681bc");
    char m_0[32];
};

struct CMediaStateList {
    CMediaStateList &operator=(const CMediaStateList &list) __asm__("FUN_08468290");
    char m_0[24];
};

class CSGMediaDetectorPayload {
public:
    void setMountpoints(const CMountpointList &value) { m_mountpoints = value; }
    void setStates(const CMediaStateList &value) { m_states = value; }

private:
    CMountpointList m_mountpoints;
    CMediaStateList m_states;
};

class CSGMediaDetectorMessage : public CHBStubMessage {
public:
    CSGMediaDetectorPayload &payload() { return m_payload; }

private:
    CSGMediaDetectorPayload m_payload;
};

class CSGMediaDetectorStub : public CHBStub {
public:
    void notifyAttribute(unsigned id) __asm__("FUN_084682d0");

    const CMountpointList &mountpoints() const { return m_mountpoints; }
    const CMediaStateList &states() const { return m_states; }

private:
    CSGMediaDetectorMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_08467d38");

    CMountpointList m_mountpoints;
    CMediaStateList m_states;
    int m_mountpointsState;
    int m_statesState;
};

void CSGMediaDetectorStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000001:
        m_mountpointsState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMediaDetectorMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setMountpoints(mountpoints());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000000:
        m_statesState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGMediaDetectorMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setStates(states());
            sendAttribute(client, msg);
        }
        break;
    }
}
