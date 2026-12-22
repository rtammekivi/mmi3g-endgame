/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavVersionInfoC1Ev=0x08709140 _ZN15CNavVersionInfoD1Ev=0x0870917c _ZN16CNavDatabaseInfoC1ERK12CInstalledDB=0x085895dc _ZN16CNavDatabaseInfoD1Ev=0x0856f88c */
#include "CPNavUpdateCtrl.h"

struct CFileStatus {
    int m_0[18];
};

int accessFile(const char *path, int mode) __asm__("FUN_0804c620");
int fileStatus(const char *path, CFileStatus &status) __asm__("FUN_0804c55c");
int openFile(const char *path, const char *mode) __asm__("FUN_0804b778");
int closeFile(int file) __asm__("FUN_0804b98c");
int removeFile(const char *path) __asm__("FUN_0804b1e4");
int createLink(const char *path, const char *link) __asm__("FUN_0804b708");
int *errorNumber() __asm__("FUN_0804acc0");
CHBString operator+(const CHBString &a, const CHBString &b) __asm__("FUN_0806a180");

struct CNavDatabaseInfo {
    CNavDatabaseInfo(const CInstalledDB &installed);
    ~CNavDatabaseInfo();

    int m_0[2];
    int m_versions[2];
    int m_names[3];
};

void setDatabaseInfo(const int *names, const int *versions, int a, int b) __asm__("FUN_09028bec");

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const CHBString mediaRule __asm__("d_09ce0bf0");
extern const CHBString speechDirectory __asm__("d_09ce0c24");
extern const CHBString speechLink __asm__("d_09ce0c2c");
extern const CHBString databaseLink __asm__("d_09ce0c44");
extern const char sMount[] __asm__("s_0956f90c");
extern const char sSPkgdbSPkg[] __asm__("s_09570034");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileSearchForSAtS[] __asm__("s_09570044");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileAccessSSuccess[] __asm__("s_09570090");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileAccessSFailedERRNOD[] __asm__("s_095700dc");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileStatSReturns0ERRNOD[] __asm__("s_09570130");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileStatSReturns1ErrnoD[] __asm__("s_09570188");
extern const char sR[] __asm__("d_095701e0");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileFopenSFails[] __asm__("s_095701e4");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileFopenSSucceeded[] __asm__("s_0957022c");
extern const char sCPNavUpdateCtrlOnAllmediaUpdateEmptyAllmediaValue[] __asm__("s_09570bdc");
extern const char sCPNavUpdateCtrlOnAllmediaUpdateDNewMediumDetectedRuleSPath[] __asm__("s_09570c14");
extern const char sCPNavUpdateCtrlOnAllmediaUpdateCallHandleMediaChange[] __asm__("s_09570c6c");
extern const char sCPNavUpdateCtrlOnAllmediaUpdateNothingToDo[] __asm__("s_09570ca8");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathFileSFound[] __asm__("s_09570cd8");
extern const char sUnmount[] __asm__("s_09570d10");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForDBFailedErrnoD[] __asm__("s_09570d18");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForDBSucceeded[] __asm__("s_09570d68");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForDBFailedErrnoD[] __asm__("s_09570db4");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForDBSucceeded[] __asm__("s_09570e04");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForSDSFailedErrnoD[] __asm__("s_09570e50");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForSDSSucceeded[] __asm__("s_09570ea4");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForSDSFailedErrnoD[] __asm__("s_09570ef0");
extern const char sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForSDSSucceeded[] __asm__("s_09570f44");
extern const char sCPNavUpdateCtrlVersionInfoHasBeenUpdatedSendVersionToHMIS[] __asm__("s_09571f20");
extern const char sCPNavUpdateCtrlVersionInfoHasBeenUpdatedInstalledVersionS[] __asm__("s_09571f64");
extern const char sCfDontUseDynamicContent1[] __asm__("s_09571fa4");
extern const char sCPNavUpdateCtrlVersionInfoHasBeenUpdatedCallHandleMediaChange[] __asm__("s_09571fc4");
extern const char sCPNavUpdateCtrlVersionInfoHasBeenUpdatedCallToHandleMediaChangeIsSuppressed[] __asm__("s_09572008");
extern const char sCfDontUseDynamicContent0[] __asm__("s_0957205c");
extern const char sCPNavUpdateCtrlVersionInfoHasBeenUpdatedSetInformationInIRCSS[] __asm__("s_0957207c");

void CPNavUpdateCtrl::checkAccessToFile(const CHBString &name, const CNavStringList &paths, int &index)
{
    CHBTrace trace(&traceWorker);
    index = -1;
    if (name.length() == 0)
        return;
    for (int i = 0; i < paths.count(); i++) {
        CHBString file;
        file.format(sSPkgdbSPkg, paths.at(i).c_str(), name.c_str());
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileSearchForSAtS, name.c_str(), paths.at(i).c_str());
        int isFound = accessFile(file.c_str(), 0) != -1;
        if (isFound) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileAccessSSuccess, file.c_str());
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileAccessSFailedERRNOD, file.c_str(), *errorNumber());
            CFileStatus status;
            if (fileStatus(file.c_str(), status) != -1) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileStatSReturns0ERRNOD, file.c_str(), *errorNumber());
                isFound = 1;
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileStatSReturns1ErrnoD, file.c_str(), *errorNumber());
            }
        }
        if (!isFound) {
            int stream = openFile(file.c_str(), sR);
            if (stream == 0) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileFopenSFails, file.c_str());
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCheckAccessToFileFopenSSucceeded, file.c_str());
                closeFile(stream);
                isFound = 1;
            }
        }
        if (isFound) {
            index = i;
            return;
        }
    }
}

void CPNavUpdateCtrl::updateAllMedia(const CMediaList &media, const int &status)
{
    CHBTrace trace(&traceUpdate);
    if (status != 2)
        return;
    m_allMedia = media;
    CNavStringList paths;
    if (media.count() == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnAllmediaUpdateEmptyAllmediaValue);
    }
    int i;
    for (i = 0; i < media.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnAllmediaUpdateDNewMediumDetectedRuleSPath, i, media.at(i).m_rule.c_str(), media.at(i).m_path.c_str(), media.at(i).m_device.c_str());
        if (media.at(i).m_rule == mediaRule) {
            CHBString path(media.at(i).m_path);
            if (path.length() != 0 && path.at(path.length() - 1) == '/')
                m_checker.removeLastPathElement(path);
            paths.append(path);
        }
    }
    CNavStringList &found = paths;
    int isChanged = 0;
    if (paths.count() != m_mediaPaths.count()) {
        isChanged = 1;
    } else {
        for (i = 0; i < paths.count(); i++) {
            if (found.at(i) != m_mediaPaths.at(i)) {
                isChanged = 1;
                break;
            }
        }
    }
    if (isChanged || m_isMediaPresent == 0) {
        m_isMediaPresent = 1;
        m_mediaPaths = paths;
        m_ejectTimer.start(2500, 1);
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnAllmediaUpdateCallHandleMediaChange);
        handleMediaChange();
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnAllmediaUpdateNothingToDo);
    }
}

void CPNavUpdateCtrl::changeInstalledPath(const CHBString &path)
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathFileSFound, path.c_str());
    startWorkerThread(3, CHBString(sUnmount), CNavStringList());
    CHBString speechPath;
    speechPath = path + speechDirectory;
    if (removeFile(databaseLink.c_str()) != 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForDBFailedErrnoD, *errorNumber());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForDBSucceeded);
    }
    if (createLink(path.c_str(), databaseLink.c_str()) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForDBFailedErrnoD, *errorNumber());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForDBSucceeded);
    }
    if (removeFile(speechLink.c_str()) != 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForSDSFailedErrnoD, *errorNumber());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathDeleteSymlinkForSDSSucceeded);
    }
    if (createLink(speechPath.c_str(), speechLink.c_str()) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForSDSFailedErrnoD, *errorNumber());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlInstallSameDbAtNewPathCreateSymlinkForSDSSucceeded);
    }
    startWorkerThread(3, CHBString(sMount), CNavStringList());
}

void CPNavUpdateCtrl::reportInstalledDB()
{
    CHBTrace trace(&traceWorker);
    const CInstalledDB &installed = m_checker.installedDB();
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlVersionInfoHasBeenUpdatedSendVersionToHMIS, installed.m_description.c_str());
    CNavVersionInfo info;
    CHBString version(installed.m_description);
    int length = version.length();
    if (version.at(0) == 34) {
        version = version.mid(--length);
    }
    if (length != 0) {
        if (version.at(length - 1) == 34)
            version = version.left(length - 1);
    }
    info.m_version = version;
    m_listener->setVersionInfo(info);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlVersionInfoHasBeenUpdatedInstalledVersionS, m_checker.installedDB().m_name.c_str());
    if (!m_isVersionKnown) {
        m_isVersionKnown = 1;
        if (m_model == 0) {
            setOption(CHBString(sCfDontUseDynamicContent1), 5);
            if (!m_lowVoltageTimer.isRunning()) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlVersionInfoHasBeenUpdatedCallHandleMediaChange);
                handleMediaChange();
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlVersionInfoHasBeenUpdatedCallToHandleMediaChangeIsSuppressed);
            }
        } else {
            setOption(CHBString(sCfDontUseDynamicContent0), 5);
        }
        updateStateOfOperation();
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlVersionInfoHasBeenUpdatedSetInformationInIRCSS, installed.m_path.c_str(), installed.m_description.c_str());
    CNavDatabaseInfo database(installed);
    setDatabaseInfo(database.m_names, database.m_versions, 0, 0);
}
