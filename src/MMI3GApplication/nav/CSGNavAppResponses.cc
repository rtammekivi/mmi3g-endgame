/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSGNavAppResponsenwEj=0x0807e738 _ZN17CSGNavAppResponseC1ERK10CHBProcessij=0x08109d58 */
#include "CHBStub.h"

#pragma interface

class CNavLocationDescriptor {
public:
    CNavLocationDescriptor &operator=(const CNavLocationDescriptor &other) __asm__("FUN_0834498c");

private:
    int m_0[8];
};

class CNavAdditionalData {
public:
    CNavAdditionalData &operator=(const CNavAdditionalData &other) __asm__("FUN_08341458");

private:
    int m_0[6];
};

class CSGNavAppResponse : public CHBStubMessage {
public:
    static void *operator new(unsigned size) throw();
    CSGNavAppResponse(const CHBProcess &process, int type, unsigned id);

    struct Data {
        int m_0[1175];
        int m_error;
        int m_4704[352];
        CNavLocationDescriptor m_start;
        CNavAdditionalData m_startData;
        CNavLocationDescriptor m_via;
        CNavAdditionalData m_viaData;
        CNavLocationDescriptor m_destination;
        CNavAdditionalData m_destinationData;
        int m_6280[13];
    } m_data;
};

class CSGNavAppStub : public CHBStub {
public:
    void responseGetLocations(const int &error, const CNavLocationDescriptor &start, const CNavAdditionalData &startData,
        const CNavLocationDescriptor &via, const CNavAdditionalData &viaData, const CNavLocationDescriptor &destination,
        const CNavAdditionalData &destinationData) __asm__("FUN_080ff5e8");
};

void CSGNavAppStub::responseGetLocations(const int &error, const CNavLocationDescriptor &start,
    const CNavAdditionalData &startData, const CNavLocationDescriptor &via, const CNavAdditionalData &viaData,
    const CNavLocationDescriptor &destination, const CNavAdditionalData &destinationData)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        CSGNavAppResponse *response = new CSGNavAppResponse(m_clients.at(client).m_process, CHBStubMessage::Response, 0x80000009);
        CSGNavAppResponse::Data &data = response->m_data;
        data.m_error = error;
        data.m_start = start;
        data.m_startData = startData;
        data.m_via = via;
        data.m_viaData = viaData;
        data.m_destination = destination;
        data.m_destinationData = destinationData;
        sendResponse(client, response);
    }
}
