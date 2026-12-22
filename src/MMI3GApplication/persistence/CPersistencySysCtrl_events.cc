/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN20CPersistencyResponseC1Ev=0x0851401c _ZN7CHBListIP26CPersistencyPendingRequestEixEi=0x0805f3e4 _ZN7CHBListIP26CPersistencyPendingRequestE6removeERKS1_=0x0807bf28 _ZN19CPersistencySysCtrl12processEventEPK23CPersistencyClientEvent=0x0851611c */
#include "CPersistencySysCtrl.h"

extern const CHBTraceInfo tiGlobal __asm__("d_09cdf48c");
int hbCurrentThread() __asm__("FUN_0807543c");
const char *const &hbThreadName(const int &thread) __asm__("FUN_08074a88");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
unsigned hbUptime() __asm__("FUN_080807ac");
int hbPrintf(const char *fmt, ...) __asm__("FUN_08048fc4");
extern const char sFile[] __asm__("s_095489c4");
extern const char sEvent[] __asm__("s_09548fa8");
extern const char sRequestProfileData[] __asm__("s_09548fe0");
extern const char sRequestGeneralData[] __asm__("s_09549028");
extern const char sRequestStoreGeneral[] __asm__("s_09549070");
extern const char sRequestStoreProfile[] __asm__("s_095490c4");
extern const char sResponseStoreGeneral[] __asm__("s_09549118");
extern const char sResponseStoreProfile[] __asm__("s_0954916c");
extern const char sImplVersion[] __asm__("s_095491c0");
extern const char sNop[] __asm__("s_09549200");
extern const char sSend[] __asm__("s_0954925c");
extern const char sPrepareNormal[] __asm__("s_095492cc");
extern const char sSendStoreGeneral[] __asm__("s_09549318");
extern const char sSendStoreProfile[] __asm__("s_0954934c");
extern const char sUnhandledResponse[] __asm__("s_09549380");
extern const char sPrepareAdmin[] __asm__("s_095493cc");
extern const char sSendSetGeneralData[] __asm__("s_09549418");
extern const char sSendSetProfileData[] __asm__("s_09549450");
extern const char sSendStorePersistency[] __asm__("s_0954948c");
extern const char sSendSetProfile[] __asm__("s_095494c0");
extern const char sSendExport[] __asm__("s_095494f0");
extern const char sSendExportTime[] __asm__("s_0954951c");
extern const char sSendDeleteFiles[] __asm__("s_09549540");
extern const char sInternalRequest[] __asm__("s_09549570");
extern const char sResponselessRequest[] __asm__("s_095495b8");
extern const char sUnhandledRequest[] __asm__("s_09549604");
extern const char sPending[] __asm__("s_09549928");
extern const char sPendingIndex[] __asm__("s_09549940");
extern const char sPendingRange[] __asm__("s_0954996c");
extern const char sPendingUnhandledGeneral[] __asm__("s_0954998c");
extern const char sPendingUnhandledProfile[] __asm__("s_09549a00");
extern const char sPendingUnhandled[] __asm__("s_09549a78");
extern const char sProcessEvent[] __asm__("s_09549aa8");
extern const char sWaiting[] __asm__("s_09549ae0");
extern const char sNoResponse[] __asm__("s_09549b04");
extern const char sUnhandledId[] __asm__("s_09549b2c");

enum { ALL_PROFILES = 0xff, ALL_SETS = 0xff };

void CPersistencySysCtrl::printEventInfo(const CPersistencyClientEvent *event)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sEvent);
    switch (event->updateId()) {
    case 0:
        trace.info(sRequestProfileData);
        break;
    case 1:
        trace.info(sRequestGeneralData);
        break;
    case 2:
        trace.info(sRequestStoreGeneral);
        break;
    case 3:
        trace.info(sRequestStoreProfile);
        break;
    case 0x80000000:
        trace.info(sResponseStoreGeneral);
        break;
    case 0x80000001:
        trace.info(sResponseStoreProfile);
        break;
    case 0xfffffffe:
        trace.info(sImplVersion);
        break;
    case 0xffffffff:
        trace.info(sNop);
        break;
    }
}

void CPersistencySysCtrl::sendResponse(const CPersistencyResponse &response, int success)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sSend, response.m_requestType, response.m_responseId, response.m_sessionId, response.m_roleName.c_str(),
               response.m_profile, response.m_setId, success);
    if (response.m_requestType == 0) {
        if (response.m_sessionId >= 0) {
            trace.info(sPrepareNormal, response.m_sessionId);
            CPersistencyStub::resumeRequest(response.m_sessionId);
        }
        switch (response.m_responseId) {
        case 0x80000000:
            trace.info(sSendStoreGeneral, response.m_roleName.c_str());
            responseStoreGeneralData(response.m_roleName, response.m_setId, success);
            break;
        case 0x80000001:
            trace.info(sSendStoreProfile, response.m_roleName.c_str());
            responseStoreProfileData(response.m_roleName, response.m_setId, success);
            break;
        default:
            trace.warning(sUnhandledResponse, response.m_responseId);
            break;
        }
    } else if (response.m_requestType == 1) {
        if (response.m_sessionId >= 0) {
            trace.info(sPrepareAdmin, response.m_sessionId);
            CPersistencyAdminStub::resumeRequest(response.m_sessionId);
        }
        CPersistencyState *state = CPersistencyState::instance();
        switch (response.m_responseId) {
        case 0x80000007:
            trace.info(sSendSetGeneralData, response.m_roleName.c_str());
            responseSetGeneralDataOfRole(response.m_roleName, response.m_setId, success);
            break;
        case 0x80000005:
            trace.info(sSendSetProfileData, response.m_roleName.c_str());
            responseSetProfileDataOfProfile(response.m_roleName, response.m_profile, response.m_setId, success);
            break;
        case 0x80000001:
            trace.info(sSendStorePersistency, response.m_roleName.c_str());
            responseStorePersistency(success);
            break;
        case 0x80000000:
            if (--m_profileResponses == 0) {
                trace.info(sSendSetProfile, response.m_roleName.c_str());
                responseSetProfile(success);
            }
            break;
        case 0x80000002:
            trace.info(sSendExport, response.m_roleName.c_str());
            hbPrintf(sSendExportTime, hbUptime() % 10000);
            responseExport(success);
            break;
        case 0x80000008:
            if (state->state() == CPersistencyState::FULLY_OPERABLE)
                setFullyOperable(1);
            else
                setFullyOperable(0);
            responseSetFullyOperable(response.m_profile && success);
            break;
        case 0x80000009:
            trace.info(sSendDeleteFiles, response.m_deletedFiles);
            responseDeleteFiles(response.m_deletedFiles);
            break;
        case 0x80000004:
        case 0x80000006:
            break;
        default:
            trace.warning(sUnhandledResponse, response.m_responseId);
            break;
        }
    } else if (response.m_requestType == 2) {
        trace.info(sInternalRequest);
    } else if (response.m_requestType == 4) {
        trace.info(sResponselessRequest);
    } else {
        trace.warning(sUnhandledRequest, response.m_requestType);
    }
}

void CPersistencySysCtrl::handlePendingRequests(const CPersistencyClientEvent *event)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sPending);
    const CPersistencyClient *client = event->client();
    if (client) {
        for (int i = 0; i < m_pendingRequests.count();) {
            int handled = 0;
            trace.info(sPendingIndex, i, m_pendingRequests.count());
            if (i >= m_pendingRequests.count())
                hbFatal(988, sFile, sPendingRange);
            CPersistencyPendingRequest *request = m_pendingRequests[i];
            if (request && request->m_responseId == event->updateId()) {
                switch (request->m_responseId) {
                case 0x80000000:
                    if (request->m_type == 7) {
                        CHBString roleName = client->roleName();
                        if (roleName == request->m_roleName) {
                            pendingRequestGetGeneralDataOfRole(request->m_roleName, request->m_setId, request->m_handle);
                            handled = 1;
                        }
                    } else {
                        trace.warning(sPendingUnhandledGeneral);
                    }
                    break;
                case 0x80000001:
                    if (request->m_type == 5) {
                        CHBString roleName = client->roleName();
                        if (roleName == request->m_roleName) {
                            pendingRequestGetProfileDataOfProfile(request->m_roleName, request->m_profile,
                                                                  request->m_setId, request->m_handle);
                            handled = 1;
                        }
                    } else {
                        trace.warning(sPendingUnhandledProfile);
                    }
                    break;
                default:
                    trace.warning(sPendingUnhandled);
                    break;
                }
            }
            if (handled) {
                m_pendingRequests.erase(request);
                delete request;
            } else {
                ++i;
            }
        }
    }
}

void CPersistencySysCtrl::processEvent(const CPersistencyClientEvent *event)
{
    CHBTrace trace(&tiGlobal);
    trace.info(sProcessEvent);
    printEventInfo(event);
    const CPersistencyClient *client = event->client();
    switch (event->updateId()) {
    case 0x80000000:
        if (client) {
            CHBString roleName = client->roleName();
            m_registration.gotResponseStoreGeneral(roleName);
            if (m_storeInProgress) {
                if (m_registration.gotResponseStoreProfilePersistency()) {
                    m_storeInProgress = 0;
                    CPersistencyResponse response;
                    response.m_roleName = hbThreadName(hbCurrentThread());
                    response.m_setId = ALL_SETS;
                    response.m_profile = ALL_PROFILES;
                    response.m_sessionId = m_storeSession;
                    response.m_requestType = 1;
                    response.m_responseId = 0x80000001;
                    if (m_exportPending) {
                        exportFiles();
                        m_exportPending = 0;
                        response.m_responseId = 0x80000002;
                    }
                    m_registration.sendResponse(response);
                } else {
                    trace.info(sWaiting);
                }
            } else {
                trace.warning(sNoResponse, roleName.c_str());
            }
            handlePendingRequests(event);
        }
        break;
    case 0x80000001:
        if (client) {
            CHBString roleName = client->roleName();
            m_registration.gotResponseStoreProfile(roleName);
            if (m_storeInProgress) {
                if (m_registration.gotResponseStoreProfilePersistency()) {
                    m_storeInProgress = 0;
                    CPersistencyResponse response;
                    response.m_roleName = hbThreadName(hbCurrentThread());
                    response.m_setId = ALL_SETS;
                    response.m_profile = ALL_PROFILES;
                    response.m_sessionId = m_storeSession;
                    response.m_requestType = 1;
                    response.m_responseId = 0x80000001;
                    if (m_exportPending) {
                        exportFiles();
                        m_exportPending = 0;
                        response.m_responseId = 0x80000002;
                    }
                    m_registration.sendResponse(response);
                }
            } else {
                trace.warning(sNoResponse, roleName.c_str());
            }
            handlePendingRequests(event);
        }
        break;
    default:
        trace.info(sUnhandledId, event->updateId());
        break;
    }
}
