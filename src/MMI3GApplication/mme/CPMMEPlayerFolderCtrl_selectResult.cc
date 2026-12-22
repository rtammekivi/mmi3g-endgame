/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceSelectResult __asm__("d_09cfa018");
extern const char sSelectResultError[] __asm__("s_09610400");

void CPMMEPlayerFolderCtrl::selectResult(const int &error, CMediaResultSet *result)
{
    CHBTrace trace(&traceSelectResult);
    if (error != 0) {
        trace.warning(sSelectResultError);
        if (result != 0) {
            if (result == m_rootFolderQuery) {
                m_responses->requestMetadata(0xc0000005);
            } else if (result == m_countFoldersQuery || result == m_countTracksQuery) {
                m_responses->requestMetadata(0xc0000005);
            } else if (result == m_folderPositionQuery || result == m_trackPositionQuery ||
                       result == m_foldersInFolderQuery || result == (CMediaResultSet *)m_queue.state()) {
                m_responses->requestMetadata(0x80000000);
            } else if (result == m_detailInfoQuery) {
                m_responses->requestMetadata(0x80000001);
            } else if (result == m_fullPathLibQuery) {
                m_responses->requestMetadata(26);
            }
        }
    }
}
