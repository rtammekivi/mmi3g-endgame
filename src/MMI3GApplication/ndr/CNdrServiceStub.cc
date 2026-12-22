/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CNdrStubMessageC1ERK10CHBProcessij=0x08540678 */
#include "CNdrServiceImpl.h"

void CNdrServiceStub::sendMessage(const CNdrMessage &message)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CNdrStubMessage *response = new CNdrStubMessage(process, CNdrStubMessage::Response, 0x80000000);
        response->m_message = message;
        sendResponse(client, response);
    }
}
