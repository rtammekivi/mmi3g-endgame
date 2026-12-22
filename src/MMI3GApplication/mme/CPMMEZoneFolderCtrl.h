#ifndef CPMMEZONEFOLDERCTRL_H
#define CPMMEZONEFOLDERCTRL_H

#include "CPMMEPlayerFolderCtrl.h"

class CMmeZoneDevCtrl;
class CPMMEZoneFolderCtrl;

typedef void (CPMMEZoneFolderCtrl::*ZoneFolderHandler)();

class CZoneFolderCallback {
public:
    CZoneFolderCallback();
    virtual ~CZoneFolderCallback();
    void set(CPMMEZoneFolderCtrl *object, ZoneFolderHandler handler) __asm__("FUN_087c2cb8");
    void fire() __asm__("FUN_087c2d00");

private:
    int m_4[4];
};

class CPMMEZoneFolderCtrl : public CPMMEPlayerFolderCtrl {
public:
    CPMMEZoneFolderCtrl(CFolderResponses *responses, const CFolderTempTables &tempTables);
    virtual ~CPMMEZoneFolderCtrl();
    void vcPlaylistInfo(CMediaResultSet *result) __asm__("FUN_087c3338");
    CHBString rowString(const CMediaRow &row, int column) __asm__("FUN_087a4ce4");
    long long rowInt64(const CMediaRow &row, int column) __asm__("FUN_087a4d60");

private:
    int m_654[(0x6a0 - 0x654) / 4];
    CMmeZoneDevCtrl *m_zone;
    CPlaylistEntryList m_entries;
    CHBString m_file;
    long long m_entryID;
    long long m_folderID;
    CZoneFolderCallback m_firstCallback;
    CZoneFolderCallback m_secondCallback;
};

#endif
