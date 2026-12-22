#ifndef CASWDLSTARTAPPLIST_H
#define CASWDLSTARTAPPLIST_H

#pragma interface

#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWDeviceList.h"

class CASWDLStartAppEntry {
public:
    CASWDLStartAppEntry();

    CSWString m_name;
    int m_number;
    int m_isStarted;
    int m_isDescriptionMissing;
    int m_isUnavailable;
    unsigned m_trials;
};

class CASWDLStartAppEntries {
public:
    virtual ~CASWDLStartAppEntries();
    int count() const __asm__("FUN_086c9c24");
    CASWDLStartAppEntry &at(int index) __asm__("FUN_086c9e0c");
    void append(const CASWDLStartAppEntry &entry) __asm__("FUN_086cad44");

private:
    int m_4[11];
};

class CASWDLStartAppList {
public:
    virtual ~CASWDLStartAppList();
    CASWDLStartAppEntry *searchAvailableEntries() __asm__("FUN_086c9e24");
    void checkForUnavailableDeviceIDs() __asm__("FUN_086c9f9c");
    CASWDLStartAppEntry *searchUnavailableEntries() __asm__("FUN_086ca078");
    int isStartingAnotherDevicePossible() __asm__("FUN_086ca24c");
    int checkAllDevicesStarted() __asm__("FUN_086ca308");
    CSWString getStatus(const CSWString &prefix) __asm__("FUN_086ca460");
    bool resetStartFlag(const CSWString &name, int number) __asm__("FUN_086ca67c");
    void destroyList() __asm__("FUN_086caac0");
    void initList(bool isSingle, const CSWString &name) __asm__("FUN_086cad5c");

private:
    CASWDLStartAppEntries m_entries;
    int m_current;
    unsigned m_maxTrials;
    CASWDownloadCtrlDataContainer *m_container;
    CSWDeviceInfo *m_deviceInfo;
};

#endif
