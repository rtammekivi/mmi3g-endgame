/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec */
#include "CPMMEBaseDBLCtrl.h"

extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cfa5e8");
extern const char sPlayer[] __asm__("s_096288d8");
extern const char sRecorder[] __asm__("s_096288e0");
extern const char sSetActiveMedia[] __asm__("s_096288ec");
extern const char sTrue[] __asm__("s_0962892c");
extern const char sFalse[] __asm__("s_09628934");
extern const char sGetCurrentDB[] __asm__("s_0962893c");
extern const char sExtractedRootMode[] __asm__("s_09628984");
extern const char sFilenameExists[] __asm__("s_096289dc");
extern const char sNothingValid[] __asm__("s_09628a44");
extern const char sCallingReadyForPlayback[] __asm__("s_09628ab4");
extern const char sNotNecessaryForRecorder[] __asm__("s_09628b10");
extern const char sEmpty[] __asm__("s_09627fa4");
extern const char sRoot[] __asm__("s_09628570");

void CPMMEBaseDBLCtrl::setActiveMedia(const SActiveMedia &media)
{
    CHBTrace trace(&traceSetActiveMedia);
    m_media = media;
    if (!m_active)
        ctrlSlot2(1);
    CPMediaSourceKey key;
    key.mediaId = m_media.mediaId;
    key.deviceId = m_media.deviceId;
    trace.info(sSetActiveMedia, key.mediaId, (int)m_media.deviceId, !m_isRecorder ? sPlayer : sRecorder);
    m_listener->onActiveSource(key);
    m_listener->listenerSlot8(media.m_48);
    updateCurrentDB();
    if (!m_isBackupPresent) {
        if (m_media.entryId != 0)
            m_isBackupPresent = 1;
        trace.info(sGetCurrentDB, m_isBackupPresent ? sTrue : sFalse);
    }
    if (!m_isRecorder) {
        int rootView = -1;
        if (!(m_media.entryId != 0 && m_media.folderPath.size() > 1)) {
            if (m_media.folderPath.size() > 1) {
                rootView = m_media.folderPath[1].id;
                m_rootMode = rootView;
                trace.info(sExtractedRootMode, rootView);
            }
            bool isEmpty = m_media.filename.isEmpty();
            const char *filename = m_media.filename.c_str();
            if (!isEmpty) {
                trace.info(sFilenameExists, m_media.entryId, m_media.folderPath.size(), filename);
                m_player->playFile((unsigned)key.mediaId, m_media.filename);
            } else {
                trace.info(sNothingValid, m_media.entryId, filename, m_media.folderPath.size());
                skipRootFolder(rootView, 0);
            }
        } else {
            m_rootMode = m_media.folderPath[1].id;
            trace.info(sCallingReadyForPlayback, m_media.entryId, m_rootMode, m_media.filename.c_str());
            m_listener->setDeviceIsReadyForPlayback(m_media.entryId, m_rootMode, CHBString(sEmpty),
                                                    m_media.folderPath, 0);
        }
    } else if (trace.isEnabled(8)) {
        trace.info(sNotNecessaryForRecorder);
    }
    if (m_media.folderPath.size() == 0 || !m_isBackupPresent) {
        CFolderPath folderPath;
        CPlaylistEntry root;
        folderPath.clear();
        root.id = 1;
        root.name = sRoot;
        root.flags = 0;
        root.type = 4;
        folderPath.append(root);
        m_media.folderPath = folderPath;
    }
    requestFolderPath(m_media.folderPath);
    ctrlSlot26();
}
