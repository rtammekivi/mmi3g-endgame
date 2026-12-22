/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGPersistencyMessages.h"

int CSGPersistencyProxy::requestStoreGeneralData(const void *owner, const CHBString &roleName, unsigned char setId,
                                                 const CInterfaceVersion &version, const CHBByteStream &data,
                                                 const int &storage, const int &storeMode)
{
    attach(0x80000000, ++m_sequence, owner);
    CSGPersistencyRequest *request = createRequest(0);
    CSGPersistencyRequestBody &body = request->m_body;
    body.m_roleName = roleName;
    body.setSetId(setId);
    body.m_version = version;
    body.m_data = data;
    body.m_storage = storage;
    body.m_storeMode = storeMode;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}

int CSGPersistencyProxy::requestStoreProfileData(const void *owner, const CHBString &roleName, unsigned char setId,
                                                 const CInterfaceVersion &version, const CHBByteStream &data,
                                                 const int &storage, const int &storeMode)
{
    attach(0x80000001, ++m_sequence, owner);
    CSGPersistencyRequest *request = createRequest(1);
    CSGPersistencyRequestBody &body = request->m_body;
    body.m_roleName = roleName;
    body.setSetId(setId);
    body.m_version = version;
    body.m_data = data;
    body.m_storage = storage;
    body.m_storeMode = storeMode;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
