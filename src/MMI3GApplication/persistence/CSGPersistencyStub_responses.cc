/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN26CSGPersistencyAdminMessageC1ERK10CHBProcessij=0x085269ac _ZN22CSGPersistencyResponseC1ERK10CHBProcessij=0x0852a144 */
#include "CSGPersistencyMessages.h"

void CSGPersistencyAdminStub::responseSetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                                           const int &success)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CSGPersistencyAdminMessage *message =
            new CSGPersistencyAdminMessage(process, CHBStubMessage::Response, 0x80000007);
        CSGPersistencyAdminValues &values = message->m_values;
        values.m_roleName = roleName;
        values.m_setId = setId;
        values.m_success = success;
        sendResponse(client, message);
    }
}

void CSGPersistencyAdminStub::responseSetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                              const unsigned char &setId, const int &success)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CSGPersistencyAdminMessage *message =
            new CSGPersistencyAdminMessage(process, CHBStubMessage::Response, 0x80000005);
        CSGPersistencyAdminValues &values = message->m_values;
        values.m_roleName = roleName;
        values.m_setProfile = profile;
        values.m_setId = setId;
        values.m_success = success;
        sendResponse(client, message);
    }
}

void CSGPersistencyAdminStub::sendAttributeTo(unsigned id)
{
    switch (id) {
    case 0xc0000001: {
        m_operableState = 2;
        int client = findClient(id);
        if (client >= 0) {
            CSGPersistencyAdminMessage *message = createNotification(m_clients.at(client));
            message->m_values.setOperable(m_operable);
            sendAttribute(client, message);
        }
        break;
    }
    case 0xc0000000: {
        m_profileState = 2;
        int client = findClient(id);
        if (client >= 0) {
            CSGPersistencyAdminMessage *message = createNotification(m_clients.at(client));
            message->m_values.setProfile(m_profile);
            sendAttribute(client, message);
        }
        break;
    }
    case 0xc0000002: {
        m_stateState = 2;
        int client = findClient(id);
        if (client >= 0) {
            CSGPersistencyAdminMessage *message = createNotification(m_clients.at(client));
            CSGPersistencyAdminValues &values = message->m_values;
            values.setState(m_state);
            sendAttribute(client, message);
        }
        break;
    }
    }
}

void CSGPersistencyStub::responseStoreProfileData(const CHBString &roleName, const unsigned char &setId,
                                                  const int &success)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CSGPersistencyResponse *message = new CSGPersistencyResponse(process, CHBStubMessage::Response, 0x80000001);
        CSGPersistencyResponseBody &body = message->m_body;
        body.m_values.m_roleName = roleName;
        body.m_values.m_setId = setId;
        body.m_values.m_success = success;
        sendResponse(client, message);
    }
}

void CSGPersistencyStub::responseStoreGeneralData(const CHBString &roleName, const unsigned char &setId,
                                                  const int &success)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CSGPersistencyResponse *message = new CSGPersistencyResponse(process, CHBStubMessage::Response, 0x80000000);
        CSGPersistencyResponseBody &body = message->m_body;
        body.m_values.m_roleName = roleName;
        body.m_values.m_setId = setId;
        body.m_values.m_success = success;
        sendResponse(client, message);
    }
}
