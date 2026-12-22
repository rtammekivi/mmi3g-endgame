/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNavRouteMemoryImpl.h"

void CGNavRouteMemoryStub::notify(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000002: {
        m_capacityState = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavRouteMemoryMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setCapacity(m_capacity);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000004: {
        m_isOperableState = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavRouteMemoryMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setIsOperable(m_isOperable);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_isPersistentState = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavRouteMemoryMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setIsPersistent(m_isPersistent);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000000: {
        m_routeInfosState = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavRouteMemoryMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setRouteInfos(m_routeInfos);
            sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_sizeState = NAV_STATE_VALID;
        client = findClient(id);
        if (client >= 0) {
            CGNavRouteMemoryMessage *msg = createMessage(m_clients.at(client));
            msg->m_data.setSize(m_size);
            sendAttribute(client, msg);
        }
        break;
    }
    }
}
