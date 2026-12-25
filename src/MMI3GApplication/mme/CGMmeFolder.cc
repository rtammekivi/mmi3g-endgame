/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 __get_errno_ptr=0x0804acc0 _ZTV11CGMmeFolder=0x0950178c _ZN11CGMmeFolderC1ERK9CHBStringjP15CGMmeFolderListi=0x083eee6c __udivdi3_i4=0x0804ab70 */
#include "CReMoveHelper.h"

struct CDirent {
    char m_0[20];
    char d_name[1];
};

extern const CHBTraceInfo traceFolder __asm__("d_09cdab94");
extern const char sObjectCreated[] __asm__("s_095017ac");
extern const char sDeleted[] __asm__("s_09501968");
extern const char sFailed[] __asm__("s_09501994");
extern const char sKept[] __asm__("s_095019c0");
extern const char sWatchdogLimit[] __asm__("s_09501a04");
extern const char sNoWatchdog[] __asm__("s_09501a30");
extern const char sDot[] __asm__("d_09501a50");
extern const char sDotDot[] __asm__("d_09501a54");
extern const char sOpenError[] __asm__("s_09501a58");
extern const char sRemoveError[] __asm__("s_09501a84");
extern const char sSearching[] __asm__("s_09501aac");
extern const char sSlash[] __asm__("d_09501ae4");
extern const char sSubDir[] __asm__("s_09501ae8");
extern const char sSkipSubDir[] __asm__("s_09501b1c");
extern const char sFoundFile[] __asm__("s_09501b68");
extern const char sFileDeleted[] __asm__("s_09501b90");
extern const char sFileKept[] __asm__("s_09501ba4");
extern const char sStatError[] __asm__("s_09501bb4");
extern const char sDone[] __asm__("s_09501bf0");
extern const char sMaxTime[] __asm__("s_09501c28");
extern const char sElapsed[] __asm__("s_09501c44");
extern const char sDirOffset[] __asm__("s_09501c58");
extern const char sWatchdog[] __asm__("s_09501c74");

int getWatchdogTimeout() __asm__("FUN_08084014");
void *openDirectory(const char *path) __asm__("FUN_0804ba88");
long tellDirectory(void *dir) __asm__("FUN_0804d1b8");
void seekDirectory(void *dir, long pos) __asm__("FUN_0804999c");
CDirent *readDirectory(void *dir) __asm__("FUN_08049f4c");
int closeDirectory(void *dir) __asm__("FUN_0804cee0");
const char *deleteModeName(int mode) __asm__("FUN_08f746ac");

static inline int isEmptyMode(int mode)
{
    return mode == FOLDER_DELETE_EMPTY || mode == FOLDER_DELETE_EMPTY_FOLDERS;
}

static inline int withinTime(long long maxTime, long long elapsed)
{
    return maxTime == 0 || elapsed < maxTime;
}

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

int CGMmeFolder::searchForSubDir()
{
    CHBTrace trace(&traceFolder);
    int result = FOLDER_RESULT_ERROR;
    long long elapsed = 0;
    long long maxTime = (long long)getWatchdogTimeout() * 1000000;
    if (maxTime > 0) {
        maxTime = (unsigned long long)(maxTime * 8) / 10;
        trace.info(sWatchdogLimit, (unsigned long long)maxTime / 1000000);
    } else {
        trace.info(sNoWatchdog);
    }
    unsigned long long startTime = hbClockTime(0);
    CHBString dot(sDot);
    CHBString dotDot(sDotDot);
    int deletedInLoop = 0;
    void *directory = openDirectory(m_path.c_str());
    if (!directory) {
        if (trace.isEnabled(64))
            trace.debug(sOpenError, m_path.c_str(), errno);
        result = FOLDER_RESULT_ERROR;
    } else {
        if (trace.isEnabled(64))
            trace.debug(sSearching, stateName(m_state), m_path.c_str());
        CHBString slash(sSlash);
        CDirent *entry;
        unsigned subDirCount = 0;
        do {
            if (isEmptyMode(m_deleteMode) && m_directoryOffset) {
                if (m_directoryOffset > tellDirectory(directory))
                    seekDirectory(directory, m_directoryOffset);
            }
            entry = readDirectory(directory);
            if (0 != (int)(entry && CHBString(entry->d_name) != dot && CHBString(entry->d_name) != dotDot)) {
                CFileStatus status;
                CHBString entryPath;
                if (m_path.charAt(m_path.length() - 1) == '/')
                    entryPath = m_path + CHBString(entry->d_name);
                else
                    entryPath = m_path + slash + CHBString(entry->d_name);
                if (fileStatus(entryPath.c_str(), &status) == 0) {
                    if ((status.m_mode & 0xf000) == 0x4000) {
                        subDirCount++;
                        if (subDirCount > m_keptSubFolders) {
                            CGMmeFolder *sub = new CGMmeFolder(entryPath, m_level + 1, m_folders, m_deleteMode);
                            m_folders->append(sub);
                            if (trace.isEnabled(64))
                                trace.debug(sSubDir, stateName(m_state), entryPath.c_str());
                            m_state = FOLDER_SEARCHING;
                            break;
                        }
                        if (trace.isEnabled(64))
                            trace.debug(sSkipSubDir, stateName(m_state), entryPath.c_str(), subDirCount, m_keptSubFolders);
                    } else {
                        if (trace.isEnabled(64))
                            trace.debug(sFoundFile, entryPath.c_str(), deleteModeName(m_deleteMode));
                        if (m_deleteMode != FOLDER_DELETE_EMPTY_FOLDERS) {
                            if (removeFile(entryPath.c_str()) != 0) {
                                trace.error(sRemoveError, entryPath.c_str(), errno);
                                m_state = FOLDER_FAILED;
                                break;
                            }
                            sDeletedFiles++;
                            deletedInLoop++;
                            if (trace.isEnabled(64))
                                trace.debug(sFileDeleted, entryPath.c_str());
                        } else {
                            m_keptFiles++;
                            if (trace.isEnabled(64))
                                trace.debug(sFileKept, entryPath.c_str());
                        }
                    }
                } else {
                    trace.error(sStatError, entryPath.c_str(), errno);
                    m_state = FOLDER_FAILED;
                    break;
                }
            } else if (!entry) {
                if (trace.isEnabled(64))
                    trace.debug(sDone, stateName(m_state), m_path.c_str());
                m_state = FOLDER_SEARCHED;
                break;
            }
            elapsed = hbElapsed(startTime);
            trace.info(sMaxTime, (unsigned long long)maxTime / 1000000);
            trace.info(sElapsed, (unsigned long long)elapsed / 1000000);
        } while (withinTime(maxTime, elapsed) && entry);

        m_directoryOffset = tellDirectory(directory);
        trace.info(sDirOffset, m_level, m_directoryOffset);
        closeDirectory(directory);
        result = FOLDER_RESULT_CONTINUE;
        if (elapsed > maxTime) {
            if (trace.isEnabled(64))
                trace.debug(sWatchdog, m_path.c_str(), sDeletedFiles, m_keptFiles, deletedInLoop);
            result = FOLDER_RESULT_WATCHDOG;
        }
    }
    return result;
}
