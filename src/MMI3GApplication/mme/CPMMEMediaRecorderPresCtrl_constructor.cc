/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBComponentBaseC2Ev=0x08075388 _ZN27CPMMEMediaRecorderModelBaseC2Ev=0x0918f834 _ZN14CPMMEMediaBaseC2Ei=0x0879d7b0 _ZN21CDriveControlListenerC2Ev=0x0845ccc4 _ZN12CHddListenerC2Ev=0x0852ce94 _ZN24CRecorderServiceListenerC2Ev=0x0918a718 _ZN18CMediaListObserverC2Ev=0x0919302c _ZN25CSPHPersistenceClientBaseC2EPKc=0x08718948 _ZN25CPMMEMediaRecorderDMSCtrlC1EP26CPMMEMediaRecorderPresCtrl=0x087a6318 _ZN22CPMMEMediaRecorderCopyC1EP14CPMMEMediaBaseP25CPMMEMediaRecorderDMSCtrl=0x087a4de8 _ZN24CPMMEMediaRecorderDeleteC1EP14CPMMEMediaBasei=0x087a3270 _ZN15CPMMESyncClientC1EP14CPMMEMediaBase=0x0879cb68 _ZN21CPMMEDirectedSyncCtrlC1EP14CPMMEMediaBase=0x08794aec _ZN18CPMMEFolderBrowserC1EP14CPMMEMediaBaseRKi=0x0879a53c _ZN20CPMMEFolderSelectionC1EP26CPMMEMediaRecorderPresCtrl=0x087a9da4 _ZN16CPMMESyncMachineC1ERK9CHBStringP26CPMMEMediaRecorderPresCtrl=0x087a0c6c _ZN17CPlaybackModeListC1Ev=0x08774138 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CRecorderEntryListC1Ei=0x087774f4 _ZN17SRecorderProgressC1Ev=0x0918ee20 _ZN12CRecorderJobC1Ev=0x0918ecf4 _ZN17CRecorderRequestsC1Ev=0x087a4ad4 _ZN12CSyncRequestC1Ev=0x0918c644 _ZN14SRecorderMediaC1Ev=0x0918ec7c _ZN26CPMMEMediaRecorderPresCtrlC1Ev=0x0877821c _ZTV26CPMMEMediaRecorderPresCtrl=0x095e84b0 */
#include "CPMMEMediaRecorderPresCtrl.h"

struct CHBThread {
    static CHBThread current() __asm__("FUN_0807543c");
    const char *const &name() const __asm__("FUN_08074a88");

    int m_id;
};

extern const char sPersistencePresCtrl[] __asm__("s_095e9a70");
extern const char sMmeDevCtrl[] __asm__("s_095e9a84");
extern const char sHddMgr[] __asm__("s_095e9a90");
extern const char sPlayerPresCtrl[] __asm__("s_095e9a9c");
extern const char sVersion[] __asm__("s_095e9abc");
extern const char sDate[] __asm__("s_095e9ad0");
extern const char sTime[] __asm__("s_095e9ab0");
extern const char sFolderFormat[] __asm__("s_095e8bdc");
extern const CHBString musicFolder __asm__("d_09cf7f98");
extern CPMMEMediaRecorderPresCtrl *recorderPresCtrl __asm__("d_09a39b38");

CRecorderImport *lookupImport(const char *name) __asm__("FUN_0845bd9c");
CRecorderHdd *lookupHdd(const char *name) __asm__("FUN_0852bc30");
CRecorderService *lookupService(const char *name) __asm__("FUN_0918a130");
int printVersion(const char *format, ...) __asm__("FUN_08048fc4");
unsigned currentTime(unsigned *seconds) __asm__("FUN_0804ba6c");

enum { MEDIABASE_RECORDER = 1 };
enum { BROWSEMODE_FOLDER = 1 };
enum { ENTRY_COUNT = 8 };
enum { NAMESPACE_IOC = 3 };
enum { KEY_CODING = 0x11000d };

static inline const char *threadName() { return CHBThread::current().name(); }

CPMMEMediaRecorderPresCtrl::CPMMEMediaRecorderPresCtrl()
    : CPMMEMediaBase(MEDIABASE_RECORDER), CSPHPersistenceClientBase(sPersistencePresCtrl),
      m_import(lookupImport(sMmeDevCtrl)), m_hdd(lookupHdd(sHddMgr)), m_service(lookupService(sPlayerPresCtrl)),
      m_dms(self()), m_copy(self(), &m_dms), m_delete(self(), BROWSEMODE_FOLDER), m_syncClient(self()),
      m_directedSync(self()), m_browser(self(), BROWSEMODE_FOLDER), m_folderCtrl((CRecorderFolderCtrl *)&m_delete), m_selection(self()),
      m_syncMachine(threadName(), self()), m_entry(1), m_destinationMediaID(0), m_addToSelection(0),
      m_range(0), m_selectionMode(0), m_entryID(0), m_contentType(0), m_importFolder(0), m_deleteFolder(0),
      m_freeSpace(0), m_estimatedSpace(0), m_volumeChecked(0), m_entries(ENTRY_COUNT), m_totalTracks(0),
      m_doneTracks(0), m_totalDeletes(0), m_doneDeletes(0), m_contentFilter(0), m_browseMode(0), m_importTracks(0),
      m_importPhase(0), m_deletePhase(0), m_importPending(0), m_deletePending(0)
{
    printVersion(sVersion, sDate, sTime);
    requestSetEnable(1);
    m_folderName.format(sFolderFormat, musicFolder.c_str());
    recorderPresCtrl = this;
    requestReadInt(NAMESPACE_IOC, KEY_CODING);
    setImportTime(0);
    setImportCount(0);
    m_syncTime = currentTime(0);
    m_path.clear();
    m_pendingMedia.mediaID = 0;
    m_pendingMedia.deviceID = 0;
    m_syncRequest.m_state = 0;
}
