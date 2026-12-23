/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 stat=0x0804c55c strerror=0x080491bc */
#include "cdmFiles.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

enum { MODE_KIND = 0xf000, MODE_FILE = 0x8000, MODE_DIRECTORY = 0x4000 };

int isCdmDirectory(const char *path) __asm__("FUN_08e93548");

extern const char cdmIsFileDirectoryPathText[] __asm__("s_0987eb0c");
extern const char statReturnsText[] __asm__("s_0987eb34");
extern const char isNotAFileNorText[] __asm__("s_0987eb4c");

int isCdmDirectory(const char *path)
{
    SCdmFileStatus status;
    int isDirectory = 0;
    if (stat(path, &status) != -1) {
        if ((status.m_mode & MODE_KIND) == MODE_FILE)
            isDirectory = 0;
        else if ((status.m_mode & MODE_KIND) == MODE_DIRECTORY)
            isDirectory = 1;
    }
    return isDirectory;
}

int getCdmPathType(const char *path)
{
    SCdmFileStatus status;
    if (!path || !*path) {
        CDM_TRACE(cdmError, cdmIsFileDirectoryPathText);
        return CDM_PATH_INVALID;
    }
    if (stat(path, &status) < 0) {
        CDM_TRACE(cdmError, statReturnsText, path, strerror(CDM_ERRNO));
        return CDM_PATH_INVALID;
    }
    if ((status.m_mode & MODE_KIND) == MODE_FILE)
        return CDM_PATH_FILE;
    if ((status.m_mode & MODE_KIND) == MODE_DIRECTORY)
        return CDM_PATH_DIRECTORY;
    CDM_TRACE(cdmError, isNotAFileNorText, path);
    return CDM_PATH_INVALID;
}
