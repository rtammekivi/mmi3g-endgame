/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 __get_errno_ptr=0x0804acc0 _ZTV13CReMoveHelper=0x095004f8 _ZN13CReMoveHelperD1Ev=0x083eca54 _ZN13CReMoveHelperD0Ev=0x083ec9c8 _ZN15CGMmeFolderListD1Ev=0x0805f374 _ZdlPv=0x0807e414 _ZN11CGMmeFolderC1ERK9CHBStringjP15CGMmeFolderListi=0x083eee6c */
#include "CReMoveHelper.h"

extern const CHBTraceInfo traceDeleteFolder __asm__("d_09cdab34");
extern const char sTidyUp[] __asm__("s_095006f8");
extern const char sTidyUpCompleted[] __asm__("s_09500730");
extern const char sStatFailed[] __asm__("s_09500770");
extern const char sDoesNotExist[] __asm__("s_095007b8");
extern const char sDeleteFailed[] __asm__("s_0950080c");
extern const char sListNotEmpty[] __asm__("s_09500838");
extern const char sDirectoryName[] __asm__("s_09500878");
extern const char sClockFailed[] __asm__("s_095008a4");
extern const char sLeaveWatchdog[] __asm__("s_095008d4");
extern const char sLeaveError[] __asm__("s_0950090c");
extern const char sStartTime[] __asm__("s_0950093c");
extern const char sLoop[] __asm__("s_09500970");
extern const char sCurrentFolder[] __asm__("s_095009a0");
extern const char sObjectDeleted[] __asm__("s_095009d8");
extern const char sTellParent[] __asm__("s_09500a20");
extern const char sTimeDifference[] __asm__("s_09500a6c");
extern const char sFolderListSize[] __asm__("s_09500ab8");

CReMoveHelper::~CReMoveHelper()
{
    while (m_folders.count() > 0) {
        delete m_folders.last();
        m_folders.removeLast();
    }
    m_folders.clear();
}

int CReMoveHelper::deleteFolderAbort()
{
    CHBTrace trace(&traceDeleteFolder);
    trace.info(sTidyUp, m_folders.count());
    int deleted;
    int kept;
    int created;
    CGMmeFolder::statistics(&deleted, &kept, &created);
    while (m_folders.count() > 0) {
        delete m_folders.last();
        m_folders.removeLast();
    }
    trace.info(sTidyUpCompleted, m_folders.count());
    CGMmeFolder::statistics(&deleted, &kept, &created);
    return DELETE_FOLDER_ABORTED;
}

int CReMoveHelper::deleteFolder(const CHBString &path, int deleteMode)
{
    CHBTrace trace(&traceDeleteFolder);
    CHBString directory = m_basePath + path;
    CFileStatus status;
    int result = DELETE_FOLDER_FAILED;
    if (fileStatus(directory.c_str(), &status) == -1) {
        int error = errno;
        trace.info(sStatFailed, directory.c_str(), error);
        if (error == 2)
            trace.info(sDoesNotExist, directory.c_str());
        return DELETE_FOLDER_DOES_NOT_EXIST;
    }
    if (!deleteMode) {
        if (removeDirectory(directory.c_str())) {
            int error = errno;
            trace.info(sDeleteFailed, directory.c_str(), error);
            if (error == 93)
                result = DELETE_FOLDER_NOT_EMPTY;
        } else {
            result = DELETE_FOLDER_OK;
        }
    } else {
        if (m_folders.count()) {
            trace.error(sListNotEmpty, m_folders.count());
            return DELETE_FOLDER_FAILED;
        }
        trace.info(sDirectoryName, directory.c_str());
        CGMmeFolder *folder = new CGMmeFolder(directory, 0, &m_folders, deleteMode);
        if (folder != 0) {
            m_folders.append(folder);
            result = DELETE_FOLDER_CONTINUE;
        }
    }
    return result;
}

int CReMoveHelper::deleteFolderContinue(unsigned long long maxTime, int maxLoops)
{
    CHBTrace trace(&traceDeleteFolder);
    int result = DELETE_FOLDER_CONTINUE;
    int loops = maxLoops;
    int folderResult = FOLDER_RESULT_ERROR;
    unsigned long long start = 0;
    if (!hbClockTime(&start)) {
        trace.error(sClockFailed);
        return DELETE_FOLDER_FAILED;
    }
    trace.info(sStartTime, maxTime, maxLoops, start);
    while (m_folders.count() > 0 && loops > 0 && maxTime > hbElapsed(start)) {
        CGMmeFolder *folder = m_folders.last();
        trace.info(sLoop, maxTime, maxLoops, loops, folder, folder->path().c_str());
        if (!folder)
            break;
        trace.info(sCurrentFolder, maxLoops, loops, folder->path().c_str());
        folderResult = folder->process();
        bool finished = folderResult == FOLDER_RESULT_DELETED || folderResult == FOLDER_RESULT_ERROR;
        if (finished || folderResult == FOLDER_RESULT_KEPT) {
            trace.info(sObjectDeleted, maxLoops, loops, folder->path().c_str());
            m_folders.remove(folder);
            delete folder;
            if (folderResult == FOLDER_RESULT_KEPT && m_folders.count() > 0) {
                folder = m_folders.last();
                trace.info(sTellParent, maxLoops, folder->path().c_str());
                folder->childNotDeleted();
            }
        }
        if (folderResult == FOLDER_RESULT_WATCHDOG) {
            trace.info(sLeaveWatchdog);
            break;
        }
        if (folderResult == FOLDER_RESULT_ERROR) {
            trace.info(sLeaveError);
            break;
        }
        loops--;
    }
    trace.info(sTimeDifference, maxTime, maxLoops, start, hbElapsed(start), loops);
    trace.info(sFolderListSize, m_folders.count(), DELETE_FOLDER_CONTINUE);
    if (!m_folders.count()) {
        int deleted;
        int kept;
        int created;
        CGMmeFolder::statistics(&deleted, &kept, &created);
        result = DELETE_FOLDER_OK;
    }
    if (folderResult == FOLDER_RESULT_ERROR)
        result = DELETE_FOLDER_FAILED;
    return result;
}
