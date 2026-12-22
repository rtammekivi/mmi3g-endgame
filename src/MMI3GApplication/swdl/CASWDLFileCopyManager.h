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
#include "CSwdlTimer.h"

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

struct CASWDLDeviceVersions {
    CHBString m_device;
    int m_4[8];
};

struct CSwdlLanguage {
    CSwdlLanguage();
    ~CSwdlLanguage();

    int m_0[3];
};

template <> CHBList<CASWDLDeviceVersions>::CHBList();
template <> CASWDLDeviceVersions &CHBList<CASWDLDeviceVersions>::operator[](int i);
template <> CHBList<CASWDLDeviceVersions>::~CHBList();
template <> CHBList<CHBList<CHBString> >::CHBList();
template <> CHBList<CHBList<CHBString> >::~CHBList();
template <> CHBList<CSwdlLanguage>::CHBList();
template <> CHBList<CSwdlLanguage>::~CHBList();

class CHBEvent;

class CSwdlEventHandler {
public:
    CSwdlEventHandler();
    virtual ~CSwdlEventHandler();
    virtual void onEvent(CHBEvent *event) = 0;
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
    virtual int vf43() __asm__("FUN_086476dc");
    virtual int vf9() __asm__("FUN_08645034");
    virtual void onTimer(int timer) __asm__("FUN_086475f4");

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
    CHBList<CHBString> m_2e8;
    CHBList<CHBList<CHBString> > m_2f8;
    CHBList<CSwdlLanguage> m_314;
};

#endif
