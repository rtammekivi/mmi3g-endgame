/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceUpdateMediaFlags __asm__("d_09cf7cf0");
extern const char msgSyncPass[] __asm__("s_095e9864");
extern const char msgInvalidList[] __asm__("s_095e98a4");

enum { MODEL_VALID = 2 };
enum { SLOT_HDD = 8 };

void CPMMEMediaRecorderPresCtrl::updateMediaFlags()
{
    CHBTrace trace(&traceUpdateMediaFlags);
    if (m_mediaModel->mediaState() == MODEL_VALID) {
        const CSyncRequestList &syncs = m_mediaModel->syncs();
        int count = syncs.size();
        for (int i = 0; count > i; i++) {
            const CSyncRequest &request = syncs[i];
            if (findMedium((unsigned long long)request.m_mediaID).slotType == SLOT_HDD) {
                trace.info(msgSyncPass, request.state());
                m_syncRequest = request;
                if (request.isRunning() && m_pendingMedia.mediaID != 0 && m_pendingMedia.deviceID != 0)
                    changeActiveMedia(m_pendingMedia.deviceID, m_pendingMedia.mediaID);
            }
        }
    } else {
        trace.warning(msgInvalidList);
    }
}
