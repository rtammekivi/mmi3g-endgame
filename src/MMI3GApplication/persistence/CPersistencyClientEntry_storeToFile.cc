/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN28CPersistencyTransactionEventC1EiRK20CPersistencyResponse=0x085164c8 _ZN28CPersistencyTransactionEventD1Ev=0x085164e4 _ZN22CPersistencyFileHeaderC1Ev=0x08518d78 _ZN22CPersistencyFileHeaderD1Ev=0x08518dc8 _ZN26CPersistencyDataSetStreamsC1ERK23CPersistencyInterfaceId=0x0851aa28 _ZN26CPersistencyDataSetStreamsD1Ev=0x0851a650 _ZN16CPersistencyFileC1Ev=0x0851febc _ZN16CPersistencyFileD1Ev=0x0851a688 _ZN7CHBListIP19CPersistencyDataSetEixEi=0x0805f3e4 */
#include "CPersistencyClientEntry.h"

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf584");
extern const CPersistencyInterfaceId sInterfaceId __asm__("d_09cdf5d0");
extern const char sStoreProfile[] __asm__("s_0954d66c");
extern const char sNotFullyOperable[] __asm__("s_0954d694");
extern const char sStressProfile[] __asm__("s_0954d6b8");
extern const char sProfileEarlyAdded[] __asm__("s_0954d710");
extern const char sProfileNormalAdded[] __asm__("s_0954d758");
extern const char sProfileNotChanged[] __asm__("s_0954d7a0");
extern const char sStoreGeneral[] __asm__("s_0954d864");
extern const char sStressGeneral[] __asm__("s_0954d880");
extern const char sGeneralEarlyAdded[] __asm__("s_0954d8d4");
extern const char sGeneralNormalAdded[] __asm__("s_0954d914");

static const unsigned sMinimumDelay = 3000;

unsigned long long hbGetElapsed(unsigned long long since) __asm__("FUN_08096730");

void CPersistencyClientEntry::storeProfileDataToFile(const CPersistencyResponse &response)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStoreProfile, response.m_roleName.c_str());
    if (m_profileDataModified) {
        if (m_fileIO && m_fileIO->isFullyOperable() != 1)
            trace.warning(sNotFullyOperable);
        unsigned elapsed = hbGetElapsed(m_lastStore);
        if (elapsed < sMinimumDelay) {
            trace.warning(sStressProfile, response.m_roleName.c_str(), elapsed / 1000000, sMinimumDelay);
            elapsed = 0;
        }
        m_lastStore += elapsed;
        int hasData = 0;
        CPersistencyFile file;
        CPersistencyFileHeader header;
        header.setRoleName(response.m_roleName);
        header.setProfile(response.m_profile);
        file.setHeader(header);
        CPersistencyDataSetStreams normal(sInterfaceId);
        CPersistencyDataSetStreams early(sInterfaceId);
        for (int i = 0; i < m_profileDataSets.count(); i++) {
            CPersistencyDataSet *dataSet = m_profileDataSets[i];
            if (dataSet) {
                if (dataSet->isModified()) {
                    CHBByteStream stream;
                    stream << *dataSet;
                    if (!dataSet->isNormal()) {
                        early.add(dataSet->setId(), stream);
                        trace.info(sProfileEarlyAdded);
                    } else {
                        normal.add(dataSet->setId(), stream);
                        trace.info(sProfileNormalAdded);
                    }
                }
                dataSet->clearModified();
            }
        }
        if (m_fileIO) {
            if (normal.count()) {
                file.setNormalData(normal);
                hasData = 1;
            }
            if (early.count()) {
                file.setEarlyData(early);
                hasData = 1;
            }
            if (hasData)
                m_fileIO->storeProfileData(response, file);
            else
                CPersistencyTransactionEvent(0, response).consumer()->post();
        }
        m_profileDataModified = 0;
    } else {
        trace.info(sProfileNotChanged);
        CPersistencyTransactionEvent(0, response).consumer()->post();
    }
}

void CPersistencyClientEntry::storeGeneralDataToFile(const CPersistencyResponse &response)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStoreGeneral);
    if (m_fileIO && m_fileIO->isFullyOperable() != 1)
        trace.warning(sNotFullyOperable);
    if (m_generalDataModified == 1) {
        unsigned elapsed = hbGetElapsed(m_lastStore);
        if (elapsed < sMinimumDelay)
            trace.warning(sStressGeneral, response.m_roleName.c_str(), elapsed / 1000000, sMinimumDelay);
        m_lastStore += elapsed;
        int hasData = 0;
        CPersistencyFile file;
        CPersistencyFileHeader header;
        header.setRoleName(response.m_roleName);
        file.setHeader(header);
        CPersistencyDataSetStreams normal(sInterfaceId);
        CPersistencyDataSetStreams early(sInterfaceId);
        for (int i = 0; i < m_generalDataSets.count(); i++) {
            CPersistencyDataSet *dataSet = m_generalDataSets[i];
            if (dataSet) {
                if (dataSet->isModified()) {
                    CHBByteStream stream;
                    stream << *dataSet;
                    if (!dataSet->isNormal()) {
                        early.add(dataSet->setId(), stream);
                        trace.info(sGeneralEarlyAdded);
                    } else {
                        normal.add(dataSet->setId(), stream);
                        trace.info(sGeneralNormalAdded);
                    }
                }
                dataSet->clearModified();
            }
        }
        if (m_fileIO) {
            if (normal.count()) {
                file.setNormalData(normal);
                hasData = 1;
            }
            if (early.count()) {
                file.setEarlyData(early);
                hasData = 1;
            }
            if (hasData)
                m_fileIO->storeGeneralData(response, file);
            else
                CPersistencyTransactionEvent(0, response).consumer()->post();
        }
        m_generalDataModified = 0;
    } else {
        CPersistencyTransactionEvent(0, response).consumer()->post();
    }
}
