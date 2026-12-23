/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN7CHBListI13CGMapManeuverEaSERKS1_=0x08125720 */
#include "CGMapManeuver.h"
#include "CHBStub.h"

struct CGMapViewerAttributes {
    int m_state;
    short m_id;
    CHBList<CGMapManeuver> m_maneuvers;
};

class CGMapViewerReply : public CHBStubMessage {
public:
    CGMapViewerAttributes &attributes() { return m_attributes; }

private:
    CGMapViewerAttributes m_attributes;
};

class CGMapViewerStub : public CHBStub {
public:
    enum { NumberOfAttributes = 3 };

    void sendAttribute(unsigned id) __asm__("FUN_08d24068");

private:
    CGMapViewerReply *newMessage(const CHBStubClient &client) __asm__("FUN_08d23e24");
    const int &state() const { return m_attributes.m_state; }
    const short &id() const { return m_attributes.m_id; }
    const CHBList<CGMapManeuver> &maneuvers() const { return m_attributes.m_maneuvers; }
    void send(int client, CGMapViewerReply *message) { CHBStub::sendAttribute(client, message); }

    CGMapViewerAttributes m_attributes;
    int m_states[NumberOfAttributes];
};

void CGMapViewerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CGMapViewerReply *message = newMessage(m_clients.at(client));
            message->attributes().m_state = state();
            send(client, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CGMapViewerReply *message = newMessage(m_clients.at(client));
            message->attributes().m_id = this->id();
            send(client, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CGMapViewerReply *message = newMessage(m_clients.at(client));
            message->attributes().m_maneuvers = maneuvers();
            send(client, message);
        }
        break;
    }
}
