/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: .text.FUN_08892888=0x08892888 _ZGVZN23CProfileManagerPresCtrl19getAccessRightsInfoEvE6getPin=0x09cffe1c _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN17CDeleteProfileJobC1EP23CProfileManagerPresCtrlRK15CProfileIntList=0x08894be8 _ZN19CMoveHomeProfileJobC1EP23CProfileManagerPresCtrlRKjRKiS5_=0x08890bc8 _ZN21CSetMaximumEntriesJobC1EP23CProfileManagerPresCtrlRKjS2_S2_=0x08890c50 _ZN21CSetMaximumEntriesJobC1EP23CProfileManagerPresCtrlRKjS3_S3_=0x08890c50 _ZN23CSelectActiveProfileJobC1EP23CProfileManagerPresCtrlRKj=0x08890a30 _ZN23CSetMaximumCacheSizeJobC1EP23CProfileManagerPresCtrlRKj=0x08890c90 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZN23CProfileManagerPresCtrl19getAccessRightsInfoEvE6getPin=0x09cffe34 _Znwj=0x0807e738 __tcf_0=0x08892888 atexit=0x0804bfac */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceRequestSelectActiveProfile __asm__("d_09cffdfc");
extern const CHBTraceInfo traceProcessSavePIN __asm__("d_09cffc34");
extern const CHBTraceInfo traceProcessSetProfileName __asm__("d_09cffc28");
extern const CHBTraceInfo traceFinalizeProfileSizeResult __asm__("d_09cffa9c");
extern const CHBTraceInfo traceFinalizeProfileIdentResult __asm__("d_09cffb20");
extern const CHBTraceInfo traceRequestSetMaximumEntries __asm__("d_09cffd24");
extern const CHBTraceInfo traceProcessSetMaximumEntries __asm__("d_09cffa90");
extern const CHBTraceInfo traceRequestSetMaximumCacheSize __asm__("d_09cffbec");
extern const CHBTraceInfo traceRequestMoveHomeProfile __asm__("d_09cffcd0");
extern const CHBTraceInfo traceAfterHomeProfileMoved __asm__("d_09cffcc4");
extern const CHBTraceInfo traceRequestDeleteProfile __asm__("d_09cffd54");
extern const CHBTraceInfo traceGetAccessRightsInfo __asm__("d_09cffd18");
extern const char s_0968a958[];
extern const char s_0968aa50[];
extern const char s_0968aad8[];
extern const char s_0968a480[];
extern const char s_0968ab30[];
extern const char s_0968ab60[];
extern const char s_0968ab70[];
extern const char s_0968a6c0[];
extern const char s_0968a6c4[];
extern const char s_0968abc4[];
extern const char s_0968abd4[];
extern const char s_0968abfc[];
extern const char s_0968ac54[];
extern const char s_0968ac80[];
extern const char s_0968acac[];
extern const char s_0968acdc[];
extern const char s_0968af90[];
extern const char s_0968af88[];
extern const char s_0968af8c[];
extern const char s_0968a854[];
extern const char s_0968b27c[];
extern const char s_0968b358[];
extern const char s_0968b360[];

CHBString &describe(const CProfileSizeList &sizes, CHBString &text) __asm__("FUN_0907a428");

void describe(const CProfileIntList &profiles, CHBString &text) __asm__("FUN_0887da50");

CHBString &describe(const CProfileInfoList &infos, CHBString &text) __asm__("FUN_0907a4b8");

extern const CProfileManagerPresCtrl::Callback profileNameSetCallback __asm__("d_0968aad0");
extern const CProfileManagerPresCtrl::Callback finishProfileNameSetCallback __asm__("d_0968aafc");
extern const CProfileManagerPresCtrl::Callback afterProfilesDeletedCallback __asm__("d_0968b0c8");
extern const CProfileManagerPresCtrl::Callback finishProfilesDeletedCallback __asm__("d_0968b0d0");

class CSelectActiveProfileJob : public CProfileManagerJob {
public:
    CSelectActiveProfileJob(CProfileManagerPresCtrl *presCtrl, const unsigned &profile);

private:
    int m_4[3];
};

class CSetMaximumEntriesJob : public CProfileManagerJob {
public:
    CSetMaximumEntriesJob(CProfileManagerPresCtrl *presCtrl, const unsigned &localEntries, const unsigned &phoneEntries, const unsigned &topDestEntries);

private:
    int m_4[5];
};

class CSetMaximumCacheSizeJob : public CProfileManagerJob {
public:
    CSetMaximumCacheSizeJob(CProfileManagerPresCtrl *presCtrl, const unsigned &size);

private:
    int m_4[3];
};

class CMoveHomeProfileJob : public CProfileManagerJob {
public:
    CMoveHomeProfileJob(CProfileManagerPresCtrl *presCtrl, const unsigned &profile, const int &copy, const int &remove);

private:
    int m_4[5];
};

class CDeleteProfileJob : public CProfileManagerJob {
public:
    CDeleteProfileJob(CProfileManagerPresCtrl *presCtrl, const CProfileIntList &profiles);

private:
    int m_4[6];
};

void CProfileManagerPresCtrl::requestSelectActiveProfile(const unsigned &profile)
{
    CHBTrace trace(&traceRequestSelectActiveProfile);
    trace.info(s_0968a958, profile);
    m_jobs.add(new CSelectActiveProfileJob(this, profile));
}

void CProfileManagerPresCtrl::processSelectActiveProfile(const unsigned &profile)
{
    m_previousProfileId = m_profileId;
    if (profile == 0) {
        if (activeProfile() == 0 && connected() != 0)
            m_profileId = 2;
        else
            m_profileId = 1;
    } else {
        m_profileId = toProfileId(profile);
    }
    m_handler->cmdSetView(m_profileId, 3);
}

void CProfileManagerPresCtrl::processSavePIN()
{
    CHBTrace trace(&traceProcessSavePIN);
    if (activeProfile() == homeProfile()) {
        finalizeSavePin(2);
        trace.error(s_0968aa50);
    } else {
        unsigned active = toProfileId(activeProfile());
        unsigned home = toProfileId(homeProfile());
        m_handler->cmdSavePin(active, home);
    }
}

void CProfileManagerPresCtrl::processSetProfileName(const CHBString &name)
{
    CHBTrace trace(&traceProcessSetProfileName);
    unsigned profileId = toProfileId(activeProfile());
    if (profileId != 1 && profileId != 2) {
        m_afterSetName = profileNameSetCallback;
        m_handler->cmdSetName(profileId, name);
    } else {
        finalizeSetProfileNameResult(2);
        trace.error(s_0968aad8);
    }
}

void CProfileManagerPresCtrl::afterProfileNameSet()
{
    tidyOutStorages(finishProfileNameSetCallback);
}

void CProfileManagerPresCtrl::requestAllProfiles(Callback next)
{
    if (m_afterAllProfiles)
        assertionFailed(1257, s_0968a480);
    m_afterAllProfiles = next;
    m_profilesView = m_dms->createView(this, s_0968ab30, 0, -1, 0, 0, 0, -1);
}

void CProfileManagerPresCtrl::requestProfileSize()
{
    m_profileSizeView = m_dms->createView(this, s_0968ab60, 0, -1, 0, 0, 0, -1);
}

void CProfileManagerPresCtrl::finalizeProfileSizeResult(const int &result, const CProfileSizeList &sizes)
{
    CHBTrace trace(&traceFinalizeProfileSizeResult);
    CHBString text;
    describe(sizes, text);
    if (trace.isEnabled(64))
        trace.debug(s_0968ab70, result == 0 ? s_0968a6c0 : s_0968a6c4,
                    text.c_str());
    profileSizeResult(result, sizes);
    m_jobs.finish();
}

void CProfileManagerPresCtrl::requestProfileIdent()
{
    m_profileIdentView = m_dms->createView(this, s_0968abc4, 0, -1, 0, 0, 0, -1);
}

void CProfileManagerPresCtrl::finalizeProfileIdentResult(const int &result, const CProfileIdentList &idents)
{
    CHBTrace trace(&traceFinalizeProfileIdentResult);
    trace.info(s_0968abd4, result == 0 ? s_0968a6c0 : s_0968a6c4);
    profileIdentResult(result, m_idents);
    m_jobs.finish();
}

void CProfileManagerPresCtrl::requestSetMaximumEntries(const unsigned &localEntries, const unsigned &phoneEntries,
                                                       const unsigned &topDestEntries)
{
    CHBTrace trace(&traceRequestSetMaximumEntries);
    trace.info(s_0968abfc,
               localEntries, phoneEntries, topDestEntries);
    m_jobs.add(new CSetMaximumEntriesJob(this, localEntries, phoneEntries, topDestEntries));
}

void CProfileManagerPresCtrl::processSetMaximumEntries(const unsigned &localEntries, const unsigned &phoneEntries,
                                                       const unsigned &topDestEntries)
{
    CHBTrace trace(&traceProcessSetMaximumEntries);
    trace.info(s_0968ac54, localEntries);
    setMaximumLocalEntries(localEntries);
    trace.info(s_0968ac80, phoneEntries);
    setMaximumPhoneEntries(phoneEntries);
    trace.info(s_0968acac, topDestEntries);
    setMaximumTopDestEntries(topDestEntries);
    finalizeSetMaximumEntries();
}

void CProfileManagerPresCtrl::requestSetMaximumCacheSize(const unsigned &size)
{
    CHBTrace trace(&traceRequestSetMaximumCacheSize);
    trace.info(s_0968acdc, size);
    m_jobs.add(new CSetMaximumCacheSizeJob(this, size));
}

void CProfileManagerPresCtrl::requestMoveHomeProfile(const unsigned &profile, const int &copy, const int &remove)
{
    CHBTrace trace(&traceRequestMoveHomeProfile);
    trace.info(s_0968af90, profile, copy ? s_0968af88 : s_0968af8c,
               remove ? s_0968af88 : s_0968af8c);
    m_jobs.add(new CMoveHomeProfileJob(this, profile, copy, remove));
}

void CProfileManagerPresCtrl::afterHomeProfileMoved()
{
    CHBTrace trace(&traceAfterHomeProfileMoved);
    unsigned number = toProfileNumber(m_profileId);
    trace.info(s_0968a854, number);
    setHomeProfile(number);
    m_handler->cmdSetView(m_profileId, 5);
}

void CProfileManagerPresCtrl::processMoveHomeProfile(const unsigned &profile, const int &copy, const int &remove)
{
    if (profile == activeProfile()) {
        finalizeMoveHomeProfile(2);
    } else {
        m_previousProfileId = m_profileId;
        m_profileId = toProfileId(profile);
        m_handler->cmdMoveHomeProfile(toProfileId(activeProfile()), m_profileId, copy, remove);
    }
}

void CProfileManagerPresCtrl::afterProfileDeleted()
{
    requestAllProfiles(afterProfilesDeletedCallback);
}

void CProfileManagerPresCtrl::afterProfilesDeleted()
{
    tidyOutStorages(finishProfilesDeletedCallback);
}

void CProfileManagerPresCtrl::requestDeleteProfile(const CProfileIntList &profiles)
{
    CHBTrace trace(&traceRequestDeleteProfile);
    CHBString text;
    describe(profiles, text);
    if (trace.isEnabled(64))
        trace.debug(s_0968b27c, text.c_str());
    m_jobs.add(new CDeleteProfileJob(this, profiles));
}

void CProfileManagerPresCtrl::deleteOpenProfile()
{
    m_profilesToDelete.clear();
    m_handler->cmdDeleteProfile(&m_profilesToDelete, activeProfile());
}

void CProfileManagerPresCtrl::getAccessRightsInfo()
{
    CHBTrace trace(&traceGetAccessRightsInfo);
    static const CHBString getPin(s_0968b358);
    if (m_pinIndex == 0) {
        CHBString text;
        describe(m_profileInfos, text);
        if (trace.isEnabled(64))
            trace.debug(s_0968b360, text.c_str());
        setProfileInfo(m_profileInfos);
        if (m_afterAllProfiles) {
        typedef void (*Function)(void *);
        CMemberCall next = memberCall(m_afterAllProfiles);
        m_afterAllProfiles = 0;
        Function function = (next.m_function & 1)
            ? *(Function *)(*(int *)((char *)this + next.m_offset) + next.m_function - 1)
            : (Function)next.m_function;
        function((char *)this + next.m_offset);
    }
    } else {
        m_pinIndex--;
        CHBVariant argument;
        argument = toProfileId(m_profileInfos[m_pinIndex].m_number);
        m_pinView = m_dms->createView(this, getPin, 0, -1, 0, 0, &argument, -1);
    }
}
