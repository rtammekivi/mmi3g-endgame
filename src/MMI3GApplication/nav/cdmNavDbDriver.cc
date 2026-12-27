/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: bsearch=0x08049600 memset=0x0804b7cc memcpy=0x08049910 */
#include "cdmNavDbDriver.h"
#include "cdmDbInfo.h"
#include "cdmFileHandle.h"
#include "cdmNavDbMemory.h"
#include "cdmPosix.h"
#include "cdmTools.h"
#include "cdmTrace.h"

extern "C" void *bsearch(const void *key, const void *base, unsigned int count, unsigned int size,
    int (*compare)(const void *, const void *));
int compareFilename(const char *pattern, const char *name) __asm__("FUN_08e992c4");
const char *getDiscName(int disc) __asm__("FUN_08e99180");
int isRootHandleValid(const SCdmFileHandle *file) __asm__("FUN_08e99398");

#define IS_NAV_DB_INDEX(index) ((index) >= 0 && (index) < NAV_DB_COUNT)

extern const char isCdmDebugEnabled __asm__("d_09a5bc46");

extern const char navDbDriverNULLText[] __asm__("s_0987c320");
extern const char noNavDbDriverText[] __asm__("s_0987c3a0");
extern const char invalidDiscIdText[] __asm__("s_0987c41c");
extern const char invalidDriverText[] __asm__("s_0987c498");
extern const char handleNULLText[] __asm__("s_0987c510");
extern const char rootdirText[] __asm__("s_0987c588");
extern const char iteratorNULLText[] __asm__("s_0987c594");
extern const char navDbDriverInvalidFileText[] __asm__("s_0987c60c");
extern const char fileNotFoundText[] __asm__("s_0987c638");
extern const char getFileoffsetAndFilesizeFileText[] __asm__("s_0987c6b0");
extern const char physicalFileNameText[] __asm__("s_0987c6e0");
extern const char cdmNavDbDriverFileText[] __asm__("s_0987c6f4");
extern const char cdmNavDbDriverFileText2[] __asm__("s_0987c74c");
extern const char cdmNavDbDriverEjectText[] __asm__("s_0987c7a0");
extern const char foundText[] __asm__("s_0987c7cc");
extern const char dBDRVInitBeginText[] __asm__("s_0987c7d8");
extern const char dBDRVInitEndText[] __asm__("s_0987c7ec");
extern const char cdmNavDbDriverCopyText[] __asm__("s_0987c800");
extern const char navDbInfoEntryHasText[] __asm__("s_0987c83c");
extern const char copyingNavDbInfoFromText[] __asm__("s_0987c874");
extern const char cdmNavDbDriverCopyText2[] __asm__("s_0987c898");
extern const char getFileNameFailedText[] __asm__("s_0987c8ec");
extern const char discIdMaskText[] __asm__("s_0987c904");
extern const char readingHeaderText[] __asm__("s_0987c91c");
extern const char readFailedText[] __asm__("s_0987c948");
extern const char readingDirectoryText[] __asm__("s_0987c954");
extern const char dbFileIdxText[] __asm__("s_0987c984");
extern const char errorReadingText[] __asm__("s_0987c9a4");
extern const char dBDRVAddNewDiscIdText[] __asm__("s_0987ca04");
extern const char dBDRVRemoveDriversForDiscText[] __asm__("s_0987ca54");
extern const char emptyText[] __asm__("s_0987ca7c");
extern const char cdlabelText[] __asm__("s_0987ca80");

SNavDbEntry *getNavDbEntry(SCdmDriver *driver)
{
    if (!driver) {
        CDM_TRACE(cdmFileFatal, navDbDriverNULLText, -1, 0xde);
        return 0;
    }
    SNavDbEntry *entry = (SNavDbEntry *)driver->m_data.m_extension;
    if (!entry || &entry->m_driver != driver) {
        CDM_TRACE(cdmFileFatal, noNavDbDriverText, -1, 0xe4);
        return 0;
    }
    return entry;
}

int getNavDbDriverFileCount(SCdmDriver *driver)
{
    if (!driver) {
        CDM_TRACE(cdmFileFatal, navDbDriverNULLText, -1, 0xf1);
        return -1;
    }
    SNavDbEntry *entry = (SNavDbEntry *)driver->m_data.m_extension;
    if (!entry || &entry->m_driver != driver) {
        CDM_TRACE(cdmFileFatal, noNavDbDriverText, -1, 0xf9);
        return -1;
    }
    return getNavDbFileCount(entry->m_index);
}

SNavDbEntry *findUsedNavDbEntry(SNavDbEntry *entry)
{
    if (!entry)
        return 0;
    for (;;) {
        if (getNavDbDiscs(entry->m_index))
            return entry;
        if (entry->m_index >= NAV_DB_COUNT - 1)
            return 0;
        entry++;
    }
}

int getDiscMask(int disc)
{
    if (disc == -1)
        return 0;
    if (disc < 0 || disc > 1) {
        CDM_TRACE(cdmFileFatal, invalidDiscIdText, -22, 0x145, disc);
        return 0;
    }
    return 1 << disc;
}

int openNavDbRoot(SCdmDriver *driver, SCdmFileHandle *root)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x18d);
        return CDM_INVALID_HANDLE;
    }
    if (!root) {
        CDM_TRACE(cdmFileFatal, handleNULLText, CDM_INVALID_HANDLE, 0x193);
        return CDM_INVALID_HANDLE;
    }
    clearCdmFileHandle(root, driver);
    root->m_medium = getNavDbMedium(entry->m_index);
    root->m_entry = 0;
    if (root->m_medium > 0)
        return CDM_OK;
    return CDM_MEDIUM_CHANGED;
}

int getNavDbHandleType(SCdmDriver *driver, const SCdmFileHandle *file)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x1a8);
        return CDM_HANDLE_INVALID;
    }
    if (!file || file->m_driver != driver)
        return CDM_HANDLE_INVALID;
    if (file->m_medium <= 0)
        return CDM_HANDLE_INVALID;
    if (file->m_medium != getNavDbMedium(entry->m_index))
        return CDM_HANDLE_INVALID;
    if (file->m_entry > 0)
        return CDM_HANDLE_FILE;
    if (file->m_entry == 0)
        return CDM_HANDLE_DIRECTORY;
    return CDM_HANDLE_INVALID;
}

int getNavDbFileInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (type)
        *type = CDM_HANDLE_INVALID;
    if (CDM_UNLIKELY(name && size))
        *name = 0;
    if (length)
        *length = 0;
    if (attributes)
        *attributes = 0;
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x1e8);
        return CDM_INVALID_HANDLE;
    }
    if (!file || file->m_driver != driver)
        return CDM_INVALID_HANDLE;
    if (file->m_medium <= 0)
        return CDM_FAILED;
    if (file->m_medium != getNavDbMedium(entry->m_index))
        return CDM_MEDIUM_CHANGED;
    if (file->m_entry > 0) {
        int result;
        if (type)
            *type = CDM_HANDLE_FILE;
        if (CDM_UNLIKELY(name && size)) {
            result = getNavDbFileName(entry->m_index, file->m_entry, name, size);
            if (result)
                return result;
        }
        if (length) {
            result = getNavDbFileRegion(entry->m_index, file->m_entry, 0, length);
            if (result)
                return result;
        }
        if (attributes) {
            result = getNavDbFileAttributes(entry->m_index, file->m_entry, attributes);
            if (result)
                return result;
        }
        return CDM_OK;
    }
    if (file->m_entry == 0) {
        if (type)
            *type = CDM_HANDLE_DIRECTORY;
        if (CDM_UNLIKELY(name && size))
            return copyCdmName(name, size, rootdirText, -1);
        return CDM_OK;
    }
    return CDM_INVALID_HANDLE;
}

int getNavDbParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
{
    switch (getNavDbHandleType(driver, file)) {
    case CDM_HANDLE_FILE:
        return openNavDbRoot(driver, parent);
    case CDM_HANDLE_DIRECTORY:
        clearCdmFileHandle(parent, 0);
        return CDM_NO_ENTRY;
    default:
        clearCdmFileHandle(parent, 0);
        return CDM_FAILED;
    }
}

int rewindNavDb(SCdmDriver *driver, SCdmDirectoryIterator *iterator)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x286);
        return CDM_INVALID_HANDLE;
    }
    if (!iterator) {
        CDM_TRACE(cdmFileFatal, iteratorNULLText, CDM_INVALID_HANDLE, 0x28c);
        return CDM_INVALID_HANDLE;
    }
    if (getNavDbHandleType(driver, &iterator->m_directory) != CDM_HANDLE_DIRECTORY)
        return CDM_MEDIUM_CHANGED;
    iterator->m_position = 0;
    return CDM_OK;
}

int getNextNavDb(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x2a2);
        return CDM_INVALID_HANDLE;
    }
    if (!iterator) {
        CDM_TRACE(cdmFileFatal, iteratorNULLText, CDM_INVALID_HANDLE, 0x2a8);
        return CDM_INVALID_HANDLE;
    }
    if (!file) {
        CDM_TRACE(cdmFileFatal, handleNULLText, CDM_INVALID_HANDLE, 0x2ae);
        return CDM_INVALID_HANDLE;
    }
    if (getNavDbHandleType(driver, &iterator->m_directory) != CDM_HANDLE_DIRECTORY)
        return CDM_MEDIUM_CHANGED;
    iterator->m_position = getNextNavDbFile(entry->m_index, iterator->m_position);
    memcpy(file, &iterator->m_directory, sizeof(*file));
    file->m_entry = iterator->m_position;
    if (iterator->m_position <= 0)
        return CDM_NO_ENTRY;
    return CDM_OK;
}

int readNavDb(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (CDM_UNLIKELY(!entry || !file))
        return CDM_INVALID_HANDLE;
    if (getNavDbHandleType(driver, file) != CDM_HANDLE_FILE) {
        CDM_TRACE(cdmInfo, navDbDriverInvalidFileText);
        return CDM_MEDIUM_CHANGED;
    }
    int start;
    int size;
    int result = getNavDbFileRegion(entry->m_index, file->m_entry, &start, &size);
    if (result) {
        short error = result;
        if (error)
            CDM_TRACE(cdmFileFatal, fileNotFoundText, error, 0x2e0);
        return result;
    }
    return readCdmSectors(&entry->m_file, offset + start, buffer, length);
}

int getNavDbDriverFileRegion(SCdmDriver *driver, const SCdmFileHandle *file, int *start, int *size)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (start)
        *start = 0;
    if (size)
        *size = 0;
    if (CDM_UNLIKELY(!entry || !file))
        return CDM_INVALID_HANDLE;
    if (getNavDbHandleType(driver, file) != CDM_HANDLE_FILE) {
        CDM_TRACE(cdmInfo, navDbDriverInvalidFileText);
        return CDM_MEDIUM_CHANGED;
    }
    int result = getNavDbFileRegion(entry->m_index, file->m_entry, start, size);
    if (result)
        CDM_TRACE(cdmInfo, getFileoffsetAndFilesizeFileText, result);
    return result;
}

int getPhysicalDatabaseFileName(SCdmDriver *driver, const SCdmFileHandle *file, char *name, int size)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x31b);
        return CDM_INVALID_HANDLE;
    }
    if (getNavDbHandleType(driver, file) != CDM_HANDLE_FILE) {
        CDM_TRACE(cdmInfo, navDbDriverInvalidFileText);
        return CDM_MEDIUM_CHANGED;
    }
    SCdmDbInfoIterator iterator;
    int infoSize;
    initDbInfoIterator(&iterator, -1, physicalFileNameText);
    setDbInfoFlags(&iterator, 7);
    const char *info = getNavDbInfo(entry->m_index, &infoSize);
    if (!info) {
        CDM_TRACE(cdmInfo, cdmNavDbDriverFileText);
        return CDM_FAILED;
    }
    int result = searchDbInfo(info, info + infoSize, &iterator, name, size);
    if (result)
        CDM_TRACE(cdmInfo, cdmNavDbDriverFileText2, result);
    return result;
}

void ejectNavDb(SCdmDriver *driver, const SCdmFileHandle *file)
{
    if (!driver || !driver->m_data.m_lower)
        return;
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x348);
        return;
    }
    if (file) {
        if (getNavDbHandleType(driver, file) == CDM_HANDLE_INVALID) {
            CDM_TRACE(cdmInfo, cdmNavDbDriverEjectText);
            return;
        }
        driver->m_data.m_lower->m_eject(driver->m_data.m_lower, &entry->m_file);
    } else {
        driver->m_data.m_lower->m_eject(driver->m_data.m_lower, 0);
    }
}

static inline int searchLinear(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file,
    const char *name, int mode)
{
    int position = 0;
    SNavDbEntry *entry = getNavDbEntry(driver);
    int count = getNavDbDriverFileCount(driver);
    if (CDM_UNLIKELY(!iterator || !file) || CDM_UNLIKELY(!driver || !entry))
        return CDM_INVALID_PARAMETER;
    if (!name || !*name)
        return CDM_FAILED;
    if (getNavDbFilesOffset(entry->m_index) <= iterator->m_position) {
        position = (unsigned int)(iterator->m_position - getNavDbFilesOffset(entry->m_index)) / sizeof(SCdmNavDbFile);
        switch (mode) {
        case 1:
            position++;
            break;
        case 2:
            position--;
            break;
        default:
            return CDM_INVALID_PARAMETER;
        }
    }
    const SCdmNavDbFile *entries = (const SCdmNavDbFile *)(getNavDbHeader(entry->m_index)
        + getNavDbFilesOffset(entry->m_index));
    const SCdmNavDbFile *current = entries + position;
    while (__builtin_expect(position >= 0 && position < count, 1)) {
        char text[24];
        getNavDbFileText(current, text, sizeof(text));
        if (isCdmDebugEnabled)
            CDM_TRACE(cdmDebug, foundText, current->m_name);
        if (compareFilename(name, text) == 0) {
            iterator->m_position = getNavDbFilesOffset(entry->m_index) + position * sizeof(SCdmNavDbFile);
            memcpy(file, &iterator->m_directory, sizeof(*file));
            file->m_entry = iterator->m_position;
            return CDM_OK;
        }
        switch (mode) {
        case 1:
            current++;
            position++;
            break;
        case 2:
            current--;
            position--;
            break;
        default:
            return CDM_INVALID_PARAMETER;
        }
    }
    return CDM_NO_ENTRY;
}

static inline int searchSorted(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file,
    const char *name)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (CDM_UNLIKELY(!driver || !iterator) || CDM_UNLIKELY(!file || !entry))
        return CDM_INVALID_PARAMETER;
    if (!name || !*name)
        return CDM_FAILED;
    SCdmNavDbFile key;
    key.m_name = name;
    key.m_attributes = 0;
    key.m_size = 0;
    key.m_common = 0;
    key.m_extension = 0;
    key.m_sector = 0;
    const char *found = (const char *)bsearch(&key,
        getNavDbHeader(entry->m_index) + getNavDbFilesOffset(entry->m_index), getNavDbFileCount(entry->m_index),
        sizeof(SCdmNavDbFile), compareNavDbFiles);
    if (!found)
        return CDM_NO_ENTRY;
    iterator->m_position = found - getNavDbHeader(entry->m_index);
    memcpy(file, &iterator->m_directory, sizeof(*file));
    file->m_entry = iterator->m_position;
    return CDM_OK;
}

int searchNavDb(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
{
    int result = CDM_FAILED;
    switch (mode) {
    case 1:
    case 2:
        result = searchLinear(driver, iterator, file, name, mode);
        break;
    case 3:
        result = searchSorted(driver, iterator, file, name);
        break;
    }
    return result;
}

void initNavDbDrivers(SCdmDriver *lower)
{
    CDM_TRACE(cdmInfo, dBDRVInitBeginText);
    memset(navDbEntries, 0, sizeof(navDbEntries));
    for (int i = 0; i < NAV_DB_COUNT; i++) {
        navDbEntries[i].m_index = i;
        clearCdmFileHandle(&navDbEntries[i].m_file, 0);
        SCdmDriver *driver = &navDbEntries[i].m_driver;
        memset(driver, 0, sizeof(*driver));
        driver->m_getProperties = getNavDbDriverProperties;
        driver->m_update = updateNavDbDriver;
        driver->m_openRoot = openNavDbRoot;
        driver->m_getHandleType = getNavDbHandleType;
        driver->m_getInfo = getNavDbFileInfo;
        driver->m_getParent = getNavDbParent;
        driver->m_rewind = rewindNavDb;
        driver->m_getNext = getNextNavDb;
        driver->m_read = readNavDb;
        driver->m_eject = ejectNavDb;
        driver->m_cancel = cancelNavDb;
        driver->m_getState = getNavDbState;
        driver->m_checkReadability = checkNavDbReadability;
        driver->m_search = searchNavDb;
        driver->m_data.m_extension = &navDbEntries[i];
        driver->m_data.m_lower = lower;
    }
    initNavDbs();
    CDM_TRACE(cdmInfo, dBDRVInitEndText);
}

int copyNavDbEntry(int target, int source)
{
    if (CDM_UNLIKELY(IS_NAV_DB_INDEX(target) && IS_NAV_DB_INDEX(source))) {
        int copy = 0;
        if (findNavDbCopy(target, &copy))
            return CDM_FAILED;
        if (source == target) {
            CDM_TRACE(cdmInfo, cdmNavDbDriverCopyText, source, source);
            return CDM_OK;
        }
        if (copy == target && getNavDbDiscs(navDbEntries[target].m_index)
            && isRootHandleValid(&navDbEntries[target].m_file)) {
            CDM_TRACE(cdmError, navDbInfoEntryHasText, target);
            return CDM_FAILED;
        }
        CDM_TRACE(cdmInfo, copyingNavDbInfoFromText, source, target);
        navDbEntries[target].m_index = target;
        memcpy(&navDbEntries[target].m_file, &navDbEntries[source].m_file, sizeof(SCdmFileHandle));
        clearCdmFileHandle(&navDbEntries[source].m_file, 0);
        navDbEntries[source].m_index = source;
        return CDM_OK;
    }
    CDM_TRACE(cdmError, cdmNavDbDriverCopyText2, target, source);
    return CDM_INVALID_PARAMETER;
}

int loadNavDb(const SCdmFileHandle *file, int disc, int *index)
{
    char fileName[256];
    if (getCdmFileName(file, fileName, sizeof(fileName)))
        CDM_TRACE(cdmInfo, getFileNameFailedText);
    int discs = getDiscMask(disc);
    CDM_TRACE(cdmInfo, discIdMaskText, getDiscName(disc), discs);
    char *buffer = 0;
    unsigned int size = 0;
    int result = storeNavDb(&buffer, &size, discs, index, fileName);
    if (result == -104) {
        unsigned int maxSize = 2048;
        if (index && *index) {
            int fileSize;
            maxSize = 0x20000;
            getCdmFileInfo(file, 0, 0, 0, &fileSize, 0);
            if (fileSize < (int)maxSize)
                maxSize = fileSize;
        }
        if (size > maxSize)
            size = maxSize;
        CDM_TRACE(cdmInfo, readingHeaderText, size);
        if (readCdmSectors(file, 0, buffer, size)) {
            CDM_TRACE(cdmError, readFailedText);
            return -108;
        }
        result = storeNavDb(&buffer, &size, discs, index, fileName);
        if (result == -104) {
            CDM_TRACE(cdmInfo, readingDirectoryText, size);
            if (readCdmSectors(file, 0, buffer, size)) {
                CDM_TRACE(cdmError, readFailedText);
                return -108;
            }
            result = storeNavDb(&buffer, &size, discs, index, fileName);
        }
    }
    if (CDM_UNLIKELY(IS_NAV_DB_INDEX(result) && file)) {
        memcpy(&navDbEntries[result].m_file, file, sizeof(SCdmFileHandle));
        navDbEntries[result].m_index = result;
        copyNavDb(result, result);
        CDM_TRACE(cdmInfo, dbFileIdxText, result);
        return CDM_OK;
    }
    CDM_TRACE(cdmInfo, errorReadingText, result, fileName);
    if (result > NAV_DB_COUNT)
        result = CDM_INVALID_PARAMETER;
    return result;
}

static inline int isNavDbOnDiscs(int index, int discs)
{
    if (getNavDbDiscs(index) & discs)
        return 1;
    return 0;
}

int isNavDbCurrent(SCdmDriver *driver)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x5cc);
        return 0;
    }
    int otherDiscs = ~getDiscMask(0);
    if (getNavDbDiscs(entry->m_index) & otherDiscs)
        return 1;
    return 0;
}

int isNavDbOnDisc(SCdmDriver *driver, int disc)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x5e8);
        return 0;
    }
    int discs = getDiscMask(disc);
    if (getNavDbDiscs(entry->m_index) & discs)
        return 1;
    return 0;
}

void addNavDbDisc(int disc, int oldDisc)
{
    CDM_TRACE(cdmInfo, dBDRVAddNewDiscIdText, oldDisc, disc);
    int oldDiscs = getDiscMask(disc);
    int newDiscs = getDiscMask(oldDisc);
    for (int i = 0; i < NAV_DB_COUNT; i++) {
        int discs = getNavDbDiscs(i);
        if (discs & oldDiscs)
            setNavDbEntryDiscs(&navDbEntries[i], discs | newDiscs);
    }
}

void releaseNavDbDisc(int disc) __asm__("FUN_08e980d8");

void removeNavDbDisc(int disc)
{
    CDM_TRACE(cdmInfo, dBDRVRemoveDriversForDiscText, disc);
    releaseNavDbDisc(disc);
    int mask = getDiscMask(disc);
    for (int i = 0; i < NAV_DB_COUNT; i++) {
        int discs = getNavDbDiscs(i);
        if (discs & mask)
            setNavDbEntryDiscs(&navDbEntries[i], discs & ~mask);
    }
}

void countNavDbsOnDisc(int disc)
{
    int count = 0;
    int discs = getDiscMask(disc);
    for (int i = 0; i < NAV_DB_COUNT; i++)
        count += isNavDbOnDiscs(navDbEntries[i].m_index, discs);
    setNavDbDiscCount(disc, count);
}

int getNextNavDbInfo(SCdmDriver *driver, SCdmDbInfoIterator *iterator, char *text, int size)
{
    int result;
    SNavDbEntry *entry = getNavDbEntry(driver);
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x715);
        result = CDM_INVALID_HANDLE;
    } else {
        int infoSize;
        const char *info = getNavDbInfo(entry->m_index, &infoSize);
        result = searchDbInfo(info, info + infoSize, iterator, text, size);
    }
    return result;
}

int getNavDbHeaderLabel(SCdmDriver *driver, char *text, int size)
{
    SNavDbEntry *entry = getNavDbEntry(driver);
    int result = copyCdmName(text, size, emptyText, -1);
    if (CDM_UNLIKELY(result && result != -106))
        return result;
    if (!entry) {
        CDM_TRACE(cdmFileFatal, invalidDriverText, CDM_INVALID_HANDLE, 0x737);
        return CDM_INVALID_HANDLE;
    }
    return getNavDbLabel(entry->m_index, text, size);
}

int getNavDbInfoLabel(SCdmDriver *driver, char *text, int size)
{
    int result = copyCdmName(text, size, emptyText, -1);
    if (CDM_UNLIKELY(result && result != -106))
        return result;
    SCdmDbInfoIterator iterator;
    initDbInfoIterator(&iterator, -1, cdlabelText);
    setDbInfoFlags(&iterator, 3);
    if (rewindNavDbInfo(driver, &iterator))
        return CDM_NO_ENTRY;
    return getNextNavDbInfo(driver, &iterator, text, size);
}
