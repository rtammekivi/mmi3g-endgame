/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceUpdateImportStatus __asm__("d_09cf7eb8");
extern const char msgStatus[] __asm__("s_095e9cf4");
extern const char msgFilename[] __asm__("s_095e9d20");
extern const char msgNoItems[] __asm__("s_095e9d44");
extern const char msgLastItem[] __asm__("s_095e9d5c");
extern const char msgOtherItem[] __asm__("s_095e9d80");
extern const char msgForwarding[] __asm__("s_095e9dac");

enum { TRACE_DEBUG = 64 };

void CPMMEMediaRecorderPresCtrl::updateImportStatus(unsigned long long fileID, int status)
{
    CHBTrace trace(&traceUpdateImportStatus);
    trace.info(msgStatus, fileID, status);
    SRecorderEntry entry(fileID, status);
    if (fileID != 0) {
        if (fileID == m_progress.fileID) {
            m_progress.state = status;
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgFilename, m_progress.name.c_str());
            updateProgress(m_progress);
        } else if (m_entries.size() == 0) {
            trace.info(msgNoItems);
            m_entries.append(entry);
            m_dms.setCurrentFile(fileID);
        } else if (fileID == m_entries.back().fileID) {
            trace.info(msgLastItem);
            m_entries.append(entry);
        } else {
            trace.info(msgOtherItem, fileID);
            m_entries.append(entry);
            m_dms.setCurrentFile(fileID);
        }
    } else {
        trace.info(msgForwarding);
        m_progress.state = status;
        updateProgress(m_progress);
    }
}
