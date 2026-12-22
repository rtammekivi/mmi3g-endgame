/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN19CPersistencyVersionC1Eii=0x08084d62 _ZN19CPersistencyVersionD1Ev=0x08084da2 _ZN19CPersistencyDataSetC1ERKhRK19CPersistencyVersionS4_RK13CHBByteStreamRKiS9_=0x08523280 _ZN28CPersistencyTransactionEventD1Ev=0x085164e4 _ZN28CPersistencyTransactionEventC1EiRK20CPersistencyResponse=0x085164c8 */
#include "CPersistencyClientEntry.h"

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf584");
extern const char sStoreProfile[] __asm__("s_0954d9f4");
extern const char sStoreProfileNewDataSet[] __asm__("s_0954da20");
extern const char sStoreProfileNoProxy[] __asm__("s_0954da4c");
extern const char sStoreGeneral[] __asm__("s_0954da74");
extern const char sStoreGeneralNewDataSet[] __asm__("s_0954daa0");
extern const char sStoreGeneralSize[] __asm__("s_0954dacc");
extern const char sStoreGeneralNoProxy[] __asm__("s_0954daf0");

void CPersistencyClientEntry::storeProfileData(const CPersistencyResponse &response, const CPersistencyVersion &version,
                                               const CPersistencyVersion &interfaceVersion, const CHBByteStream &data,
                                               const int &storage, const int &mode, const int notify)
{
    CHBTrace trace(&tiGlobal);
    int size = data.size();
    trace.info(sStoreProfile, response.m_roleName.c_str(), version.majorVersion(), interfaceVersion.majorVersion(),
               response.m_setId, size, storage, mode, notify);
    int target;
    CPersistencyDataSet *dataSet = findDataSet(m_profileDataSets, response.m_setId);
    if (dataSet) {
        dataSet->setData(version, interfaceVersion, data, storage, mode);
        target = dataSet->storeMode();
    } else {
        trace.info(sStoreProfileNewDataSet, response.m_roleName.c_str(), response.m_setId);
        dataSet = addProfileDataSet(new CPersistencyDataSet(response.m_setId, version, interfaceVersion, data, storage, mode));
        target = dataSet->storeMode();
    }
    if (response.m_requestType == 1)
        target = 4;
    if (dataSet->isModified() == 1)
        m_profileDataModified = 1;
    int store = 1;
    if (target == 3)
        store = notify;
    if (store) {
        if (!m_profileStorePending) {
            storeProfileDataToFile(response);
            if (notify) {
                if (dataSet) {
                    if (m_proxy)
                        m_proxy->sendProfileData(response.m_setId,
                                                 CPersistencyVersion(dataSet->majorVersion(), dataSet->minorVersion()),
                                                 dataSet->data());
                    else
                        trace.warning(sStoreProfileNoProxy, response.m_roleName.c_str(), response.m_setId);
                }
            }
        } else {
            CPersistencyTransactionEvent(0, response).consumer()->post();
        }
    } else {
        CPersistencyTransactionEvent(0, response).consumer()->post();
    }
}

void CPersistencyClientEntry::storeGeneralData(const CPersistencyResponse &response, const CPersistencyVersion &version,
                                               const CPersistencyVersion &interfaceVersion, const CHBByteStream &data,
                                               const int &storage, const int &mode, const int notify)
{
    CHBTrace trace(&tiGlobal);
    int size = data.size();
    trace.info(sStoreGeneral, response.m_roleName.c_str(), version.majorVersion(), interfaceVersion.majorVersion(),
               response.m_setId, size, storage, mode, notify);
    int target;
    CPersistencyDataSet *dataSet = findDataSet(m_generalDataSets, response.m_setId);
    if (dataSet) {
        dataSet->setData(version, interfaceVersion, data, storage, mode);
        target = dataSet->storeMode();
    } else {
        trace.info(sStoreGeneralNewDataSet, response.m_roleName.c_str(), response.m_setId);
        trace.info(sStoreGeneralSize, data.size());
        dataSet = addGeneralDataSet(new CPersistencyDataSet(response.m_setId, version, interfaceVersion, data, storage, mode));
        target = dataSet->storeMode();
    }
    if (response.m_requestType == 1)
        target = 4;
    if (dataSet->isModified() == 1)
        m_generalDataModified = 1;
    int store = 1;
    if (target == 3)
        store = notify;
    if (store) {
        if (!m_generalStorePending) {
            storeGeneralDataToFile(response);
            if (notify) {
                if (dataSet) {
                    if (m_proxy)
                        m_proxy->sendGeneralData(response.m_setId,
                                                 CPersistencyVersion(dataSet->majorVersion(), dataSet->minorVersion()),
                                                 dataSet->data());
                    else
                        trace.warning(sStoreGeneralNoProxy, response.m_roleName.c_str(), response.m_setId);
                }
            }
        } else {
            CPersistencyTransactionEvent(0, response).consumer()->post();
        }
    } else {
        CPersistencyTransactionEvent(0, response).consumer()->post();
    }
}
