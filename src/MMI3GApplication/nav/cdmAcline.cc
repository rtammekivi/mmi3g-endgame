/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 strtol=0x0804a400 */
#include "cdmFileHandle.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

struct SCdmFileSearch {
    SCdmDirectoryIterator m_iterator;
};

struct SCdmDriverNames {
    const char *m_names[4];
};

extern "C" long strtol(const char *text, char **end, int base);
int openCdmDirectory(SCdmFileSearch *search, const SCdmFileHandle *file) __asm__("FUN_08e8c9e4");
int openNavCdDirectory(SCdmFileSearch *search, int disc) __asm__("FUN_08e8bfcc");
void setCdmPattern(SCdmFileSearch *search, const char *pattern) __asm__("FUN_08e8c4f0");
int findNextCdmFile(SCdmFileSearch *search, char *name, int size) __asm__("FUN_08e8c790");
int getCdmDirectRoot(SCdmFileHandle *root) __asm__("FUN_08e8bf1c");
const char *enableCdmTrace(const char *command) __asm__("FUN_08e99f2c");
const char *findNavCdFile(const char *pattern, int disc) __asm__("FUN_08e99fa8");
const char *showCdmDriver(const char *command) __asm__("FUN_08e9a06c");

extern bool isCdmDebugEnabled __asm__("d_09a5bc46");
extern SCdmFileSearch navCdSearch __asm__("d_09d1f780");
extern char navCdFileName[24] __asm__("d_09d1f7b4");
extern SCdmFileSearch directSearch __asm__("d_09d1f7cc");
extern char directFileName[24] __asm__("d_09d1f800");
extern const SCdmDriverNames cdmDriverNames __asm__("d_0987d9bc");

extern const char emptyText[] __asm__("s_0987d864");
extern const char enableCDMITTraceText[] __asm__("s_0987d868");
extern const char disableAllCDMITTracesText[] __asm__("s_0987d87c");
extern const char searchForFileText[] __asm__("s_0987d898");
extern const char cdmGetDirectoryIteratorOfText[] __asm__("s_0987d8b0");
extern const char noFileFoundInDBText[] __asm__("s_0987d940");
extern const char cDMNoMoreFilesFoundText[] __asm__("s_0987d95c");
extern const char foundInDBText[] __asm__("s_0987d978");
extern const char noRootHandleForDirectText[] __asm__("s_0987d9d4");
extern const char emptyText2[] __asm__("s_0987d9cc");
extern const char cdmDirectoryIteratorInitFailedText[] __asm__("s_0987da04");
extern const char noFileFoundOnCDText[] __asm__("s_0987da8c");
extern const char foundInDBText2[] __asm__("s_0987daa8");

const char *enableCdmTrace(const char *command)
{
    if (!command)
        return emptyText;
    const char *value = command + 5;
    while (*value && !CDM_IS_DIGIT(*value))
        value++;
    if (strtol(value, 0, 0) == 1) {
        isCdmDebugEnabled = true;
        return enableCDMITTraceText;
    }
    isCdmDebugEnabled = false;
    return disableAllCDMITTracesText;
}

const char *findNavCdFile(const char *pattern, int disc)
{
    if (pattern) {
        CDM_TRACE(cdmInfo, searchForFileText, pattern);
        int result = openNavCdDirectory(&navCdSearch, disc);
        if (result) {
            short error = result;
            if (error)
                CDM_TRACE(cdmFileFatal, cdmGetDirectoryIteratorOfText, error, 0x8b);
            return 0;
        }
        setCdmPattern(&navCdSearch, pattern);
    }
    if (findNextCdmFile(&navCdSearch, navCdFileName, sizeof(navCdFileName))) {
        if (pattern)
            CDM_TRACE(cdmInfo, noFileFoundInDBText, pattern);
        else
            CDM_TRACE(cdmInfo, cDMNoMoreFilesFoundText);
        return 0;
    }
    CDM_TRACE(cdmInfo, foundInDBText, navCdFileName);
    return navCdFileName;
}

static inline void showDirectFiles()
{
    SCdmFileHandle root;
    isCdmDebugEnabled = true;
    if (getCdmDirectRoot(&root)) {
        CDM_TRACE(cdmError, noRootHandleForDirectText);
    } else {
        CDM_TRACE(cdmInfo, searchForFileText, emptyText2);
        int result = openCdmDirectory(&directSearch, &root);
        if (result) {
            short error = result;
            if (error)
                CDM_TRACE(cdmFileFatal, cdmDirectoryIteratorInitFailedText, error, 0xbf);
        } else {
            setCdmPattern(&directSearch, emptyText2);
            if (findNextCdmFile(&directSearch, directFileName, sizeof(directFileName)))
                CDM_TRACE(cdmInfo, noFileFoundOnCDText, emptyText2);
            else
                CDM_TRACE(cdmInfo, foundInDBText2, directFileName);
        }
    }
    isCdmDebugEnabled = false;
}

const char *showCdmDriver(const char *command)
{
    SCdmDriverNames names = cdmDriverNames;
    int index = 0;
    if (command) {
        const char *value = command + 7;
        while (*value && !CDM_IS_DIGIT(*value))
            value++;
        switch (strtol(value, 0, 0)) {
        case 0:
            isCdmDebugEnabled = true;
            findNavCdFile(emptyText2, 0);
            isCdmDebugEnabled = false;
            index = 1;
            break;
        case 1:
            isCdmDebugEnabled = true;
            findNavCdFile(emptyText2, 1);
            isCdmDebugEnabled = false;
            index = 2;
            break;
        default:
            showDirectFiles();
            index = 3;
            break;
        }
        isCdmDebugEnabled = false;
    }
    return names.m_names[index];
}
