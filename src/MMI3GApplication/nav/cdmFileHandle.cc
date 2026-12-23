/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "cdmFileHandle.h"
#include "cdmTrace.h"

int getCdmReadRoot(SCdmFileHandle *root) __asm__("FUN_08e8becc");

extern const char cdmFileHandleReadAlignedText[] __asm__("s_0987d194");
extern const char cdmFileHandleCmpGotText[] __asm__("s_0987d2dc");
extern const char cdmFileHandleIsRootText[] __asm__("s_0987d30c");
extern const char getRootHandleFailsText[] __asm__("s_0987d354");

int getCdmFileInfo(const SCdmFileHandle *file, int *type, char *name, int size, int *length, int *attributes)
{
    if (!file || !file->m_driver)
        return CDM_INVALID_HANDLE;
    return file->m_driver->m_getInfo(file->m_driver, file, type, name, size, length, attributes);
}

int getCdmFileName(const SCdmFileHandle *file, char *name, int size)
{
    if (!file || !file->m_driver)
        return CDM_INVALID_HANDLE;
    return file->m_driver->m_getInfo(file->m_driver, file, 0, name, size, 0, 0);
}

int readCdmSectors(const SCdmFileHandle *file, long long offset, void *buffer, int length)
{
    if (!file || !file->m_driver) {
        CDM_TRACE(cdmFileFatal, cdmFileHandleReadAlignedText, CDM_INVALID_HANDLE, 0xad);
        return CDM_INVALID_HANDLE;
    }
    return file->m_driver->m_read(file->m_driver, file, offset, buffer, length);
}

int isSameCdmFile(const SCdmFileHandle *first, const SCdmFileHandle *second)
{
    if (CDM_UNLIKELY(!first || !second)) {
        CDM_TRACE(cdmFatal, cdmFileHandleCmpGotText);
        return 0;
    }
    if (first->m_medium == second->m_medium && first->m_driver == second->m_driver
        && first->m_entry == second->m_entry && first->m_first == second->m_first
        && first->m_second == second->m_second)
        return 1;
    return 0;
}

int isNavCdRoot(const SCdmFileHandle *file)
{
    SCdmFileHandle root;
    if (!file) {
        CDM_TRACE(cdmFatal, cdmFileHandleIsRootText);
        return 0;
    }
    if (getCdmReadRoot(&root)) {
        CDM_TRACE(cdmError, getRootHandleFailsText);
        return 0;
    }
    if (isSameCdmFile(file, &root))
        return 1;
    return 0;
}
