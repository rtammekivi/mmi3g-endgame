/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN19CZoneFolderCallbackC1Ev=0x087c2fcc _ZTV19CPMMEZoneFolderCtrl=0x09613a04 _ZN19CPMMEZoneFolderCtrlC1EP16CFolderResponsesRK17CFolderTempTables=0x087c2ff0 _ZN21CPMMEPlayerFolderCtrlC2EP16CFolderResponsesRK17CFolderTempTablesiiPKc=0x087c1614 */
#include "CPMMEPlayerFolderCtrl.h"

class CMmeZoneDevCtrl;
class CPMMEZoneFolderCtrl;

typedef void (CPMMEZoneFolderCtrl::*ZoneFolderHandler)();

CMmeZoneDevCtrl *getZoneDevCtrl(const char *name) __asm__("FUN_08458ec4");

extern const char sNoName[] __asm__("s_096143e4");
extern const char sMmeZoneDevCtrl[] __asm__("s_09613c90");
extern const char sNoFile[] __asm__("s_09613b84");
extern const ZoneFolderHandler firstZoneHandler __asm__("d_09613ca0");
extern const ZoneFolderHandler secondZoneHandler __asm__("d_09613ca8");

class CZoneFolderCallback {
public:
    CZoneFolderCallback();
    virtual ~CZoneFolderCallback();
    void set(CPMMEZoneFolderCtrl *object, ZoneFolderHandler handler) __asm__("FUN_087c2cb8");

private:
    int m_4[4];
};

class CPMMEZoneFolderCtrl : public CPMMEPlayerFolderCtrl {
public:
    CPMMEZoneFolderCtrl(CFolderResponses *responses, const CFolderTempTables &tempTables);
    virtual ~CPMMEZoneFolderCtrl();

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

CPMMEZoneFolderCtrl::CPMMEZoneFolderCtrl(CFolderResponses *responses, const CFolderTempTables &tempTables)
    : CPMMEPlayerFolderCtrl(responses, tempTables, 0, 2, sNoName), m_zone(getZoneDevCtrl(sMmeZoneDevCtrl)),
      m_file(sNoFile), m_entryID(0), m_folderID(0)
{
    m_firstCallback.set(this, firstZoneHandler);
    m_secondCallback.set(this, secondZoneHandler);
}
