/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-defer-pop -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN22CPersistencyClientListC1Ev=0x08516858 _ZN7CHBListIP23CPersistencyClientEntryED2Ev=0x0805f374 _ZN7CHBListIP23CPersistencyClientEntryED1Ev=0x0805f374 _ZN7CHBListIP23CPersistencyClientEntryEixEi=0x0805f3e4 _ZNK7CHBListIP23CPersistencyClientEntryEixEi=0x0807193c _ZN7CHBListIP23CPersistencyClientEntryE6appendERKS1_=0x0805f580 _ZN7CHBListIP23CPersistencyClientEntryE6resizeEiRKS1_=0x080774b0 _ZN26CPersistencyFileIOObserverC1Ev=0x08518a68 _ZN26CPersistencyFileIOObserverD1Ev=0x08518aac _ZN23CPersistencyClientEntryC1ERK9CHBStringP18CPersistencyFileIOhP26CPersistencyClientConsumeri=0x08520c4c _ZN23CPersistencyClientEntryD1Ev=0x08520df4 _ZN24CPersistencyFileIOWorkerC1EPP18CPersistencyFileIOR25CPersistencySysCtrlConfig=0x0851e198 _ZN24CPersistencyFileIOWorkerD1Ev=0x0851d6a4 _ZN28CPersistencyTransactionEventD1Ev=0x085164e4 _ZN28CPersistencyTransactionEventC1EiRK20CPersistencyResponse=0x085164c8 _ZTV24CPersistencyRegistration=0x09549c4c _ZN24CPersistencyRegistrationC1ER25CPersistencySysCtrlConfig=0x08516878 _ZN24CPersistencyRegistrationD1Ev=0x085176a4 _ZN24CPersistencyRegistrationD0Ev=0x08517584 _ZN20CPersistencyResponseC1Ev=0x0851666c */
#include "CPersistencyRegistration.h"

extern const CHBTraceInfo tiRegistration __asm__("d_09cdf4a4");
extern const char *const &hbEmptyText() __asm__("FUN_0804d424");
extern const int persistencyResetCounters __asm__("d_095489ac");
extern int persistencyWriteCount __asm__("d_09a37994");
extern int persistencyReadCount __asm__("d_09a37990");
extern const char sFile[] __asm__("s_09549c94");
extern const char sDeleteFiles[] __asm__("s_09549d4c");
extern const char sCtor[] __asm__("s_09549d7c");
extern const char sWorkerThread[] __asm__("s_09549db4");
extern const char sWorkerFailed[] __asm__("s_09549dd4");
extern const char sWorkerStarted[] __asm__("s_09549e30");
extern const char sSetProfile[] __asm__("s_09549e8c");
extern const char sFindClient[] __asm__("s_09549f08");
extern const char sSetProfileData[] __asm__("s_0954a15c");
extern const char sSetGeneralData[] __asm__("s_0954a1a8");
extern const char sGetProfileData[] __asm__("s_0954a1f0");
extern const char sGetGeneralData[] __asm__("s_0954a238");
extern const char sPrint[] __asm__("s_0954a278");
extern const char sGotResponse[] __asm__("s_0954a2a8");
extern const char sDtor[] __asm__("s_0954a3e0");
extern const char sJoining[] __asm__("s_0954a418");
extern const char sAddClient[] __asm__("s_0954a46c");
extern const char sAlreadyRegistered[] __asm__("s_0954a4a0");
extern const char sStoreProfile[] __asm__("s_0954a568");
extern const char sNoProfileClient[] __asm__("s_0954a5ac");
extern const char sStoreGeneral[] __asm__("s_0954a614");
extern const char sNoGeneralClient[] __asm__("s_0954a658");

enum { NO_THREAD = 0x7fff };

void CPersistencyRegistration::deleteFiles(int files, int profile)
{
    CHBTrace trace(&tiRegistration);
    trace.info(sDeleteFiles, files, profile);
    if (!m_fileIO)
        hbAssertFailed(769, sFile);
    if (m_fileIO)
        m_fileIO->deleteFiles(files, profile == -1 ? m_profile : profile);
}

CPersistencyRegistration::CPersistencyRegistration(CPersistencySysCtrlConfig &config)
    : m_fileIO(0), m_profile(0), m_resourceManager(config.resourceManager())
{
    CHBTrace trace(&tiRegistration);
    trace.info(sCtor);
    m_threadId = startPersistencyFileIOWorker(&m_fileIO, config, sWorkerThread);
    if (m_fileIO) {
        if (m_threadId == NO_THREAD) {
            trace.error(sWorkerFailed);
        } else {
            trace.info(sWorkerStarted, m_threadId);
            if (m_fileIO) {
                m_fileIO->setThreadId(&m_threadId);
                m_fileIO->setObserver(&m_observer);
            }
        }
    }
    if (persistencyResetCounters) {
        persistencyWriteCount = 0;
        persistencyReadCount = 0;
    }
}

void runPersistencyFileIOWorker(const CPersistencyFileIOWorkerArgs *args, CHBSemaphore *started)
{
    CPersistencyFileIOWorker worker(args->m_fileIO, args->m_config);
    hbRunThread(started, worker);
}

int CPersistencyRegistration::setProfileForAllClients(int profile)
{
    CHBTrace trace(&tiRegistration);
    trace.info(sSetProfile);
    int changed = 0;
    for (int i = 0; i < m_clients.count(); ++i) {
        CPersistencyClientEntry *client = m_clients[i];
        if (client) {
            if (client->changeProfile(profile))
                ++changed;
        }
    }
    if (changed) {
        CPersistencyResponse response;
        response.m_roleName = hbEmptyText();
        response.m_setId = 0;
        response.m_profile = profile;
        response.m_sessionId = -99;
        response.m_responseId = 0x80000000;
        response.m_requestType = 1;
        sendResponse(response);
    }
    m_profile = profile;
    return changed;
}

CPersistencyClientEntry *CPersistencyRegistration::findClient(const CHBString &roleName)
{
    CHBTrace trace(&tiRegistration);
    CPersistencyClientEntry *found = 0;
    for (int i = 0; i < m_clients.count() && !found; ++i) {
        CPersistencyClientEntry *client = m_clients[i];
        if (client) {
            if (client->roleName() == roleName)
                found = client;
        }
    }
    trace.info(sFindClient, roleName.c_str(), found);
    return found;
}

int CPersistencyRegistration::setProfileDataOfProfile(const CPersistencyResponse &response,
                                                      const unsigned short &majorVersion,
                                                      const unsigned short &minorVersion,
                                                      const CHBByteStream &data, const int &storage, const int &mode,
                                                      CPersistencyClientConsumer *consumer)
{
    CHBTrace trace(&tiRegistration);
    const CHBString &roleName = response.m_roleName;
    int size = data.size();
    trace.info(sSetProfileData, roleName.c_str(), majorVersion, minorVersion,
               response.m_setId, size, storage, mode);
    int temporary = 0;
    if (response.m_profile == m_profile) {
        CPersistencyClientEntry *client = findClient(roleName);
        if (client) {
            client->storeProfileData(response, majorVersion, minorVersion, data, storage, mode, 1);
        } else {
            CPersistencyClientEntry entry(roleName, m_fileIO, m_profile, 0, 0);
            entry.storeProfileData(response, majorVersion, minorVersion, data, storage, mode, 1);
            temporary = 1;
        }
    } else {
        CPersistencyClientEntry entry(roleName, m_fileIO, response.m_profile, 0, 0);
        entry.storeProfileData(response, majorVersion, minorVersion, data, storage, mode, 1);
        temporary = 1;
    }
    return temporary;
}

int CPersistencyRegistration::setGeneralDataOfRole(const CPersistencyResponse &response,
                                                   const unsigned short &majorVersion,
                                                   const unsigned short &minorVersion,
                                                   const CHBByteStream &data, const int &storage, const int &mode,
                                                   CPersistencyClientConsumer *consumer)
{
    CHBTrace trace(&tiRegistration);
    const CHBString &roleName = response.m_roleName;
    int size = data.size();
    trace.info(sSetGeneralData, roleName.c_str(), majorVersion, minorVersion,
               response.m_setId, size, storage, mode);
    CPersistencyClientEntry *client = findClient(roleName);
    int temporary = 0;
    if (client) {
        client->storeGeneralData(response, majorVersion, minorVersion, data, storage, mode, 1);
    } else {
        CPersistencyClientEntry entry(roleName, m_fileIO, m_profile, 0, 0);
        entry.storeGeneralData(response, majorVersion, minorVersion, data, storage, mode, 1);
        temporary = 1;
    }
    return temporary;
}

int CPersistencyRegistration::getProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                      const unsigned char &setId, const int fromClient,
                                                      unsigned short &majorVersion,
                                                      unsigned short &minorVersion, CHBByteStream &data,
                                                      CPersistencyClientConsumer *const consumer)
{
    CHBTrace trace(&tiRegistration);
    trace.info(sGetProfileData, roleName.c_str(), profile, setId, fromClient, m_profile);
    int available = 0;
    if (m_profile == profile) {
        CPersistencyClientEntry *client = findClient(roleName);
        if (client) {
            if (fromClient) {
                CPersistencyResponse response;
                response.m_roleName = roleName;
                response.m_setId = setId;
                response.m_profile = profile;
                response.m_sessionId = -99;
                response.m_responseId = -99;
                response.m_requestType = 4;
                client->requestStoreProfilePersistency(consumer, response);
            } else {
                client->readProfileData(majorVersion, minorVersion, setId, data);
                available = 1;
            }
        } else {
            CPersistencyClientEntry entry(roleName, m_fileIO, profile, 0, 0);
            entry.readProfileData(majorVersion, minorVersion, setId, data);
            available = 1;
        }
    } else {
        CPersistencyClientEntry entry(roleName, m_fileIO, profile, 0, 0);
        entry.readProfileData(majorVersion, minorVersion, setId, data);
        available = 1;
    }
    return available;
}

int CPersistencyRegistration::getGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                                   const int fromClient, unsigned short &majorVersion,
                                                   unsigned short &minorVersion, CHBByteStream &data,
                                                   CPersistencyClientConsumer *const consumer)
{
    CHBTrace trace(&tiRegistration);
    int available = 0;
    int size = data.size();
    trace.info(sGetGeneralData, roleName.c_str(), majorVersion, minorVersion, setId,
               size);
    CPersistencyClientEntry *client = findClient(roleName);
    if (client) {
        if (fromClient == 1) {
            CPersistencyResponse response;
            response.m_roleName = roleName;
            response.m_setId = setId;
            response.m_profile = 0xff;
            response.m_sessionId = -99;
            response.m_responseId = -99;
            response.m_requestType = 4;
            client->requestStoreGeneralPersistency(consumer, response);
        } else {
            client->readGeneralData(majorVersion, minorVersion, setId, data);
            available = 1;
        }
    } else {
        CPersistencyClientEntry entry(roleName, m_fileIO, m_profile, 0, 0);
        entry.readGeneralData(majorVersion, minorVersion, setId, data);
        available = 1;
    }
    return available;
}

void CPersistencyRegistration::printRegistration() const
{
    CHBTrace trace(&tiRegistration);
    trace.info(sPrint);
    for (int i = 0; i < m_clients.count(); ++i) {
        CPersistencyClientEntry *client = m_clients[i];
        if (client)
            client->printEntry(i);
    }
}

int CPersistencyRegistration::gotResponseStoreProfilePersistency() const
{
    CHBTrace trace(&tiRegistration);
    trace.info(sGotResponse);
    int finished = 1;
    for (int i = 0; i < m_clients.count() && finished; ++i) {
        CPersistencyClientEntry *client = m_clients[i];
        if (client) {
            finished = client->isStorePending();
            finished ^= 1;
        }
    }
    printRegistration();
    return finished;
}

CPersistencyRegistration::~CPersistencyRegistration()
{
    CHBTrace trace(&tiRegistration);
    trace.info(sDtor);
    for (int i = 0; i < m_clients.count(); ++i)
        delete m_clients[i];
    m_clients.resize(0);
    if (m_fileIO) {
        while (m_fileIO->pendingJobs() > 0)
            hbSleep(300);
        m_fileIO->stop();
    }
    if (m_threadId != NO_THREAD) {
        trace.info(sJoining);
        hbCancelThread(m_threadId);
        m_threadId = NO_THREAD;
    }
}

void CPersistencyRegistration::addClient(const CHBString &roleName, unsigned char profile, CPersistencyClientConsumer *consumer)
{
    CHBTrace trace(&tiRegistration);
    trace.info(sAddClient, roleName.c_str());
    printRegistration();
    if (!findClient(roleName)) {
        m_clients.append(new CPersistencyClientEntry(roleName, m_fileIO, profile, consumer, 1));
        printRegistration();
    } else {
        trace.warning(sAlreadyRegistered, roleName.c_str());
        m_resourceManager->replyRegistration(roleName, 0);
    }
}

void CPersistencyRegistration::storeProfileData(const CPersistencyResponse &response,
                                                const unsigned short &majorVersion,
                                                const unsigned short &minorVersion,
                                                const CHBByteStream &data, const int &storage, const int &mode)
{
    CHBTrace trace(&tiRegistration);
    const CHBString &roleName = response.m_roleName;
    int size = data.size();
    trace.info(sStoreProfile, roleName.c_str(), majorVersion, minorVersion,
               response.m_setId, size, storage, mode);
    CPersistencyClientEntry *client = findClient(roleName);
    if (client) {
        client->storeProfileData(response, majorVersion, minorVersion, data, storage, mode, 0);
    } else {
        trace.error(sNoProfileClient, roleName.c_str(), majorVersion,
                    minorVersion, response.m_setId, data.size());
        CPersistencyTransactionEvent(1, response).consumer()->post();
    }
}

void CPersistencyRegistration::storeGeneralData(const CPersistencyResponse &response,
                                                const unsigned short &majorVersion,
                                                const unsigned short &minorVersion,
                                                const CHBByteStream &data, const int &storage, const int &mode)
{
    CHBTrace trace(&tiRegistration);
    const CHBString &roleName = response.m_roleName;
    const unsigned char &setId = response.m_setId;
    int size = data.size();
    trace.info(sStoreGeneral, roleName.c_str(), majorVersion, minorVersion,
               setId, size, storage, mode);
    CPersistencyClientEntry *client = findClient(roleName);
    if (client) {
        client->storeGeneralData(response, majorVersion, minorVersion, data, storage, mode, 0);
    } else {
        hbAssertFailed(509, sFile);
        trace.error(sNoGeneralClient, roleName.c_str(), majorVersion,
                    minorVersion, setId, data.size());
        CPersistencyTransactionEvent(1, response).consumer()->post();
    }
}
