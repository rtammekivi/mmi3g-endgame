/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN19CPersistencyVersionC1Eii=0x08084d62 _ZN19CPersistencyVersionD1Ev=0x08084da2 _ZN19CPersistencyDataSetC1ER13CHBByteStream=0x08523358 _ZN19CPersistencyDataSetC1ERKhRKtS3_RK13CHBByteStreamRKiS8_=0x08523280 _ZN28CPersistencyTransactionEventD1Ev=0x085164e4 _ZN28CPersistencyTransactionEventC1EiRK20CPersistencyResponse=0x085164c8 _ZN20CPersistencyResponseC1Ev=0x0851fcf8 _ZN7CHBListIP19CPersistencyDataSetEixEi=0x0805f3e4 _ZN7CHBListIP19CPersistencyDataSetE6resizeEiRKS1_=0x080774b0 _ZN7CHBListIP19CPersistencyDataSetE6insertEiiRKS1_=0x0805f480 _ZN23CPersistencyClientEntryC1ERK9CHBStringP18CPersistencyFileIOhP26CPersistencyClientConsumeri=0x08520c4c _ZTV23CPersistencyClientEntry=0x0954d250 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7CHBListIP19CPersistencyDataSetEC1Ev=0x0851ff9c */
#include "CPersistencyClientEntry.h"

unsigned long long hbClockTime(int id) __asm__("FUN_080807f0");

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf584");
extern const int sCheckReadable __asm__("d_095489ac");
extern int sProfileDataReadable __asm__("d_09a37990");
extern int sGeneralDataReadable __asm__("d_09a37994");
extern int sProfileSet __asm__("d_09a37998");
extern const char sCtor[] __asm__("s_0954d65c");
extern const char sEmpty[] __asm__("s_0954d27c");
extern const char sPrintEntry[] __asm__("s_0954d2f4");
extern const char sFindDataSet[] __asm__("s_0954d318");
extern const char sFoundEntry[] __asm__("s_0954d330");
extern const char sSendProfileData[] __asm__("s_0954d368");
extern const char sSendProfileNoProxy[] __asm__("s_0954d384");
extern const char sSendProfileNoData[] __asm__("s_0954d3ac");
extern const char sSendGeneralData[] __asm__("s_0954d3d8");
extern const char sSendGeneralNoProxy[] __asm__("s_0954d3f4");
extern const char sSendGeneralNoData[] __asm__("s_0954d41c");
extern const char sSendAllProfileData[] __asm__("s_0954d448");
extern const char sSendAllGeneralData[] __asm__("s_0954d474");
extern const char sClearProfileData[] __asm__("s_0954d4c4");
extern const char sReadProfileData[] __asm__("s_0954d4dc");
extern const char sReadProfileNormal[] __asm__("s_0954d510");
extern const char sReadProfileEarly[] __asm__("s_0954d54c");
extern const char sClearGeneralData[] __asm__("s_0954d584");
extern const char sReadGeneralData[] __asm__("s_0954d59c");
extern const char sReadGeneralSize[] __asm__("s_0954d5b8");
extern const char sReadGeneralNormal[] __asm__("s_0954d5ec");
extern const char sReadGeneralFailed[] __asm__("s_0954d61c");
extern const char sGotResponseProfile[] __asm__("s_0954d7e0");
extern const char sUnexpectedResponseProfile[] __asm__("s_0954d808");
extern const char sGotResponseGeneral[] __asm__("s_0954d954");
extern const char sUnexpectedResponseGeneral[] __asm__("s_0954d97c");
extern const char sChangeProfile[] __asm__("s_0954d9d8");

void CPersistencyClientEntry::printEntry(int index)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sPrintEntry, index, m_roleName.c_str(), m_proxy, m_generalDataSets.count(), m_profileDataSets.count(),
               m_generalStorePending, m_profileStorePending);
}

CPersistencyDataSet *CPersistencyClientEntry::findDataSet(CPersistencyDataSetList &list, const unsigned char &setId)
{
    CPersistencyDataSet *found = 0;
    CHBTrace trace(&tiGlobal);
    trace.info(sFindDataSet, m_roleName.c_str(), list.count(), setId);
    for (int i = 0; i < list.count() && !found; i++) {
        CPersistencyDataSet *dataSet = list[i];
        if (dataSet && dataSet->setId() == setId)
            found = dataSet;
    }
    trace.info(sFoundEntry, m_roleName.c_str(), found);
    return found;
}

void CPersistencyClientEntry::sendProfileData(const unsigned char &setId)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSendProfileData, m_roleName.c_str(), setId, m_profileDataSets.count());
    CPersistencyDataSet *dataSet = findDataSet(m_profileDataSets, setId);
    if (dataSet) {
        if (m_proxy)
            m_proxy->sendProfileData(setId, CPersistencyVersion(dataSet->majorVersion(), dataSet->minorVersion()),
                                     dataSet->data());
        else
            trace.error(sSendProfileNoProxy, m_roleName.c_str(), setId);
    } else {
        trace.warning(sSendProfileNoData, m_roleName.c_str(), setId);
        if (m_proxy) {
            CHBByteStream empty;
            m_proxy->sendProfileData(setId, CPersistencyVersion(0, 0), empty);
        } else {
            trace.error(sSendProfileNoProxy, m_roleName.c_str(), setId);
        }
    }
}

void CPersistencyClientEntry::sendGeneralData(const unsigned char &setId)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSendGeneralData, m_roleName.c_str(), setId, m_generalDataSets.count());
    CPersistencyDataSet *dataSet = findDataSet(m_generalDataSets, setId);
    if (dataSet) {
        if (m_proxy)
            m_proxy->sendGeneralData(setId, CPersistencyVersion(dataSet->majorVersion(), dataSet->minorVersion()),
                                     dataSet->data());
        else
            trace.error(sSendGeneralNoProxy, m_roleName.c_str(), setId);
    } else {
        trace.warning(sSendGeneralNoData, m_roleName.c_str(), setId);
        if (m_proxy) {
            CHBByteStream empty;
            m_proxy->sendGeneralData(setId, CPersistencyVersion(0, 0), empty);
        } else {
            trace.error(sSendGeneralNoProxy, m_roleName.c_str(), setId);
        }
    }
}

void CPersistencyClientEntry::sendAllProfileData()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSendAllProfileData, m_roleName.c_str(), m_profileDataSets.count(), sProfileSet);
    if (m_proxy && (!sCheckReadable || sProfileDataReadable)) {
        CHBByteStream empty;
        if (m_profileDataSets.count() == 0) {
            m_proxy->sendProfileData(0, CPersistencyVersion(0, 0), empty);
        } else {
            for (int i = 0; i < m_profileDataSets.count(); i++) {
                CPersistencyDataSet *dataSet = m_profileDataSets[i];
                if (dataSet)
                    m_proxy->sendProfileData(dataSet->setId(),
                                             CPersistencyVersion(dataSet->majorVersion(), dataSet->minorVersion()),
                                             dataSet->data());
            }
        }
        m_proxy->sendProfileData(255, CPersistencyVersion(0, 0), empty);
    }
}

void CPersistencyClientEntry::sendAllGeneralData()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSendAllGeneralData, m_roleName.c_str(), m_generalDataSets.count());
    if (m_proxy && (!sCheckReadable || sGeneralDataReadable)) {
        CHBByteStream empty;
        if (m_generalDataSets.count() == 0) {
            m_proxy->sendGeneralData(0, CPersistencyVersion(0, 0), empty);
        } else {
            for (int i = 0; i < m_generalDataSets.count(); i++) {
                CPersistencyDataSet *dataSet = m_generalDataSets[i];
                if (dataSet)
                    m_proxy->sendGeneralData(dataSet->setId(),
                                             CPersistencyVersion(dataSet->majorVersion(), dataSet->minorVersion()),
                                             dataSet->data());
            }
        }
        m_proxy->sendGeneralData(255, CPersistencyVersion(0, 0), empty);
    }
}

void CPersistencyClientEntry::clearProfileData()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sClearProfileData, m_roleName.c_str());
    for (int i = 0; i < m_profileDataSets.count(); i++)
        delete m_profileDataSets[i];
    m_profileDataSets.resize(0);
    m_profileDataModified = 1;
}

bool CPersistencyClientEntry::readProfileDataFromFile(const unsigned char &profile)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sReadProfileData, m_roleName.c_str(), profile);
    CHBByteStream normal;
    CHBByteStream early;
    clearProfileData();
    if (m_fileIO) {
        if (m_fileIO->readProfileData(normal, early, m_roleName, profile)) {
            while (normal.available()) {
                CHBByteStream part;
                normal >> part;
                trace.info(sReadProfileNormal, part.size());
                addProfileDataSet(new CPersistencyDataSet(part));
            }
            while (early.available()) {
                CHBByteStream part;
                early >> part;
                trace.info(sReadProfileEarly, part.size());
                addProfileDataSet(new CPersistencyDataSet(part));
            }
            return true;
        }
        return false;
    }
    return false;
}

void CPersistencyClientEntry::clearGeneralData()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sClearGeneralData, m_roleName.c_str());
    for (int i = 0; i < m_generalDataSets.count(); i++)
        delete m_generalDataSets[i];
    m_generalDataSets.resize(0);
    m_generalDataModified = 1;
}

bool CPersistencyClientEntry::readGeneralDataFromFile()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sReadGeneralData);
    CHBByteStream normal;
    CHBByteStream early;
    clearGeneralData();
    if (m_fileIO) {
        if (m_fileIO->readGeneralData(normal, early, m_roleName)) {
            trace.info(sReadGeneralSize, normal.size(), normal.available());
            while (normal.available()) {
                CHBByteStream part;
                normal >> part;
                trace.info(sReadGeneralNormal, part.size());
                CPersistencyDataSet *dataSet = new CPersistencyDataSet(part);
                if (dataSet) {
                    if (dataSet->setId() == 0)
                        m_generalDataSets.prepend(dataSet);
                    else
                        addGeneralDataSet(dataSet);
                } else {
                    trace.error(sReadGeneralFailed);
                }
            }
            while (early.available()) {
                CHBByteStream part;
                early >> part;
                addGeneralDataSet(new CPersistencyDataSet(part));
            }
            return true;
        }
        return false;
    }
    return false;
}

void CPersistencyClientEntry::gotResponseStoreProfilePersistency()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sGotResponseProfile, m_roleName.c_str());
    if (m_profileStorePending) {
        m_profileStorePending = 0;
        m_response.m_roleName = m_roleName;
        m_response.m_profile = m_profile;
        m_response.m_requestType = 4;
        storeProfileDataToFile(m_response);
    } else {
        trace.warning(sUnexpectedResponseProfile, m_roleName.c_str());
    }
}

void CPersistencyClientEntry::gotResponseStoreGeneralPersistency()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sGotResponseGeneral, m_roleName.c_str());
    if (m_generalStorePending) {
        m_generalStorePending = 0;
        m_response.m_roleName = m_roleName;
        m_response.m_profile = 255;
        m_response.m_requestType = 4;
        storeGeneralDataToFile(m_response);
    } else {
        trace.warning(sUnexpectedResponseGeneral, m_roleName.c_str());
    }
}

int CPersistencyClientEntry::changeProfile(int profile)
{
    int changed = 0;
    CHBTrace trace(&tiGlobal);
    trace.info(sChangeProfile, profile);
    if (profile != m_profile || !sProfileSet) {
        changed = 1;
        CPersistencyResponse response;
        response.m_sessionId = -99;
        response.m_responseId = 0x80000000;
        response.m_roleName = m_roleName;
        response.m_setId = 255;
        response.m_profile = m_profile;
        response.m_requestType = 1;
        if (m_profileDataModified == 1 && sProfileSet == 1)
            storeProfileDataToFile(response);
        else
            CPersistencyTransactionEvent(0, response).consumer()->post();
        m_profile = profile;
        readProfileDataFromFile(m_profile);
        sendAllProfileData();
    }
    return changed;
}

CPersistencyClientEntry::CPersistencyClientEntry(const CHBString &roleName, CPersistencyFileIO *fileIO,
                                                 const unsigned char profile, CPersistencyClientConsumer *consumer,
                                                 int createProxy)
    : m_roleName(roleName), m_proxy(createProxy ? CPersistencyClientProxy::getProxy(roleName.c_str()) : 0),
      m_consumer(consumer), m_fileIO(fileIO), m_profile(profile), m_generalStorePending(0),
      m_profileStorePending(0), m_generalDataModified(0), m_profileDataModified(0), m_lastStore(hbClockTime(0))
{
    CHBTrace trace(&tiGlobal);
    trace.info(sCtor, m_roleName.c_str(), m_proxy, m_consumer);
    m_response.m_sessionId = -99;
    m_response.m_responseId = (unsigned)-99;
    m_response.m_roleName = sEmpty;
    m_response.m_profile = 255;
    m_response.m_setId = 255;
    m_response.m_requestType = 3;
    readGeneralDataFromFile();
    readProfileDataFromFile(profile);
    sendAllGeneralData();
    if (sProfileSet == 1)
        sendAllProfileData();
}

