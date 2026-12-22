#ifndef CASWDLSENDDLMODELIST_H
#define CASWDLSENDDLMODELIST_H

#pragma interface

#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWDeviceList.h"

class CASWDLSendDlModeEntry {
public:
    CASWDLSendDlModeEntry();

    CSWString m_name;
    int m_number;
    int m_isDone;
    int m_isUnavailable;
};

class CASWDLSendDlModeEntries {
public:
    virtual ~CASWDLSendDlModeEntries();
    int count() const __asm__("FUN_086c79f0");
    CASWDLSendDlModeEntry &at(int index) __asm__("FUN_086c7bd4");
    void append(const CASWDLSendDlModeEntry &entry) __asm__("FUN_086c8414");

private:
    int m_4[9];
};

class CASWDLSendDlModeList {
public:
    virtual ~CASWDLSendDlModeList();
    CASWDLSendDlModeEntry *searchAvailableEntries() __asm__("FUN_086c7bec");
    void checkForUnavailableDeviceIDs() __asm__("FUN_086c7c80");
    CASWDLSendDlModeEntry *searchUnavailableEntries() __asm__("FUN_086c7d30");
    void destroyList() __asm__("FUN_086c818c");
    void initList() __asm__("FUN_086c842c");

private:
    CASWDLSendDlModeEntries m_entries;
    int m_current;
    CASWDownloadCtrlDataContainer *m_container;
    CSWDeviceInfo *m_deviceInfo;
};

#endif
