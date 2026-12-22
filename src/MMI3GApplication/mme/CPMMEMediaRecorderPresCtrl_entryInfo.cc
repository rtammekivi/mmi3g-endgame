/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceEntryInfo __asm__("d_09cf7eac");
extern const char msgEntryInfo[] __asm__("s_095e9adc");
extern const char msgEntryDetails[] __asm__("s_095e9af0");
extern const char msgCompareEntry[] __asm__("s_095e9b30");
extern const char msgImportStatus[] __asm__("s_095e9b58");

enum { TRACE_DEBUG = 64 };

void CPMMEMediaRecorderPresCtrl::onEntryInfo(const SRecorderEntryInfo &info)
{
    CHBTrace trace(&traceEntryInfo);
    if (m_requests.isImporting()) {
        trace.info(msgEntryInfo);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgEntryDetails, info.fileID, info.filename.c_str(), info.title.c_str(), info.duration);
        m_progress = info;
        if (m_entries.size() > 0)
        for (int i = 0; i < m_entries.size();) {
            const SRecorderEntry &entry = m_entries[i];
            trace.info(msgCompareEntry, info.fileID, entry.fileID);
            if (info.fileID == m_entries[i].fileID) {
                m_progress.state = m_entries[i].status;
                trace.info(msgImportStatus, m_progress.state);
                updateProgress(m_progress);
                m_entries.remove(i, i);
            } else {
                i++;
            }
        }
    }
}
