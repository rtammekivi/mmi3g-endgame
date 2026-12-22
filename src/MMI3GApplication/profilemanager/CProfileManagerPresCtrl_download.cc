/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: .text.FUN_0889193c=0x0889193c _ZGVZN23CProfileManagerPresCtrl20meStorageViewChangedEvE14findSimStorage=0x09cffe24 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN20CDownloadFinishedJobC1EP23CProfileManagerPresCtrlRKiS2_=0x08890b6c _ZN20CDownloadFinishedJobC1EP23CProfileManagerPresCtrlRKiS3_=0x08890b6c _ZN21CDownloadToProfileJobC1EP23CProfileManagerPresCtrlRKj=0x088909dc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZZN23CProfileManagerPresCtrl20meStorageViewChangedEvE14findSimStorage=0x09cffe2c _Znwj=0x0807e738 __tcf_0=0x0889193c atexit=0x0804bfac */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceInformationDownloadedEntries __asm__("d_09cffc70");
extern const CHBTraceInfo traceRequestDownloadToProfile __asm__("d_09cffe08");
extern const CHBTraceInfo traceProcessDownloadToProfile __asm__("d_09cffc1c");
extern const CHBTraceInfo traceMeStorageViewChanged __asm__("d_09cffd90");
extern const CHBTraceInfo traceResponseDownload __asm__("d_09cffd30");
extern const CHBTraceInfo traceRequestDownloadFinished __asm__("d_09cffda8");
extern const CHBTraceInfo traceOtherProfilePhoneEntryCountViewChanged __asm__("d_09cffbc8");
extern const CHBTraceInfo traceDeleteNextDownloadDevicePid __asm__("d_09cffbe0");
extern const char s_0968a5d4[];
extern const char s_0968a694[];
extern const char s_0968a6fc[];
extern const char s_0968a724[];
extern const char s_0968a734[];
extern const char s_0968a740[];
extern const char s_0968a768[];
extern const char s_0968a8ac[];
extern const char s_0968a8d4[];
extern const char s_0968ade8[];
extern const char s_0968ae28[];
extern const char s_0968ae3c[];
extern const char s_0968ae54[];
extern const char s_0968ae74[];
extern const char s_0968af1c[];
extern const char s_0968b3b8[];
extern const char s_0968b400[];

int readColumn(CHBDmsSqlView *view, const CHBString &column, CProfileIntList &values) __asm__("FUN_0887f664");

extern const CHBString emptyString __asm__("d_09a6b4c0");

extern const CProfileManagerPresCtrl::HashcodeCallback simHashcodeReceivedCallback __asm__("d_0968ae34");
extern const CProfileManagerPresCtrl::Callback finishStartupCallback __asm__("d_0968b40c");

class CDownloadToProfileJob : public CProfileManagerJob {
public:
    CDownloadToProfileJob(CProfileManagerPresCtrl *presCtrl, const unsigned &profile);

private:
    int m_4[3];
};

class CDownloadFinishedJob : public CProfileManagerJob {
public:
    CDownloadFinishedJob(CProfileManagerPresCtrl *presCtrl, const int &meDevicePid, const int &simDevicePid);

private:
    int m_4[4];
};

void CProfileManagerPresCtrl::informationDownloadedEntries(unsigned count)
{
    CHBTrace trace(&traceInformationDownloadedEntries);
    trace.info(s_0968a5d4, count);
    setDownloadCount(count < maximumPhoneEntries() ? count : maximumPhoneEntries());
}

void CProfileManagerPresCtrl::requestDownloadToProfile(const unsigned &profile)
{
    CHBTrace trace(&traceRequestDownloadToProfile);
    trace.info(s_0968a694, profile);
    m_jobs.add(new CDownloadToProfileJob(this, profile));
}

void CProfileManagerPresCtrl::processDownloadToProfile(const unsigned &profile)
{
    CHBTrace trace(&traceProcessDownloadToProfile);
    if (connected() == 0) {
        trace.error(s_0968a6fc);
        finalizeDownloadToProfileResult(1, -1);
        return;
    }
    m_previousProfileId = m_profileId;
    m_downloadToProfile = 1;
    m_profileId = toProfileId(profile);
    m_previousName = m_name;
    if (profile == 0)
        m_locStorageId = 1;
    else
        m_locStorageId = 0;
    CHBVariant argument;
    argument = m_meIdent;
    m_meStorageView = m_dms->createView(this, s_0968a724, 0, -1, 0, 0, &argument, -1);
}

void CProfileManagerPresCtrl::meStorageViewChanged()
{
    CHBTrace trace(&traceMeStorageViewChanged);
    m_oldMeStorageId = columnNumber(m_meStorageView, s_0968a734);
    m_meStorageView->release();
    m_meStorageView = 0;
    if (m_oldMeStorageId != 0 && trace.isEnabled(64))
        trace.debug(s_0968a740, m_meIdent.c_str());
    static const CHBString findSimStorage(s_0968a768);
    CHBVariant argument;
    argument = m_simIdent;
    m_simStorageView = m_dms->createView(this, findSimStorage, 0, -1, 0, 0, &argument, -1);
}

void CProfileManagerPresCtrl::responseDownload(const int &result)
{
    CHBTrace trace(&traceResponseDownload);
    if (result == 0)
        trace.info(s_0968a8ac);
    else
        trace.error(s_0968a8d4, result);
}

void CProfileManagerPresCtrl::requestDownloadFinished(const int &meDevicePid, const int &simDevicePid)
{
    CHBTrace trace(&traceRequestDownloadFinished);
    trace.info(s_0968ade8, meDevicePid, simDevicePid);
    m_jobs.add(new CDownloadFinishedJob(this, meDevicePid, simDevicePid));
}

void CProfileManagerPresCtrl::requestDeviceHashcode(int devicePid)
{
    if (devicePid == 0) {
        typedef void (*Function)(void *, const CHBString &);
        Function function = (memberCall(m_afterHashcode).m_function & 1)
            ? *(Function *)(*(int *)((char *)this + memberCall(m_afterHashcode).m_offset) + memberCall(m_afterHashcode).m_function - 1)
            : (Function)memberCall(m_afterHashcode).m_function;
        function((char *)this + memberCall(m_afterHashcode).m_offset, emptyString);
    } else {
        getValueByName(devicePid, s_0968ae28);
    }
}

void CProfileManagerPresCtrl::meHashcodeReceived(const CHBString &hashcode)
{
    m_meHashcode = hashcode;
    m_afterHashcode = simHashcodeReceivedCallback;
    requestDeviceHashcode(m_simDevicePid);
}

void CProfileManagerPresCtrl::otherProfilePhoneEntryCountViewChanged()
{
    CHBTrace trace(&traceOtherProfilePhoneEntryCountViewChanged);
    CHBSqlRow row;
    unsigned count = 0;
    if (m_phoneEntryCountView->status() == 1) {
        m_phoneEntryCountView->fetchRow(0, &row);
        count = row.value(0).toUInt();
    } else {
        trace.error(s_0968ae3c);
    }
    unsigned limit = maximumCacheSize() - count;
    trace.info(s_0968ae54, limit);
    limit = limit < maximumPhoneEntries() ? limit : maximumPhoneEntries();
    trace.info(s_0968ae74, limit);
    m_handler->cmdInsertPhoneData(toProfileId(activeProfile()), m_meStorageId, m_simStorageId, limit, m_meHashcode,
                                  m_simHashcode);
}

void CProfileManagerPresCtrl::updateProfileStorages()
{
    m_handler->cmdUpdateProfile(m_meStorageId, m_meDevicePid != 0 ? m_oldMeStorageId : 0, m_simStorageId,
                                m_simDevicePid != 0 ? m_oldSimStorageId : 0);
}

void CProfileManagerPresCtrl::processDownloadFinished(const int &meDevicePid, const int &simDevicePid)
{
    m_meDevicePid = meDevicePid;
    m_simDevicePid = simDevicePid;
    if (m_meDevicePid == 0 && m_simDevicePid == 0) {
        m_newDataLoaded = 0;
        downloadFinished5();
    } else {
        m_hashcodeView = m_dms->createView(this, s_0968af1c, 0, -1, 0, 0, 0, -1);
    }
}

void CProfileManagerPresCtrl::deleteNextDownloadDevicePid()
{
    CHBTrace trace(&traceDeleteNextDownloadDevicePid);
    if (m_devicePids.count() > 0) {
        int pid = m_devicePids[0];
        m_devicePids.removeAt(0, 0);
        trace.info(s_0968b3b8, pid);
        deleteDevice(pid);
    } else {
        typedef void (*Function)(void *);
        Function function = (memberCall(m_afterDevicePidsDeleted).m_function & 1)
            ? *(Function *)(*(int *)((char *)this + memberCall(m_afterDevicePidsDeleted).m_offset) + memberCall(m_afterDevicePidsDeleted).m_function - 1)
            : (Function)memberCall(m_afterDevicePidsDeleted).m_function;
        function((char *)this + memberCall(m_afterDevicePidsDeleted).m_offset);
    }
}

void CProfileManagerPresCtrl::devicePidsViewChanged()
{
    readColumn(m_devicePidsView, s_0968b400, m_devicePids);
    m_afterDevicePidsDeleted = finishStartupCallback;
    deleteNextDownloadDevicePid();
}
