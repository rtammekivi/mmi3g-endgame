/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: stricmp=0x0804a764 */
#include "cdmDriver.h"
#include "cdmTrace.h"

enum { SEARCH_EXACT, SEARCH_PATTERN, SEARCH_ANY_CASE = 3, NAME_SIZE = 24 };

extern "C" int stricmp(const char *first, const char *second);
int compareFilename(const char *pattern, const char *name) __asm__("FUN_08e992c4");
int searchCdmFile(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
    __asm__("FUN_08e9ba24");

extern const char unsupportedSearchOptionDsmFileText[] __asm__("s_0987e5f4");
extern const char cdmFileHandleGetFilenameText[] __asm__("s_0987e634");

int searchCdmFile(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
{
    char current[NAME_SIZE];
    int (*compare)(const char *, const char *);
    if (!driver)
        return CDM_FAILED;
    if (CDM_UNLIKELY(!iterator || !file))
        return CDM_INVALID_PARAMETER;
    switch (mode) {
    case SEARCH_PATTERN:
        compare = compareFilename;
        break;
    case SEARCH_EXACT:
    case SEARCH_ANY_CASE:
        compare = stricmp;
        break;
    default:
        CDM_TRACE(cdmError, unsupportedSearchOptionDsmFileText, mode);
        return CDM_FAILED;
    }
    int result;
    do {
        result = driver->m_getNext(driver, iterator, file);
        if (result)
            break;
        result = driver->m_getInfo(driver, file, 0, current, sizeof(current), 0, 0);
        if (result) {
            CDM_TRACE(cdmError, cdmFileHandleGetFilenameText, result);
            return result;
        }
    } while (name && compare(name, current));
    return result;
}
