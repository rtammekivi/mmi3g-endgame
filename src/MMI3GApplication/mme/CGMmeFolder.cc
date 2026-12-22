/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 __get_errno_ptr=0x0804acc0 _ZTV11CGMmeFolder=0x0950178c _ZN11CGMmeFolderC1ERK9CHBStringjP15CGMmeFolderListi=0x083eee6c */
#include "CReMoveHelper.h"

extern const CHBTraceInfo traceFolder __asm__("d_09cdab94");
extern const char sObjectCreated[] __asm__("s_095017ac");
extern const char sDeleted[] __asm__("s_09501968");
extern const char sFailed[] __asm__("s_09501994");
extern const char sKept[] __asm__("s_095019c0");

CGMmeFolder::CGMmeFolder(const CHBString &path, unsigned level, CGMmeFolderList *folders, int deleteMode)
    : m_path(path), m_level(level), m_folders(folders), m_state(FOLDER_CREATED), m_deleteMode(deleteMode),
      m_keptSubFolders(0), m_keptFiles(0), m_directoryOffset(0)
{
    CHBTrace trace(&traceFolder);
    if (trace.isEnabled(64))
        trace.debug(sObjectCreated, path.c_str(), level);
    if (!level) {
        sDeletedFolders = 0;
        sDeletedFiles = 0;
        sKeptFiles = 0;
        sKeptFolders = 0;
        sMaxLevel = 0;
        sCreatedFolders = 0;
    }
    if (level > sMaxLevel)
        sMaxLevel++;
    sCreatedFolders++;
}

int CGMmeFolder::deleteMySelf()
{
    int result = FOLDER_RESULT_ERROR;
    CHBTrace trace(&traceFolder);
    if (m_deleteMode == FOLDER_DELETE_ALL || (m_deleteMode == FOLDER_DELETE_CONTENTS && m_level) ||
        (m_deleteMode == FOLDER_DELETE_EMPTY_FOLDERS && m_level && !m_keptFiles && !m_keptSubFolders)) {
        if (!removeDirectory(m_path.c_str())) {
            sDeletedFolders++;
            if (trace.isEnabled(64))
                trace.debug(sDeleted, m_path.c_str());
            m_state = FOLDER_DELETED;
            result = FOLDER_RESULT_DELETED;
        } else {
            trace.error(sFailed, m_path.c_str(), errno);
            m_state = FOLDER_FAILED;
        }
    } else if (m_deleteMode == FOLDER_DELETE_EMPTY_FOLDERS && (m_keptFiles || m_keptSubFolders)) {
        sKeptFiles += m_keptFiles;
        sKeptFolders++;
        if (trace.isEnabled(64))
            trace.debug(sKept, m_path.c_str(), m_keptFiles);
        m_state = FOLDER_KEPT;
        result = FOLDER_RESULT_KEPT;
    } else {
        result = FOLDER_RESULT_DELETED;
    }
    return result;
}

int CGMmeFolder::process()
{
    int result = FOLDER_RESULT_ERROR;
    CHBTrace trace(&traceFolder);
    switch (m_state) {
    case FOLDER_CREATED:
    case FOLDER_SEARCHING:
        result = searchForSubDir();
        break;
    case FOLDER_SEARCHED:
        result = deleteMySelf();
        break;
    }
    return result;
}
