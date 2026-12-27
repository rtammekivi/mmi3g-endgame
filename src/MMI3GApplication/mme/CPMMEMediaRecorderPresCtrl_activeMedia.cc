/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN14SRecorderMediaC1Ev=0x0918ec7c _ZN14SRecorderMediaD1Ev=0x0918ecb6 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 memset=0x0804b7cc statvfs=0x0804b4f4 */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

struct statvfs {
    char m_0[0xa8];
};

extern "C" int statvfs(const char *path, struct statvfs *buf);

extern const CHBTraceInfo traceRequestSetActiveMedia __asm__("d_09cf7f84");
extern CHBString hddMountPoint __asm__("d_09cf7f90");
extern const char msgRequestSetActiveMedia[] __asm__("s_095e9bb4");
extern const char msgCallingStatvfs[] __asm__("s_095e9bec");
extern const char msgStatvfsError[] __asm__("s_095e9bfc");
extern const char msgNewBrowseMode[] __asm__("s_095e9c60");
extern const char msgTrue[] __asm__("s_095e9c74");
extern const char msgFalse[] __asm__("s_095e9c7c");
extern const char msgNewContentFilter[] __asm__("s_095e9c84");
extern const char msgSelectDirectedSync[] __asm__("s_095e9c9c");
extern const char msgSwitchToCDDA[] __asm__("s_095e9cbc");
extern const char msgSwitchToFolder[] __asm__("s_095e9cd4");
extern const char msgNoCtrl[] __asm__("s_095e8a84");
extern const char msgEmpty[] __asm__("s_095e9cf0");

enum { SLOT_HDD = 8, SLOT_CD = 3, CONTROLLER_SYNC = 4, CONTROLLER_DIRECTED_SYNC = 1 };

void CPMMEMediaRecorderPresCtrl::requestSetActiveMedia(const unsigned long long &deviceID, const unsigned &mediaID)
{
    int i;
    CHBTrace trace(&traceRequestSetActiveMedia);
    trace.info(msgRequestSetActiveMedia, deviceID, mediaID);
    if (!m_volumeChecked) {
        trace.info(msgCallingStatvfs);
        m_volumeChecked = 1;
        struct statvfs info;
        memset(&info, 0, sizeof(info));
        if (statvfs(hddMountPoint.c_str(), &info) != 0)
            trace.error(msgStatvfsError);
    }
    SRecorderMedia hdd;
    hdd.mediaID = 0;
    hdd.deviceID = 0;
    if (m_mediaModel->mediaState() == 2) {
        const CMediaEntryList &media = m_mediaModel->media();
        for (i = 0; i < media.size(); i++) {
            if (media[i].slotType == SLOT_HDD) {
                hdd.mediaID = media[i].mediaID;
                hdd.deviceID = media[i].deviceID;
                break;
            }
        }
    }
    if ((findMedium((unsigned long long)mediaID).slotType != SLOT_HDD && m_syncRequest.isIdle() && hdd.mediaID != 0 &&
         mediaID != 0 && deviceID != 0) != 0) {
        m_mediaModel->setActiveMedia(hdd.deviceID, 1, hdd.mediaID, 0, 1);
        m_pendingMedia.mediaID = mediaID;
        m_pendingMedia.deviceID = deviceID;
    } else {
        if (findMedium((unsigned long long)mediaID).slotType != SLOT_HDD)
            m_requests.clearCopy();
        else
            m_requests.clearImport();
        trace.info(msgNewBrowseMode, m_browseMode);
        updateBrowseMode(m_browseMode);
        trace.info(msgNewContentFilter, m_contentFilter ? msgTrue : msgFalse);
        if (m_volumeChecked)
            i = 0;
        updateContentFilter(m_contentFilter);
        m_mediaModel->setActiveMedia(deviceID, 1, mediaID, 0, 1);
        notify(0xc0000004);
        notify(0xc0000002);
        notify(0xc0000000);
        const SMediaEntry &medium = findMedium((unsigned long long)mediaID);
        CRecorderFolderCtrl *ctrl = &m_syncClient;
        if (medium.controller != CONTROLLER_SYNC) {
            if (medium.controller == CONTROLLER_DIRECTED_SYNC) {
                trace.info(msgSelectDirectedSync);
                ctrl = &m_directedSync;
            } else {
                ctrl = (CRecorderFolderCtrl *)&m_delete;
                if (m_requests.hasFolder()) {
                    if (medium.slotType == SLOT_CD && medium.type == 1) {
                        trace.info(msgSwitchToCDDA);
                        ctrl = &m_browser;
                    } else {
                        trace.info(msgSwitchToFolder);
                        ctrl = &m_copy;
                    }
                }
            }
        }
        setFolderCtrl(ctrl);
        if (m_folderCtrl) {
            SFolderRequest request;
            request.deviceID = deviceID;
            request.mediaID = mediaID;
            CPlaylistEntry root;
            root.id = 0;
            root.name = msgEmpty;
            root.displayName = msgEmpty;
            root.type = 4;
            root.m_20 = 0;
            request.path.append(root);
            request.playlistID = 0;
            request.name = msgEmpty;
            request.entryID = 0;
            request.contentFilter = m_contentFilter;
            request.isFlat = m_browseMode == 1;
            request.trackID = 0;
            getFolderName(media(), activeMediaID(), request.displayName);
            m_folderCtrl->requestChangeFolder(request);
            updatePath(request.path);
        } else {
            trace.error(msgNoCtrl);
        }
        m_dms.reset(1);
        m_pendingMedia.mediaID = 0;
        m_pendingMedia.deviceID = 0;
    }
}
