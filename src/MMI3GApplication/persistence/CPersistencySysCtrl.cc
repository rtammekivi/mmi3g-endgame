/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN20CPersistencyResponseC1Ev=0x0851401c _ZN19CPersistencyVersionC1Eii=0x08084d62 _ZN19CPersistencyVersionD1Ev=0x08084da2 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN16CPersistencyStubC2Ev=0x08528d18 _ZN16CPersistencyStubD2Ev=0x08528d4c _ZN21CPersistencyAdminStubC2Ev=0x08525760 _ZN21CPersistencyAdminStubD2Ev=0x0852579c _ZN26CPersistencyClientConsumerC2Ev=0x08527f20 _ZN26CPersistencyClientConsumerD2Ev=0x08527f44 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN31CPersistencyTransactionConsumerC1EP19CPersistencySysCtrl=0x08515570 _ZN31CPersistencyTransactionConsumerD1Ev=0x0851552c _ZN24CPersistencyRegistrationC1ER25CPersistencySysCtrlConfig=0x08516878 _ZN24CPersistencyRegistrationD1Ev=0x085176a4 _ZN23CPersistencyPendingListC1Ev=0x085155e8 _ZN7CHBListIP26CPersistencyPendingRequestED2Ev=0x0805f374 _ZN7CHBListIP26CPersistencyPendingRequestEixEi=0x0805f3e4 _ZN7CHBListIP26CPersistencyPendingRequestE6appendERKS1_=0x0805f580 _ZN7CHBListIP26CPersistencyPendingRequestE6resizeEiRKS1_=0x080774b0 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZTV19CPersistencySysCtrl=0x0954886c _ZN19CPersistencySysCtrlC1EP25CPersistencySysCtrlConfig=0x08515608 _ZN19CPersistencySysCtrlD1Ev=0x085159ac _ZN19CPersistencySysCtrlD0Ev=0x085157f8 _ZN26CPersistencyPendingRequestC1EjiRK9CHBStringhhi=0x08513e94 _ZN31CPersistencyTransactionConsumer12processEventEPK23CPersistencyNotifyEvent=0x08515438 _ZN19CPersistencySysCtrl12processEventEPK13CHBTimerEvent=0x0851534c _ZN19CPersistencySysCtrl23requestStoreGeneralDataERK9CHBStringRKhRK19CPersistencyVersionRK13CHBByteStreamRKiSC_=0x08514040 _ZN19CPersistencySysCtrl23requestStoreProfileDataERK9CHBStringRKhRK19CPersistencyVersionRK13CHBByteStreamRKiSC_=0x085141b8 _ZN19CPersistencySysCtrl17requestSetProfileERKh=0x08514428 _ZN19CPersistencySysCtrl30requestSetProfileDataOfProfileERK9CHBStringRKhS4_RK19CPersistencyVersionRK13CHBByteStreamRKiSC_=0x0851469c _ZN19CPersistencySysCtrl27requestSetGeneralDataOfRoleERK9CHBStringRKhRK19CPersistencyVersionRK13CHBByteStreamRKiSC_=0x0851496c _ZN19CPersistencySysCtrl23requestStorePersistencyEv=0x08514b98 _ZN19CPersistencySysCtrl23requestSetFullyOperableERKi=0x08514e28 _ZN19CPersistencySysCtrl27requestGetGeneralDataOfRoleERK9CHBStringRKh=0x08515bf0 _ZN19CPersistencySysCtrl30requestGetProfileDataOfProfileERK9CHBStringRKhS4_=0x08515d6c */
#include "CPersistencySysCtrl.h"

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf48c");
extern const CHBTraceInfo tiInternalEvent __asm__("d_09cdf480");
extern int persistencyProfileKnown __asm__("d_09a37998");
extern CPersistencySysCtrl *persistencySysCtrl __asm__("d_09a37988");
extern const char *const &hbEmptyText() __asm__("FUN_0804d424");
int hbCurrentThread() __asm__("FUN_0807543c");
const char *const &hbThreadName(const int &thread) __asm__("FUN_08074a88");
extern const char sStoreGeneral[] __asm__("s_09548a18");
extern const char sStoreGeneralDenied[] __asm__("s_09548a48");
extern const char sStoreProfile[] __asm__("s_09548a88");
extern const char sStoreProfileDenied[] __asm__("s_09548ab8");
extern const char sSetProfile[] __asm__("s_09548b40");
extern const char sPendingGetProfile[] __asm__("s_09548b58");
extern const char sPendingGetProfileFailed[] __asm__("s_09548b9c");
extern const char sSetProfileData[] __asm__("s_09548bfc");
extern const char sSetProfileDataShutdown[] __asm__("s_09548c5c");
extern const char sPendingGetGeneral[] __asm__("s_09548ca4");
extern const char sPendingGetGeneralFailed[] __asm__("s_09548cdc");
extern const char sSetGeneralData[] __asm__("s_09548d3c");
extern const char sSetGeneralDataShutdown[] __asm__("s_09548d8c");
extern const char sStorePersistency[] __asm__("s_09548e34");
extern const char sNotOperable[] __asm__("s_09548e50");
extern const char sStoreUnblocked[] __asm__("s_09548e90");
extern const char sStoreInProgress[] __asm__("s_09548ec8");
extern const char sSetOperable[] __asm__("s_09548f20");
extern const char sSetOperableTrue[] __asm__("s_09548f3c");
extern const char sSetOperableFalse[] __asm__("s_09548f5c");
extern const char sSetOperableFailed[] __asm__("s_09548f7c");
extern const char sTimerEvent[] __asm__("s_09549654");
extern const char sStoreTimeout[] __asm__("s_09549670");
extern const char sUnhandledEvent[] __asm__("s_09549694");
extern const char sAddPending[] __asm__("s_09549748");
extern const char sGetGeneral[] __asm__("s_0954976c");
extern const char sGetGeneralNoFeedback[] __asm__("s_0954979c");
extern const char sGetGeneralPending[] __asm__("s_095497d4");
extern const char sGetProfile[] __asm__("s_09549814");
extern const char sGetProfileResponse[] __asm__("s_09549854");
extern const char sGetProfileNoFeedback[] __asm__("s_095498b0");
extern const char sGetProfilePending[] __asm__("s_095498e8");
extern const char sEmpty[] __asm__("s_095496c8");
extern const char sCtor[] __asm__("s_095496cc");
extern const char sConfig[] __asm__("s_095496d4");
extern const char sFile[] __asm__("s_095489c4");
extern const char sSecondInstance[] __asm__("s_0954970c");
void hbAssertMessage(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

static inline bool isNullCtrl(CPersistencySysCtrl *p)
{
    if (!p)
        return true;
    return false;
}

enum { NO_HANDLE = -1, ALL_PROFILES = 0xff, ALL_SETS = 0xff };

CPersistencyResponse CPersistencyTransactionEvent::response() const
{
    return m_response;
}

CPersistencyPendingRequest::CPersistencyPendingRequest(unsigned responseId, int type, const CHBString &roleName,
                                                       const unsigned char setId, const unsigned char profile,
                                                       const int handle)
    : m_responseId(responseId), m_type(type), m_roleName(roleName), m_setId(setId), m_profile(profile),
      m_handle(handle)
{
}

void CPersistencySysCtrl::requestStoreGeneralData(const CHBString &roleName, const unsigned char &setId,
                                                  const CPersistencyVersion &version, const CHBByteStream &data,
                                                  const int &storage, const int &storeMode)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStoreGeneral, roleName.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size(),
               storage, storeMode);
    if (CPersistencyState::instance()->state() == CPersistencyState::SHUTDOWN) {
        responseStoreGeneralData(roleName, setId, 0);
        trace.warning(sStoreGeneralDenied, roleName.c_str());
        return;
    }
    CPersistencyResponse response;
    response.m_roleName = roleName;
    response.m_setId = setId;
    response.m_profile = ALL_PROFILES;
    response.m_sessionId = CPersistencyStub::newRequest();
    response.m_responseId = 0x80000000;
    response.m_requestType = 0;
    m_registration.storeGeneralData(response, version.majorVersion(), version.minorVersion(), data, storage,
                                    storeMode);
}

void CPersistencySysCtrl::requestStoreProfileData(const CHBString &roleName, const unsigned char &setId,
                                                  const CPersistencyVersion &version, const CHBByteStream &data,
                                                  const int &storage, const int &storeMode)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStoreProfile, roleName.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size(),
               storage, storeMode);
    if (CPersistencyState::instance()->state() == CPersistencyState::SHUTDOWN) {
        responseStoreProfileData(roleName, setId, 0);
        trace.warning(sStoreProfileDenied, roleName.c_str());
        return;
    }
    CPersistencyResponse response;
    response.m_roleName = roleName;
    response.m_setId = setId;
    response.m_profile = profile();
    response.m_sessionId = CPersistencyStub::newRequest();
    response.m_responseId = 0x80000001;
    response.m_requestType = 0;
    m_registration.storeProfileData(response, version.majorVersion(), version.minorVersion(), data, storage,
                                    storeMode);
}

void CPersistencySysCtrl::requestSetProfile(const unsigned char &newProfile)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSetProfile, newProfile);
    if (m_storeInProgress == 1) {
        if (newProfile == profile())
            responseSetProfile(1);
        else
            responseSetProfile(0);
    } else {
        m_profileResponses = m_registration.setProfileForAllClients(newProfile);
        if (!persistencyProfileKnown)
            m_profileResponses = 0;
        persistencyProfileKnown = 1;
        setProfile(newProfile);
        if (!m_profileResponses)
            responseSetProfile(1);
    }
}

void CPersistencySysCtrl::pendingRequestGetProfileDataOfProfile(const CHBString &roleName,
                                                                const unsigned char &profile,
                                                                const unsigned char &setId, int handle)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sPendingGetProfile, roleName.c_str(), profile, setId);
    CHBByteStream data;
    unsigned short majorVersion = 0;
    unsigned short minorVersion = 0;
    if (handle != NO_HANDLE)
        CPersistencyAdminStub::resumeRequest(handle);
    if (m_registration.getProfileDataOfProfile(roleName, profile, setId, 0, majorVersion, minorVersion, data, this)) {
        responseGetProfileDataOfProfile(roleName, profile, setId, CPersistencyVersion(majorVersion, minorVersion),
                                        data);
    } else {
        trace.error(sPendingGetProfileFailed);
        responseGetProfileDataOfProfile(roleName, profile, setId, CPersistencyVersion(majorVersion, minorVersion),
                                        data);
    }
}

void CPersistencySysCtrl::requestSetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                         const unsigned char &setId,
                                                         const CPersistencyVersion &version,
                                                         const CHBByteStream &data, const int &storage,
                                                         const int &storeMode)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSetProfileData, roleName.c_str(), profile, setId, version.majorVersion(), version.minorVersion(),
               data.size(), storage, storeMode);
    if (CPersistencyState::instance()->state() == CPersistencyState::SHUTDOWN) {
        trace.info(sSetProfileDataShutdown);
        return;
    }
    CPersistencyResponse response;
    response.m_roleName = roleName;
    response.m_setId = setId;
    response.m_profile = profile;
    response.m_sessionId = CPersistencyAdminStub::newRequest();
    response.m_responseId = 0x80000005;
    response.m_requestType = 1;
    m_registration.setProfileDataOfProfile(response, version.majorVersion(), version.minorVersion(), data, storage,
                                           storeMode, this);
}

void CPersistencySysCtrl::pendingRequestGetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                                             int handle)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sPendingGetGeneral, roleName.c_str(), setId);
    CHBByteStream data;
    unsigned short majorVersion = 0;
    unsigned short minorVersion = 0;
    if (handle != NO_HANDLE)
        CPersistencyAdminStub::resumeRequest(handle);
    if (m_registration.getGeneralDataOfRole(roleName, setId, 0, majorVersion, minorVersion, data, this)) {
        responseGetGeneralDataOfRole(roleName, setId, CPersistencyVersion(majorVersion, minorVersion), data);
    } else {
        trace.error(sPendingGetGeneralFailed);
        responseGetGeneralDataOfRole(roleName, setId, CPersistencyVersion(majorVersion, minorVersion), data);
    }
}

void CPersistencySysCtrl::requestSetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId,
                                                      const CPersistencyVersion &version, const CHBByteStream &data,
                                                      const int &storage, const int &storeMode)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSetGeneralData, roleName.c_str(), setId, version.majorVersion(), version.minorVersion(), data.size(),
               storage, storeMode);
    if (CPersistencyState::instance()->state() == CPersistencyState::SHUTDOWN) {
        trace.info(sSetGeneralDataShutdown);
        return;
    }
    CPersistencyResponse response;
    response.m_roleName = roleName;
    response.m_setId = setId;
    response.m_profile = ALL_PROFILES;
    response.m_sessionId = CPersistencyAdminStub::newRequest();
    response.m_responseId = 0x80000007;
    response.m_requestType = 1;
    m_registration.setGeneralDataOfRole(response, version.majorVersion(), version.minorVersion(), data, storage,
                                        storeMode, this);
}

void CPersistencySysCtrl::requestStorePersistency()
{
    CHBTrace trace(&tiGlobal);
    trace.info(sStorePersistency);
    if (CPersistencyState::instance()->state() != CPersistencyState::FULLY_OPERABLE) {
        trace.warning(sNotOperable);
        if (!m_exportPending) {
            responseStorePersistency(0);
        } else {
            exportFiles();
            m_exportPending = 0;
            responseExport(1);
        }
        return;
    }
    if (!m_storeInProgress) {
        CPersistencyResponse response;
        response.m_roleName = hbThreadName(hbCurrentThread());
        response.m_setId = ALL_SETS;
        response.m_profile = ALL_PROFILES;
        response.m_sessionId = -1;
        response.m_requestType = 4;
        if (!m_exportPending) {
            response.m_responseId = 0x80000001;
            m_registration.sendStorePersistencyRequests(this, response);
        } else {
            response.m_responseId = 0x80000002;
            m_registration.sendStorePersistencyRequests(this, response);
        }
        m_storeInProgress = 1;
        m_storeSession = response.m_sessionId;
        trace.info(sStoreUnblocked, response.m_sessionId);
    } else {
        trace.warning(sStoreInProgress);
    }
}

void CPersistencySysCtrl::requestSetFullyOperable(const int &operable)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSetOperable);
    if (operable)
        trace.info(sSetOperableTrue);
    else
        trace.info(sSetOperableFalse);
    int success = m_registration.setFullyOperable(operable);
    if (!success)
        trace.info(sSetOperableFailed);
    CPersistencyResponse response;
    response.m_roleName = hbEmptyText();
    response.m_setId = ALL_SETS;
    response.m_profile = success;
    response.m_sessionId = -1;
    response.m_requestType = 1;
    response.m_responseId = 0x80000008;
    m_registration.sendResponse(response);
}

void CPersistencySysCtrl::processEvent(const CHBTimerEvent *event)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sTimerEvent);
    if (isSameTimer(event->timer(), m_storeTimer)) {
        trace.info(sStoreTimeout);
        m_storeTimer.stop();
        CPersistencyResponse response;
        response.m_roleName = hbThreadName(hbCurrentThread());
        response.m_setId = ALL_SETS;
        response.m_profile = ALL_PROFILES;
        response.m_sessionId = m_storeSession;
        response.m_requestType = 1;
        response.m_responseId = 0x80000001;
        sendResponse(response, 1);
        m_storeInProgress = 0;
    }
}

void CPersistencyTransactionConsumer::processEvent(const CPersistencyNotifyEvent *event)
{
    CHBTrace trace(&tiInternalEvent);
    const CPersistencyTransactionEvent &transaction = event->transaction();
    switch (transaction.type()) {
    case 0:
        m_sysCtrl->sendResponse(transaction.response(), 1);
        break;
    case 1:
        m_sysCtrl->sendResponse(transaction.response(), 0);
        break;
    default:
        trace.warning(sUnhandledEvent);
        break;
    }
}

CPersistencySysCtrl::CPersistencySysCtrl(CPersistencySysCtrlConfig *config)
    : m_transactionConsumer(this),
      m_config(config),
      m_registration(*config),
      m_storeInProgress(0),
      m_storeSession(-99),
      m_exportMedium(sEmpty),
      m_exportPending(0),
      m_storeTimer(this),
      m_profileResponses(0)
{
    persistencyProfileKnown = config->profileSetByClient() ^ 1;
    CHBTrace trace(&tiGlobal);
    trace.info(sCtor);
    trace.info(sConfig, m_config->numberOfProfiles(), m_config->fileLocation().c_str());
    if (!isNullCtrl(persistencySysCtrl))
        hbAssertMessage(115, sFile, sSecondInstance);
    persistencySysCtrl = this;
    initialize();
    m_transactionConsumer.subscribe();
}

CPersistencySysCtrl::~CPersistencySysCtrl()
{
    for (int i = 0; i < m_pendingRequests.count(); ++i)
        delete m_pendingRequests[i];
    m_pendingRequests.resize(0);
    while (m_registration.hasPendingJobs())
        hbSleep(300);
    persistencySysCtrl = 0;
}

void CPersistencySysCtrl::addPendingRequest(unsigned responseId, int type, const CHBString &roleName,
                                            const unsigned char setId, const unsigned char profile, int handle)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sAddPending, responseId, type, roleName.c_str(), setId, profile);
    m_pendingRequests.append(new CPersistencyPendingRequest(responseId, type, roleName, setId, profile, handle));
}

void CPersistencySysCtrl::requestGetGeneralDataOfRole(const CHBString &roleName, const unsigned char &setId)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sGetGeneral, roleName.c_str(), setId);
    CHBByteStream data;
    unsigned short majorVersion = 0;
    unsigned short minorVersion = 0;
    int operable = CPersistencyState::instance()->state() == CPersistencyState::FULLY_OPERABLE;
    if (m_registration.getGeneralDataOfRole(roleName, setId, operable, majorVersion, minorVersion, data, this) == 1) {
        if (!operable)
            trace.warning(sGetGeneralNoFeedback, roleName.c_str());
        responseGetGeneralDataOfRole(roleName, setId, CPersistencyVersion(majorVersion, minorVersion), data);
    } else {
        trace.info(sGetGeneralPending);
        int handle = CPersistencyAdminStub::newRequest();
        addPendingRequest(0x80000000, 7, roleName, setId, 0, handle);
    }
}

void CPersistencySysCtrl::requestGetProfileDataOfProfile(const CHBString &roleName, const unsigned char &profile,
                                                         const unsigned char &setId)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sGetProfile, roleName.c_str(), profile, setId);
    CHBByteStream data;
    unsigned short majorVersion = 0;
    unsigned short minorVersion = 0;
    int operable = CPersistencyState::instance()->state() == CPersistencyState::FULLY_OPERABLE;
    if (m_registration.getProfileDataOfProfile(roleName, profile, setId, operable, majorVersion, minorVersion, data,
                                               this) == 1) {
        trace.info(sGetProfileResponse, roleName.c_str(), profile, setId, majorVersion, minorVersion, data.size());
        if (!operable)
            trace.warning(sGetProfileNoFeedback, roleName.c_str());
        responseGetProfileDataOfProfile(roleName, profile, setId, CPersistencyVersion(majorVersion, minorVersion),
                                        data);
    } else {
        trace.info(sGetProfilePending);
        int handle = CPersistencyAdminStub::newRequest();
        addPendingRequest(0x80000001, 5, roleName, setId, profile, handle);
    }
}
