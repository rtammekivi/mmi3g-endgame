#ifndef CASWDLFILECOPYMANAGER_H
#define CASWDLFILECOPYMANAGER_H

#pragma interface

#include "CASWDLFileCopy.h"
#include "CASWDLFileCopyInfo.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSwdlDataTarget.h"

int indexOf(const CHBList<CHBString> &list, const CHBString &value) __asm__("FUN_080af8b8");
void hbSleep(int ms) __asm__("FUN_08080784");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");

class CSwdlThreadId {
public:
    void cancel()
    {
        hbCancelThread(m_id);
        m_id = 0x7fff;
    }

private:
    unsigned short m_id;
};

class CSwdlAcknowledge {
public:
    int acknowledge() __asm__("FUN_0861cad0");
};

class CASWDLFileCopyManager : public CSwdlAcknowledge {
public:
    CSwdlString finalizeTarget(const CSwdlString &path) __asm__("FUN_08640f98");
    unsigned installedVersion(const CHBString &path, int isDirectory, const CHBString &device) __asm__("FUN_0864103c");
    bool isInMetaInfo(const CASWDLFileCopyInfo &info) __asm__("FUN_086415f4");
    CSwdlString versionedTarget(const CASWDLFileCopyInfo &info) __asm__("FUN_08641788");
    void removeTrailingSlash(CSwdlString &path) __asm__("FUN_0864185c");
    CHBString installedVariant(const CHBString &path, const CHBString &variant) __asm__("FUN_086418d8");
    CSwdlString numberedSection(const CSwdlString &section, int number) __asm__("FUN_08641b44");
    int newestLicensedSection(const CSwdlString &section) __asm__("FUN_08641c20");
    int stopThreads() __asm__("FUN_08641dd0");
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

private:
    char m_0[0x58];
    CASWDLFileCopyInfoVector *m_infos;
    CSwdlThreadId m_threads[3];
    int m_64;
    int m_68;
    int m_stopping;
    int m_70;
    int m_74;
    int m_78;
    CHBString m_device;
    CHBList<CHBString> m_versions;
    char m_90[48];
    CHBList<CHBString> m_selected;
    CHBList<CHBString> m_d0;
    CASWDLFileCopyInfoVector m_copyInfos;
    int m_remountIndex;
    int m_remountMode;
    CHBList<CHBString> m_remounted;
};

#endif
