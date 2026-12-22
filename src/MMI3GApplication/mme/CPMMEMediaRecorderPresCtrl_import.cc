/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memset=0x0804b7cc */
#include "CHBTrace.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceImport __asm__("d_09cf7f48");
extern const CHBString importRoot __asm__("d_09cf7f98");
extern const CHBString albumRoot __asm__("d_09cf7f94");
extern const CHBString titleTemplate __asm__("d_09d76a58");
extern const CHBString numberTemplate __asm__("d_09d76a40");
extern const char sEmpty[] __asm__("s_095e9cf0");
extern const char sRootFolder[] __asm__("s_095e8bdc");
extern const char sMediaNotFound[] __asm__("s_095ea514");
extern const char sActiveMedia[] __asm__("s_095ea558");
extern const char sDiscName[] __asm__("s_095ea594");
extern const char sAlbumFolder[] __asm__("s_095ea59c");
extern const char sUseNumberTemplate[] __asm__("s_095ea5ac");
extern const char sNumberAndTitle[] __asm__("s_095ea5c4");
extern const char sTitleFolder[] __asm__("s_095ea5cc");
extern const char sUseTitleTemplate[] __asm__("s_095ea5d4");
extern const char sTitle[] __asm__("s_095ea5e8");
extern const char sRipped[] __asm__("s_095ea5ec");
extern const char sCopied[] __asm__("s_095ea604");
extern const char sUnsupported[] __asm__("s_095ea61c");
extern const char sEncodeFormat[] __asm__("s_095ea640");
extern const char sDestinationMedia[] __asm__("s_095ea654");
extern const char sDestinationPath[] __asm__("s_095ea66c");
extern const char sWrongDestination[] __asm__("s_095ea684");
extern const char sImportStarts[] __asm__("s_095ea6bc");
extern const char sDestinationIDs[] __asm__("s_095ea6dc");
extern const char sDestinationFolders[] __asm__("s_095ea70c");
extern const char sFolderMode[] __asm__("s_095ea744");
extern const char sNextRequest[] __asm__("s_095ea77c");
extern const char sFirstRequest[] __asm__("s_095ea798");
extern const char sInvalidDestination[] __asm__("s_095ea7b8");

const char *mediaTypeName(int type) __asm__("FUN_09077aa4");

enum { FOLDERMODE_DEEP = 1 };
enum { ENCODE_COPY = 1, ENCODE_RIP = 2 };
enum { MODEL_VALID = 2 };

void CPMMEMediaRecorderPresCtrl::startImport()
{
    CHBTrace trace(&traceImport);
    if (m_requests.isPending()) {
        m_requests.repeat();
        return;
    }
    if (m_importRunning)
        return;
    if (m_progress.totalTracks == 0) {
        m_progress.state = IMPORT_STATE_RUNNING;
        m_progress.fileID = m_progress.totalTracks;
        m_progress.name = sEmpty;
        updateProgress(m_progress);
        showProgress(100, 1);
        m_progress.state = IMPORT_STATE_DONE;
        updateProgress(m_progress);
        m_progress.state = IMPORT_STATE_NONE;
        updateProgress(m_progress);
        m_requests.clearCopy();
        return;
    }
    m_requests.repeat();
    m_entries.clear();
    m_progress.doneTracks = 0;
    unsigned long long format = ENCODE_COPY;
    m_folderName.format(sRootFolder, importRoot.c_str());
    int i = 0;
    int found = 0;
    for (; i < media().size(); i++) {
        if ((unsigned)activeMediaID() == media().entry(i).mediaID) {
            found = 1;
            break;
        }
    }
    if (!found) {
        trace.error(sMediaNotFound);
        return;
    }
    const SMediaEntry &medium = media().entry(i);
    if (trace.isEnabled(64))
        trace.debug(sActiveMedia, i, (int)medium.deviceID, (int)medium.mediaID, mediaTypeName(medium.type), medium.path.c_str());
    switch (medium.type) {
    case 1:
    case 2: {
        CHBString artist((const char *)0);
        CHBString title;
        format = ENCODE_RIP;
        if (medium.path.length() == 0 || CHBString(sDiscName) == medium.path) {
            m_folderName.format(sAlbumFolder, albumRoot.c_str(), medium.name.c_str());
            trace.info(sUseNumberTemplate);
            title.format(sNumberAndTitle, titleTemplate.c_str(), numberTemplate.c_str());
        } else {
            m_folderName.format(sTitleFolder, albumRoot.c_str(), medium.path.c_str());
            trace.info(sUseTitleTemplate);
            title.format(sTitle, titleTemplate.c_str());
        }
        m_import->setNames(artist, title);
        m_dms.startRip();
        trace.info(sRipped);
        break;
    }
    case 5:
    case 6:
    case 7:
        trace.info(sCopied);
        break;
    default:
        trace.error(sUnsupported);
        break;
    }
    trace.info(sEncodeFormat, (int)format);
    m_import->setFormat(format);
    trace.info(sDestinationMedia, (int)m_destinationMediaID);
    if (trace.isEnabled(64))
        trace.debug(sDestinationPath, m_folderName.c_str());
    if (m_destinationMediaID == 0) {
        trace.error(sWrongDestination);
        m_progress.state = IMPORT_STATE_FAILED;
        updateProgress(m_progress);
        m_progress.state = IMPORT_STATE_NONE;
        updateProgress(m_progress);
        m_requests.clearCopy();
        return;
    }
    showProgress(0, 1);
    trace.info(sImportStarts);
    CRecorderImport *import = m_import;
    const CRecorderImport::SDestination &destination = import->destination;
    if (import->destinationState == MODEL_VALID) {
        trace.info(sDestinationIDs, destination.mediaID, m_destinationMediaID);
        trace.info(sDestinationFolders, destination.folder.c_str(), m_folderName.c_str());
        trace.info(sFolderMode, destination.mode, FOLDERMODE_DEEP);
        if (destination.mediaID == m_destinationMediaID && destination.folder == m_folderName &&
            destination.mode == FOLDERMODE_DEEP) {
            trace.info(sNextRequest);
            if (hasNextRequest())
                importNext();
        } else {
            trace.info(sFirstRequest);
            m_import->setDestination(m_destinationMediaID, m_folderName, FOLDERMODE_DEEP);
        }
    } else {
        trace.info(sInvalidDestination);
        m_import->setDestination(m_destinationMediaID, m_folderName, FOLDERMODE_DEEP);
    }
}
