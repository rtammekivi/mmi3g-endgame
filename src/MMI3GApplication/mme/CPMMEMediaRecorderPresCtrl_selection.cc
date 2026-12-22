/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceRequestAddSelection __asm__("d_09cf7f60");
extern const char msgRequestAddSelection[] __asm__("s_095e8ac4");
extern const char msgSelectionActive[] __asm__("s_095e8b04");

enum { SELECTION_IMPORT = 0, SELECTION_DELETE = 1 };
enum { SELECTED_FILE = 1, SELECTED_FOLDER = 2 };

void CPMMEMediaRecorderPresCtrl::requestAddSelection(const int &add, const int &range, const int &mode,
                                                     const unsigned long long &entryID, const int &contentType)
{
    CHBTrace trace(&traceRequestAddSelection);
    trace.info(msgRequestAddSelection, entryID, range, contentType);
    if (m_requests.isPending() || m_requests.isDeletePending()) {
        TRACE_INFO(trace, msgSelectionActive);
        return;
    }
    m_addToSelection = add;
    m_range = range;
    m_selectionMode = mode;
    m_entryID = entryID;
    m_contentType = contentType;
    if (mode == SELECTION_IMPORT) {
        m_requests.selectForImport();
        const CPMMEMediaRecorderModelBase &model = *this;
        if (add == 0)
            m_dms.select(model.folderSelected(), model.selectionPath(), &range, &entryID, &contentType, m_entry, model.activeMediaID(), 0);
        else
            m_dms.deselect(model.folderSelected(), model.selectionPath(), &range, entryID, &contentType, model.activeMediaID(), m_entry);
    } else if (mode == SELECTION_DELETE) {
        const CPMMEMediaRecorderModelBase &model = *this;
        m_requests.selectForDelete();
        int selected = m_dms.markForDeletion(&entryID, &contentType, m_entry, model.activeMediaID(), add);
        if (selected == SELECTED_FILE)
            m_delete.updateAfterFileSelection(&entryID, contentType);
        else if (selected == SELECTED_FOLDER)
            m_delete.updateAfterFolderSelection(&entryID, (const CPlaylistEntryList *)model.selectionPath(), range == 1, add);
    }
}
