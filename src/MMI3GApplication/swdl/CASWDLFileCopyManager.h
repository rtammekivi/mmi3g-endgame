#ifndef CASWDLFILECOPYMANAGER_H
#define CASWDLFILECOPYMANAGER_H

#pragma interface

#include "CASWDLFileCopy.h"
#include "CASWDLFileCopyInfo.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSPHddMgrIntClientBase.h"
#include "CSPSwdlConfigClientBase.h"
#include "CSwdlDataTarget.h"
#include "CSwdlTimerHandler.h"

int isRemountStarted(CSPHddMgrIntClientBase *client, const int &mode, const CHBString &path, int flags) __asm__("FUN_08640ea8");
int indexOf(const CHBList<CHBString> &list, const CHBString &value) __asm__("FUN_080af8b8");
void hbSleep(int ms) __asm__("FUN_08080784");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");

enum { CSwdlNoThread = 0x7fff };

class CSwdlSemaphore {
public:
    CSwdlSemaphore(int count, int shared);
    ~CSwdlSemaphore();

private:
    int m_0;
    int m_4;
};

enum CASWDLCheckResult {
    CASWDLNotActivated = 1,
    CASWDLUpgrade,
    CASWDLNoUpdate,
    CASWDLDowngrade,
    CASWDLIncompatible,
    CASWDLCheckError,
    CASWDLCorrupted,
    CASWDLIgnored
};

extern const char sNoText[] __asm__("s_095b0a00");

struct CASWDLDeviceVersions {
    CASWDLDeviceVersions(const CHBString &device = CHBString(sNoText), const CHBString &m4 = CHBString(sNoText),
                         const CHBString &m8 = CHBString(sNoText), const CHBString &mc = CHBString(sNoText),
                         const CHBString &modules = CHBString(sNoText), const CHBString &m14 = CHBString(sNoText),
                         const CHBString &m18 = CHBString(sNoText), int m1c = -1, int m20 = -1);
    ~CASWDLDeviceVersions();
    CASWDLDeviceVersions &operator=(const CASWDLDeviceVersions &other) __asm__("FUN_0861554c");

    CHBString m_device;
    CHBString m_4;
    CHBString m_8;
    CHBString m_c;
    CHBString m_modules;
    CHBString m_14;
    CHBString m_18;
    int m_1c;
    int m_20;
};

template <> CHBList<CASWDLDeviceVersions>::CHBList();
template <> CASWDLDeviceVersions &CHBList<CASWDLDeviceVersions>::operator[](int i);
template <> void CHBList<CASWDLDeviceVersions>::append(const CASWDLDeviceVersions &value);
template <> CHBList<CASWDLDeviceVersions>::~CHBList();
template <> const int &CHBList<int>::operator[](int i) const;
template <> CHBList<CHBList<CHBString> >::CHBList();
template <> CHBList<CHBString> &CHBList<CHBList<CHBString> >::operator[](int i);
template <> void CHBList<CHBList<CHBString> >::clear();
template <> void CHBList<CHBList<CHBString> >::append(const CHBList<CHBString> &value);
template <> CHBList<CHBList<CHBString> >::~CHBList();
template <> const CASWDLCheckResult &CHBList<CASWDLCheckResult>::operator[](int i) const;
template <> CHBList<CHBList<CASWDLCheckResult> >::CHBList();
template <> CHBList<CASWDLCheckResult> &CHBList<CHBList<CASWDLCheckResult> >::operator[](int i);
template <> void CHBList<CHBList<CASWDLCheckResult> >::clear();
template <> void CHBList<CHBList<CASWDLCheckResult> >::append(const CHBList<CASWDLCheckResult> &value);
template <> CHBList<CHBList<CASWDLCheckResult> >::~CHBList();

class CHBEvent;

class CSwdlEventHandler {
public:
    CSwdlEventHandler();
    virtual ~CSwdlEventHandler();
    virtual void onEvent(CHBEvent *event) = 0;
    void subscribe() __asm__("FUN_0861ca98");
    void unsubscribe() __asm__("FUN_0861cad0");

private:
    int m_4[3];
};

class CASWDLFileCopyManager : public CSwdlEventHandler,
                              public CSwdlTimerHandler,
                              public CSPSwdlConfigClientBase,
                              public CSPHddMgrIntClientBase {
public:
    CASWDLFileCopyManager();
    virtual ~CASWDLFileCopyManager();
    virtual void onEvent(CHBEvent *event) __asm__("FUN_086495bc");
    virtual int vf7() __asm__("FUN_0864388c");
    virtual int vf8() __asm__("FUN_08643864");
    virtual void responseRemountPartition(const int &partition, int mode, const int &failed) __asm__("FUN_086476dc");
    virtual int vf9() __asm__("FUN_08645034");
    virtual void onTimer(int timer) __asm__("FUN_086475f4");

    const CASWDLFileCopyInfoVector *infos() const { return m_infos; }
    void setCurrentDevice(const CHBString &device) __asm__("FUN_08640f80");
    void setImportedLanguages(const CHBList<CHBString> &languages) __asm__("FUN_0864383c");
    CSwdlString finalizeTarget(const CSwdlString &path) __asm__("FUN_08640f98");
    unsigned installedVersion(const CHBString &path, int isDirectory, const CHBString &device) __asm__("FUN_0864103c");
    bool isInMetaInfo(const CASWDLFileCopyInfo &info) __asm__("FUN_086415f4");
    CSwdlString versionedTarget(const CASWDLFileCopyInfo &info) __asm__("FUN_08641788");
    void removeTrailingSlash(CSwdlString &path) __asm__("FUN_0864185c");
    CHBString installedVariant(const CHBString &path, const CHBString &variant) __asm__("FUN_086418d8");
    CSwdlString numberedSection(const CSwdlString &section, int number) __asm__("FUN_08641b44");
    int newestLicensedSection(const CSwdlString &section) __asm__("FUN_08641c20");
    void stopThreads() __asm__("FUN_08641dd0");
    CSwdlString deviceSection(const CASWDLFileCopyInfo &info) __asm__("FUN_08641e6c");
    CSwdlString indexedKey(const CSwdlString &key, unsigned char index) __asm__("FUN_08641efc");
    CHBString selectionKey(const CASWDLFileCopyInfo &info) __asm__("FUN_08641f34");
    bool isSelected(const CASWDLFileCopyInfo &info) __asm__("FUN_08641f74");
    int isUpdateForced(const CASWDLFileCopyInfo &info) __asm__("FUN_08641fb8");
    int isDowngradeMode(const CASWDLFileCopyInfo &info) __asm__("FUN_086424c8");
    bool isUpdateOnly(const CASWDLFileCopyInfo &info) __asm__("FUN_08642694");
    int isHardwareSupported(const CASWDLFileCopyInfo &info) __asm__("FUN_08642794");
    bool isUpdate(const CASWDLFileCopyInfo &info) __asm__("FUN_086427e0");
    void postSpeechJob(const CASWDLFileCopyInfo &info) __asm__("FUN_08642890");
    void remountTarget() __asm__("FUN_08642994");
    bool isCopyNeeded(const CASWDLFileCopyInfo &info) __asm__("FUN_08642a94");
    long long installedSize(const CASWDLFileCopyInfo &info) __asm__("FUN_08642bc4");
    bool stopLoopback(const CHBString &file) __asm__("FUN_08642ca0");
    int dependsOn(const CASWDLFileCopyInfo &info, const CHBString &device, const CHBString &version)
        __asm__("FUN_08643614");
    int areDependenciesPresent(const CASWDLFileCopyInfo &info) __asm__("FUN_08643734");
    CASWDLDeviceVersions *findDeviceVersions(const CHBString &device) __asm__("FUN_0864378c");
    bool checkTargetSize(const CHBString &path, unsigned long long &needed, unsigned long long &available,
                         unsigned long long &total) __asm__("FUN_086438a8");
    int contains(const CASWDLFileCopyInfo &info) __asm__("FUN_08643e14");
    void startCopying() __asm__("FUN_08640f68");
    void exportDependencies() __asm__("FUN_08643ea8");
    int hasImported(const CHBString &device) __asm__("FUN_086440d4");
    int hasUpdates(const CHBString &device) __asm__("FUN_08644160");
    CHBString currentVersion() __asm__("FUN_086441ec");
    unsigned char currentVersionIndex() __asm__("FUN_08644284");
    void setVersion(const CHBString &device, const CHBString &version) __asm__("FUN_08644300");
    void selectVersion(int index, const CHBString &version) __asm__("FUN_086443cc");
    void toggle(int index) __asm__("FUN_08644530");
    void import(const CHBList<CHBString> &entries) __asm__("FUN_08644590");
    void setCheckModeOf(const CHBString &device, int mode) __asm__("FUN_08644b18");
    int remountNext() __asm__("FUN_08644e1c");
    void readCompatibilityFile(const CHBString &path, CASWDLFileCopyInfo &info) __asm__("FUN_08645188");
    void setAllCheckModes(int mode) __asm__("FUN_08645954");
    void readDependencies(CASWDLFileCopyInfo &info, int section) __asm__("FUN_08645ad0");
    void setCheckResult(const CHBString &device, const CHBList<CHBString> &versions, const CHBList<CASWDLCheckResult> &results, int isNew)
        __asm__("FUN_086465b4");
    void recheck() __asm__("FUN_08646c9c");
    int preSpeechJob(const CASWDLFileCopyInfoVector &infos) __asm__("FUN_08647414");
    CSwdlStringVector deviceNames() __asm__("FUN_086478e8");
    void exportEntries(CSwdlStringVector &entries) __asm__("FUN_086479b0");
    CSwdlDeviceVector devices() __asm__("FUN_08648854");
    void addInstalledModules() __asm__("FUN_08648ebc");
    int startCopy(int isRetry) __asm__("FUN_086490b0");
    int start() __asm__("FUN_08649384");
    void skipDevice(const CHBString &device, int isAll) __asm__("FUN_08649468");
    void addSection(int section) __asm__("FUN_08649888");
    void rebuild(int isReset) __asm__("FUN_0864a6a8");
    CHBList<CASWDLDeviceVersions> &updateDeviceVersions(int isReset) __asm__("FUN_0864a828");
    void select(const CASWDLFileCopyInfo &info) __asm__("FUN_086450d8");
    void updateCheckMode(CASWDLFileCopyInfo &info) __asm__("FUN_08645114");

private:
    CASWDLFileCopyInfoVector *m_infos;
    unsigned short m_copyThread;
    unsigned short m_checkThread;
    unsigned short m_remountThread;
    int m_64;
    int m_68;
    int m_stopping;
    int m_70;
    int m_74;
    int m_78;
    CHBString m_currentDevice;
    CHBList<CHBString> m_versions;
    CHBList<CASWDLDeviceVersions> m_deviceVersions;
    CHBList<CHBString> m_selected;
    CHBList<CHBString> m_presentDevices;
    CASWDLFileCopyInfoVector m_copyInfos;
    int m_remountIndex;
    int m_remountMode;
    CHBList<CHBString> m_remounted;
    int m_2c4;
    int m_2c8;
    CSwdlTimer m_timer;
    CASWDLFileCopy *m_copy;
    CSwdlSemaphore m_semaphore;
    CHBList<CHBString> m_cachedDevices;
    CHBList<CHBList<CHBString> > m_cachedVersions;
    CHBList<CHBList<CASWDLCheckResult> > m_cachedResults;
};

#endif
