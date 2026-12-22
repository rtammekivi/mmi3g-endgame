/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN12CtemicGcfRefC1EP9GCFStruct=0x08fd14c4 */
#include "CtemicBthsApi.h"

extern const CHBTraceInfo traceEventAddressBookChanged __asm__("d_09d78408");
extern const CHBTraceInfo traceEventAddressBookEntry __asm__("d_09d78438");
extern const CHBTraceInfo traceEventAddressBookEntryId __asm__("d_09d78444");
extern const CHBTraceInfo traceRespAddressBookTrustProfile __asm__("d_09d78468");
extern const CHBTraceInfo traceOnAddressBookTrustProfile __asm__("d_09d78474");
extern const CHBTraceInfo traceRespAddressBookSetProfile __asm__("d_09d78480");
extern const CHBTraceInfo traceOnAddressBookSetProfile __asm__("d_09d7848c");
extern const CHBTraceInfo traceRespAddressBookGetProfiles __asm__("d_09d784a4");
extern const CHBTraceInfo traceRespAddressBookCreateEntry __asm__("d_09d784d4");
extern const CHBTraceInfo traceOnAddressBookDeleteEntry __asm__("d_09d784f8");
extern const CHBTraceInfo traceRespAddressBookSearchSpeller __asm__("d_09d78504");
extern const CHBTraceInfo traceOnAddressBookSearchSpeller __asm__("d_09d78510");
extern const CHBTraceInfo traceOnAddressBookReadDetails __asm__("d_09d78534");
extern const CHBTraceInfo traceOnAddressBookWindow __asm__("d_09d7854c");
extern const CHBTraceInfo traceRespAddressBookView __asm__("d_09d78558");
extern const CHBTraceInfo traceReqVersion __asm__("d_09d78bf4");
extern const CHBTraceInfo traceOnRespAudio __asm__("d_09d78c00");
extern const CHBTraceInfo traceReqAudio __asm__("d_09d78c0c");

extern const char sPasswd[] __asm__("s_09961590");
extern const char sAudioRequired[] __asm__("s_09962540");
extern const char sSwdlGetVersion[] __asm__("s_09962550");
extern const char sPhonebook[] __asm__("s_09966428");
extern const char sEntryId[] __asm__("s_09966a08");
extern const char sOnAddressBookViewGcfStructIsNull[] __asm__("s_09967108");
extern const char sText[] __asm__("d_099671a8");
extern const char sOnAddressBookViewCallbackDoesNotWorkedCorrect[] __asm__("s_099671ac");
extern const char sEventAbEntry[] __asm__("s_09967230");
extern const char sRespAddressBookViewDontGotAGcfStruct[] __asm__("s_09967244");
extern const char sHash[] __asm__("s_09967284");
extern const char sRespAddressBookViewErrorAppendingData[] __asm__("s_099672a4");
extern const char sGeneralInfo[] __asm__("s_099672e0");
extern const char sMove[] __asm__("s_099672f0");
extern const char sOnAddressBookWindowNotAbleToGetValues[] __asm__("s_099672f8");
extern const char sOnAddressBookReadDetailsGcfStructIsNull[] __asm__("s_09967378");
extern const char sOnAddressBookReadDetailsNotAbleToGetValues[] __asm__("s_099673b8");
extern const char sOnAddressBookReadDetailsCallbackDoesNotWorkedCorrect[] __asm__("s_09967400");
extern const char sOnAddressBookSearchSpellerGcfStructIsNull[] __asm__("s_09967490");
extern const char sSpellerMode[] __asm__("s_099674d0");
extern const char sCharacter[] __asm__("s_099674e0");
extern const char sOnAddressBookSearchSpellerNotAbleToGetValues[] __asm__("s_099674ec");
extern const char sOnAddressBookSearchSpellerCallbackDoesNotWorkedCorrect[] __asm__("s_09967534");
extern const char sRespAddressBookSearchSpellerNoDataobjectWasGiven[] __asm__("s_09967584");
extern const char sRespAddressBookSearchSpellerDontGotAGcfStruct[] __asm__("s_099675cc");
extern const char sMatchedName[] __asm__("s_09967614");
extern const char sRespAddressBookSearchSpellerErrorAppendingData[] __asm__("s_09967624");
extern const char sOnAddressBookDeleteEntryGcfStructIsNull[] __asm__("s_09967668");
extern const char sOnAddressBookDeleteEntryNotAbleToGetValues[] __asm__("s_099676a8");
extern const char sOnAddressBookDeleteEntryCallbackDoesNotWorkedCorrect[] __asm__("s_099676f0");
extern const char sRespAddressBookCreateEntryNoDataobjectWasGiven[] __asm__("s_09967780");
extern const char sRespAddressBookCreateEntryNotAbleToAddEntryid[] __asm__("s_099677c4");
extern const char sOnAddressBookSetProfileGcfStructIsNull[] __asm__("s_09967808");
extern const char sProfileId[] __asm__("s_09967848");
extern const char sOnAddressBookSetProfileNotAbleToGetPidPwd[] __asm__("s_09967854");
extern const char sOnAddressBookSetProfileCallbackDoesNotWorkedCorrect[] __asm__("s_0996789c");
extern const char sOnAddressBookSetProfileNoDataobjectWasGiven[] __asm__("s_099678e8");
extern const char sOnAddressBookTrustProfileGcfStructIsNull[] __asm__("s_09967928");
extern const char sTrustMode[] __asm__("s_09967968");
extern const char sOnAddressBookTrustProfileNotAbleToGetMode[] __asm__("s_09967974");
extern const char sOnAddressBookTrustProfileCallbackDoesNotWorkedCorrect[] __asm__("s_099679b8");
extern const char sRespAddressBookTrustProfileNoDataobjectWasGiven[] __asm__("s_09967a08");
extern const char sRespAddressBookProfileNoPDatatObkject[] __asm__("s_09967ad0");
extern const char sRespAddressBookProfileDontGotAGcfStruct[] __asm__("s_09967b08");
extern const char sEventABChangedPidDFlagD[] __asm__("s_09967b70");
extern const char sEventAbChanged[] __asm__("s_09967b90");
extern const char sEventABChangedDontGotAGcfStruct[] __asm__("s_09967ba4");
extern const char sFlag[] __asm__("s_09967bdc");
extern const char sEventABChangedErrorAppendingData[] __asm__("s_09967be4");
extern const char sReqAudioDontGotAGcfStruct[] __asm__("s_09967cc0");
extern const char sSwitch[] __asm__("s_09967cf4");
extern const char sReqAudioErrorAppendingData[] __asm__("s_09967cfc");
extern const char sReqAudioErrorExecutingExecuteSSSCall[] __asm__("s_09967d2c");
extern const char sReqAudioNotAbleToFreeGcfStruct[] __asm__("s_09967d68");
extern const char sOnRespAudioNoCallbackObject[] __asm__("s_09967da0");
extern const char sOnRespAudioGcfStructIsNull[] __asm__("s_09967dd0");
extern const char sReqVersionDontGotAGcfStruct[] __asm__("s_09967e04");
extern const char sReqVersionErrorExecutingExecuteSSSCall[] __asm__("s_09967e38");
extern const char sReqVersionNotAbleToFreeGcfStruct[] __asm__("s_09967e74");

int CtemicBthsApi::respAddressBookView(int entryId, int book, CHBString info, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookView);
    GCFStruct *gcf = 0;
    if (!ref)
        gcf = createEvent(m_service.c_str(), sEventAbEntry);
    else
        gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespAddressBookViewDontGotAGcfStruct);
    else {
        if (GCFStruct_AppendIntFV(gcf, sEntryId, entryId)
            || GCFStruct_AppendIdentFV(gcf, sPhonebook, bthsEnumName(bthsPhonebookNames, book))
            || GCFStruct_AppendStringFV(gcf, sGeneralInfo, info.c_str()))
            trace.error(sRespAddressBookViewErrorAppendingData);
        else if (ref)
            return sendResultResp(result, &gcf);
        else
            return sendGCF(&gcf);
    }
    freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::onAddressBookWindow(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookWindow);
    int *entryId = 0;
    char *move = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookViewGcfStructIsNull);
        if (GCFStruct_GetInteger(gcf, sEntryId, &entryId) || GCFStruct_GetIdentifier(gcf, sMove, &move))
            trace.error(sOnAddressBookWindowNotAbleToGetValues);
        else {
            int direction = bthsEnumValue(bthsWindowMoveNames, move);
            if (callback->onAddressBookWindow(*entryId, direction, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnAddressBookViewCallbackDoesNotWorkedCorrect);
        }
    }
}

void CtemicBthsApi::onAddressBookReadDetails(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookReadDetails);
    int *entryId = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookReadDetailsGcfStructIsNull);
        if (GCFStruct_GetInteger(gcf, sEntryId, &entryId))
            trace.error(sOnAddressBookReadDetailsNotAbleToGetValues);
        else if (callback->onAddressBookReadDetails(*entryId, new CtemicGcfRef(gcf)) != 1)
            trace.error(sOnAddressBookReadDetailsCallbackDoesNotWorkedCorrect);
    }
}

void CtemicBthsApi::onAddressBookSearchSpeller(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookSearchSpeller);
    char *mode = 0;
    char *character = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookSearchSpellerGcfStructIsNull);
        if (GCFStruct_GetIdentifier(gcf, sSpellerMode, &mode) || GCFStruct_GetString(gcf, sCharacter, &character))
            trace.error(sOnAddressBookSearchSpellerNotAbleToGetValues);
        else {
            int action = bthsEnumValue(bthsSpellerModeNames, mode);
            int failed = callback->onAddressBookSearchSpeller(action, character, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnAddressBookSearchSpellerCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respAddressBookSearchSpeller(const char *name, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookSearchSpeller);
    GCFStruct *gcf = 0;
    if (!ref) {
        trace.error(sRespAddressBookSearchSpellerNoDataobjectWasGiven);
        return 0;
    }
    gcf = getGCFfromObj(ref);
    if (!gcf)
        trace.error(sRespAddressBookSearchSpellerDontGotAGcfStruct);
    else if (name && GCFStruct_AppendStringFV(gcf, sMatchedName, name))
        trace.error(sRespAddressBookSearchSpellerErrorAppendingData);
    else
        return sendResultResp(result, &gcf);
    freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::onAddressBookDeleteEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    CHBTrace trace(&traceOnAddressBookDeleteEntry);
    int *entryId = 0;
    int *hash = 0;
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookDeleteEntryGcfStructIsNull);
        if (GCFStruct_GetInteger(gcf, sEntryId, &entryId) || GCFStruct_GetInteger(gcf, sHash, &hash))
            trace.error(sOnAddressBookDeleteEntryNotAbleToGetValues);
        else if (callback->onAddressBookDeleteEntry(*entryId, *hash, new CtemicGcfRef(gcf)) != 1)
            trace.error(sOnAddressBookDeleteEntryCallbackDoesNotWorkedCorrect);
    }
}

int CtemicBthsApi::respAddressBookCreateEntry(int entry, int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookCreateEntry);
    GCFStruct *gcf = 0;
    if (!ref) {
        trace.error(sRespAddressBookCreateEntryNoDataobjectWasGiven);
        return 0;
    }
    gcf = getGCFfromObj(ref);
    if (gcf) {
        if (!GCFStruct_AppendIntFV(gcf, sEntryId, entry))
            return sendResultResp(result, &gcf);
        trace.error(sRespAddressBookCreateEntryNotAbleToAddEntryid);
    }
    if (gcf)
        freeGCF(&gcf);
    return 0;
}

void CtemicBthsApi::onAddressBookSetProfile(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    int *profile = 0;
    char *password = 0;
    CHBTrace trace(&traceOnAddressBookSetProfile);
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookSetProfileGcfStructIsNull);
        if (GCFStruct_GetInteger(gcf, sProfileId, &profile) || GCFStruct_GetString(gcf, sPasswd, &password))
            trace.error(sOnAddressBookSetProfileNotAbleToGetPidPwd);
        else {
            int failed = callback->onAddressBookSetProfile(*profile, password, new CtemicGcfRef(gcf)) ^ 1;
            if (failed)
                trace.error(sOnAddressBookSetProfileCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respAddressBookSetProfile(int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespAddressBookSetProfile);
    if (!ref) {
        trace.error(sOnAddressBookSetProfileNoDataobjectWasGiven);
        return 0;
    }
    gcf = getGCFfromObj(ref);
    if (gcf)
        return sendResultResp(result, &gcf);
    return 0;
}

void CtemicBthsApi::onAddressBookTrustProfile(BTHSAPI_CB_IF *callback, GCFStruct *gcf)
{
    char *mode = 0;
    CHBTrace trace(&traceOnAddressBookTrustProfile);
    if (callback) {
        if (!gcf)
            trace.error(sOnAddressBookTrustProfileGcfStructIsNull);
        if (GCFStruct_GetIdentifier(gcf, sTrustMode, &mode))
            trace.error(sOnAddressBookTrustProfileNotAbleToGetMode);
        else {
            int action = bthsEnumValue(bthsTrustModeNames, mode);
            if (callback->onAddressBookTrustProfile(action, new CtemicGcfRef(gcf)) != 1)
                trace.error(sOnAddressBookTrustProfileCallbackDoesNotWorkedCorrect);
        }
    }
}

int CtemicBthsApi::respAddressBookTrustProfile(int result, CtemicGcfRef *ref)
{
    GCFStruct *gcf = 0;
    CHBTrace trace(&traceRespAddressBookTrustProfile);
    if (!ref) {
        trace.error(sRespAddressBookTrustProfileNoDataobjectWasGiven);
        return 0;
    }
    gcf = getGCFfromObj(ref);
    if (gcf)
        return sendResultResp(result, &gcf);
    return 0;
}

int CtemicBthsApi::respAddressBookGetProfiles(int result, CtemicGcfRef *ref)
{
    CHBTrace trace(&traceRespAddressBookGetProfiles);
    GCFStruct *gcf = 0;
    if (!ref) {
        trace.error(sRespAddressBookProfileNoPDatatObkject);
        return 0;
    }
    gcf = getGCFfromObj(ref);
    if (gcf)
        return sendResultResp(result, &gcf);
    trace.error(sRespAddressBookProfileDontGotAGcfStruct);
    if (gcf)
        freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::eventAddressBookEntryId(int id, int crc)
{
    CHBTrace trace(&traceEventAddressBookEntryId);
    return respAddressBookView(id, crc, 0, sText, sText, 1, 0);
}

int CtemicBthsApi::eventAddressBookName(int id, int crc, int storage, const CHBString &firstName, const CHBString &lastName)
{
    CHBTrace trace(&traceEventAddressBookEntryId);
    return respAddressBookView(id, crc, storage, firstName, lastName, 1, 0);
}

int CtemicBthsApi::eventAddressBookOverview(int id, int storage, const CHBString &name)
{
    CHBTrace trace(&traceEventAddressBookEntryId);
    return respAddressBookView(id, storage, name, 1, 0);
}

int CtemicBthsApi::eventAddressBookEntry(int id, int crc, int storage, const CHBString &firstName, const CHBString &lastName,
                                         int count, const CBthsStringList &numbers, const CBthsIntList &types,
                                         const SCategoryLists &categories)
{
    CHBTrace trace(&traceEventAddressBookEntry);
    return respAddressBookReadDetails(id, crc, storage, firstName, lastName, count, numbers, types, categories, 1, 0);
}

int CtemicBthsApi::eventAddressBookChanged(int profile, int flag)
{
    CHBTrace trace(&traceEventAddressBookChanged);
    trace.info(sEventABChangedPidDFlagD, profile, flag);
    GCFStruct *gcf = createEvent(m_service.c_str(), sEventAbChanged);
    if (!gcf)
        trace.error(sEventABChangedDontGotAGcfStruct);
    else if (GCFStruct_AppendIntFV(gcf, sProfileId, profile) || GCFStruct_AppendIntFV(gcf, sFlag, flag))
        trace.error(sEventABChangedErrorAppendingData);
    else
        return sendGCF(&gcf);
    freeGCF(&gcf);
    return 0;
}

int CtemicBthsApi::reqAudio(int on, CtemicscpCallback *callback)
{
    CHBString command;
    int ok = 1;
    CHBTrace trace(&traceReqAudio);
    command = m_connection + sAudioRequired;
    GCFStruct *gcf = createGCFStruct(command.c_str());
    if (!gcf) {
        trace.error(sReqAudioDontGotAGcfStruct);
        ok = 0;
    } else if (GCFStruct_AppendIntFV(gcf, sSwitch, on)) {
        trace.error(sReqAudioErrorAppendingData);
        ok = 0;
    }
    if (ok && !Ctemicscpapi::send(gcf, callback)) {
        trace.error(sReqAudioErrorExecutingExecuteSSSCall);
        ok = 0;
    }
    if (GCFStruct_FreeGCFStruct(gcf)) {
        trace.error(sReqAudioNotAbleToFreeGcfStruct);
        ok = 0;
    }
    return ok;
}

void CtemicBthsApi::onRespAudio(BTHSAPI_CB_IF *callback, GCFStruct *gcf, int userData)
{
    CHBTrace trace(&traceOnRespAudio);
    if (!callback)
        trace.error(sOnRespAudioNoCallbackObject);
    else if (!gcf)
        trace.error(sOnRespAudioGcfStructIsNull);
    else
        callback->onRespAudio(getErrorCode(gcf), userData);
}

int CtemicBthsApi::reqVersion(CtemicscpCallback *callback)
{
    CHBString command;
    int ok = 1;
    CHBTrace trace(&traceReqVersion);
    command = m_connection + sSwdlGetVersion;
    GCFStruct *gcf = createGCFStruct(command.c_str());
    if (!gcf) {
        trace.error(sReqVersionDontGotAGcfStruct);
        ok = 0;
    } else if (!Ctemicscpapi::send(gcf, callback)) {
        trace.error(sReqVersionErrorExecutingExecuteSSSCall);
        ok = 0;
    }
    if (GCFStruct_FreeGCFStruct(gcf)) {
        trace.error(sReqVersionNotAbleToFreeGcfStruct);
        ok = 0;
    }
    return ok;
}
