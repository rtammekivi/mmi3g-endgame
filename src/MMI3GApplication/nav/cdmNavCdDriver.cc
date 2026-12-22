/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "cdmNavCdDriver.h"
#include "cdmDbInfo.h"
#include "cdmFileHandle.h"
#include "cdmLock.h"
#include "cdmNavDbDriver.h"
#include "cdmPosix.h"
#include "cdmTools.h"
#include "cdmTrace.h"

struct SCdmDirectorySearch {
    int m_isOpen;
    SCdmDirectoryIterator m_iterator;
};

int openCdmDirectory(SCdmDirectoryIterator *iterator, const SCdmFileHandle *file) __asm__("FUN_08e8c9e4");
void initCdmDirectorySearch(SCdmDirectorySearch *search) __asm__("FUN_08e8c914");
void closeCdmDirectorySearch(SCdmDirectorySearch *search) __asm__("FUN_08e8c478");
int getNextCdmFile(SCdmDirectorySearch *search, SCdmFileHandle *file) __asm__("FUN_08e8ede8");
void setCdmDirectory(SCdmDirectorySearch *search, const SCdmDirectoryIterator *iterator) __asm__("FUN_08e9899c");
void setHandleEntry(SCdmFileHandle *file, int entry) __asm__("FUN_08e981d8");
int getIteratorPosition(const SCdmDirectoryIterator *iterator) __asm__("FUN_08e981e8");
void setIteratorPosition(SCdmDirectoryIterator *iterator, int position) __asm__("FUN_08e981f8");
int getCdmFileInfo(const SCdmFileHandle *file, int *type, char *name, int size, int *length, int *attributes)
    __asm__("FUN_08e993bc");

extern SCdmLock cdmLock __asm__("d_09d1f620");

extern const char invalidFileHandleHandleNr1Text[] __asm__("s_0987ca8c");
extern const char navCdDriverInvalidFileText[] __asm__("s_0987cab4");
extern const char handleNULLText[] __asm__("s_0987cad8");
extern const char invalidFileHandleText[] __asm__("s_0987cb50");
extern const char cdmNavCdDriverFileText[] __asm__("s_0987cbd0");
extern const char ejectIgnoredText[] __asm__("s_0987cce0");
extern const char getNextEntryCalledWithText[] __asm__("s_0987cd58");
extern const char cdmNavCdDriverNewText[] __asm__("s_0987cd80");
extern const char cDHasTooManyDbText[] __asm__("s_0987ceec");
extern const char getLabelFailedText[] __asm__("s_0987cd9c");
extern const char foundDbheaderLabelText[] __asm__("s_0987ce18");
extern const char noDbinfoLabelFoundText[] __asm__("s_0987ce34");
extern const char foundDbinfoLabelText[] __asm__("s_0987ce4c");
extern const char dbdriverWithoutLabelRemovedText[] __asm__("s_0987ce64");
extern const char errorInNumOfLabelsText[] __asm__("s_0987cf70");

static inline SNavCdData *getNavCdData(SCdmDriver *driver)
{
    return (SNavCdData *)driver->m_data.m_extension;
}

int getNavCdHandleType(SCdmDriver *driver, const SCdmFileHandle *file)
{
    if (CDM_UNLIKELY(!driver || !file) || file->m_driver != driver)
        return CDM_HANDLE_INVALID;
    SNavCdData *data = getNavCdData(driver);
    if (!data->m_isValid)
        return CDM_HANDLE_INVALID;
    if (file->m_medium != data->m_medium)
        return CDM_HANDLE_INVALID;
    if (!data->m_drivers[0])
        return CDM_HANDLE_INVALID;
    if (file->m_entry >= NAV_CD_FILE_COUNT) {
        CDM_TRACE(cdmError, invalidFileHandleHandleNr1Text, file->m_entry);
        return CDM_HANDLE_INVALID;
    }
    return file->m_entry >= 0 ? CDM_HANDLE_FILE : CDM_HANDLE_DIRECTORY;
}

int getNavCdLowerFile(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *lowerFile)
{
    if (CDM_UNLIKELY(!driver || !file) || !lowerFile)
        return CDM_INVALID_HANDLE;
    SNavCdData *data = getNavCdData(driver);
    if (getNavCdHandleType(driver, file) != CDM_HANDLE_FILE) {
        CDM_TRACE(cdmInfo, navCdDriverInvalidFileText);
        return CDM_MEDIUM_CHANGED;
    }
    memcpy(lowerFile, &data->m_files[file->m_entry], sizeof(*lowerFile));
    setHandleEntry(lowerFile, file->m_first);
    return CDM_OK;
}

int openNavCdRoot(SCdmDriver *driver, SCdmFileHandle *root)
{
    if (CDM_UNLIKELY(!driver || !root)) {
        CDM_TRACE(cdmFileFatal, handleNULLText, CDM_INVALID_HANDLE, 0x8b);
        return CDM_INVALID_HANDLE;
    }
    SNavCdData *data = getNavCdData(driver);
    clearCdmFileHandle(root, driver);
    root->m_medium = data->m_medium;
    root->m_first = 0;
    root->m_entry = -1;
    if (driver->m_getHandleType(driver, root) == CDM_HANDLE_INVALID)
        return CDM_MEDIUM_CHANGED;
    return CDM_OK;
}

int getNavCdFileInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes)
{
    if (type)
        *type = CDM_HANDLE_INVALID;
    if (CDM_UNLIKELY(name && size))
        *name = 0;
    if (length)
        *length = 0;
    if (attributes)
        *attributes = 0;
    if (CDM_UNLIKELY(!driver || !file) || file->m_driver != driver)
        return CDM_INVALID_HANDLE;
    SNavCdData *data = getNavCdData(driver);
    if (!data->m_isValid)
        return CDM_MEDIUM_CHANGED;
    if (file->m_medium != data->m_medium)
        return CDM_MEDIUM_CHANGED;
    if (file->m_entry >= NAV_CD_FILE_COUNT) {
        CDM_TRACE(cdmFileFatal, invalidFileHandleText, -1, 0xf8);
        return CDM_FAILED;
    }
    if (file->m_entry >= 0) {
        if (type)
            *type = CDM_HANDLE_FILE;
        SCdmFileHandle lowerFile;
        int result = getNavCdLowerFile(driver, file, &lowerFile);
        if (result)
            return result;
        return getCdmFileInfo(&lowerFile, type, name, size, length, attributes);
    }
    if (type)
        *type = CDM_HANDLE_DIRECTORY;
    if (name)
        return copyCdmName(name, size, data->m_label, -1);
    return CDM_OK;
}

int getNavCdFileOffset(SCdmDriver *driver, const SCdmFileHandle *file, int *offset)
{
    if (CDM_UNLIKELY(!driver || !file) || file->m_driver != driver)
        return CDM_INVALID_PARAMETER;
    SNavCdData *data = getNavCdData(driver);
    if (!data->m_isValid)
        return CDM_MEDIUM_CHANGED;
    if (file->m_entry >= NAV_CD_FILE_COUNT) {
        CDM_TRACE(cdmError, cdmNavCdDriverFileText);
        return CDM_FAILED;
    }
    if (file->m_entry >= 0) {
        SCdmFileHandle lowerFile;
        int result = getNavCdLowerFile(driver, file, &lowerFile);
        if (result)
            return result;
        return getNavDbDriverFileRegion(lowerFile.m_driver, &lowerFile, offset, 0);
    }
    if (offset)
        *offset = 0;
    return CDM_OK;
}

int getNavCdPhysicalFileName(SCdmDriver *driver, const SCdmFileHandle *file, char *name, int size)
{
    if (CDM_UNLIKELY(!driver || !file) || file->m_driver != driver)
        return CDM_INVALID_PARAMETER;
    SNavCdData *data = getNavCdData(driver);
    if (!data->m_isValid)
        return CDM_MEDIUM_CHANGED;
    if (file->m_entry >= NAV_CD_FILE_COUNT) {
        CDM_TRACE(cdmError, cdmNavCdDriverFileText);
        return CDM_FAILED;
    }
    if (file->m_entry >= 0) {
        SCdmFileHandle lowerFile;
        int result = getNavCdLowerFile(driver, file, &lowerFile);
        if (result)
            return result;
        return getPhysicalDatabaseFileName(lowerFile.m_driver, &lowerFile, name, size);
    }
    return CDM_OK;
}

int searchNavCd(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
{
    if (CDM_UNLIKELY(!driver || !iterator) || !file)
        return CDM_INVALID_PARAMETER;
    SNavCdData *data = getNavCdData(driver);
    if (mode == 3 || iterator->m_position < 0)
        iterator->m_position = 0;
    for (;; iterator->m_position++, iterator->m_lowerPosition = 0) {
        if (iterator->m_position >= NAV_CD_FILE_COUNT || !data->m_drivers[iterator->m_position]) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            return CDM_NO_ENTRY;
        }
        SCdmFileHandle lowerFile;
        SCdmDirectoryIterator lowerIterator;
        int result = openCdmDirectory(&lowerIterator, &data->m_files[iterator->m_position]);
        if (result) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            return CDM_FAILED;
        }
        if (mode == 1 || mode == 2)
            lowerIterator.m_position = iterator->m_lowerPosition;
        result = data->m_drivers[iterator->m_position]->m_search(data->m_drivers[iterator->m_position], &lowerIterator,
            &lowerFile, name, mode);
        if (result == 0) {
            iterator->m_lowerPosition = getIteratorPosition(&lowerIterator);
            clearCdmFileHandle(file, driver);
            file->m_medium = iterator->m_directory.m_medium;
            file->m_entry = iterator->m_position;
            file->m_first = getHandleSecond(&lowerFile);
            return CDM_OK;
        }
    }
}

int getNavCdParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
{
    switch (getNavCdHandleType(driver, file)) {
    case CDM_HANDLE_FILE:
        return openNavCdRoot(driver, parent);
    case CDM_HANDLE_DIRECTORY:
        clearCdmFileHandle(parent, 0);
        return CDM_NO_ENTRY;
    default:
        clearCdmFileHandle(parent, 0);
        return CDM_FAILED;
    }
}

int readNavCd(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
{
    SCdmFileHandle lowerFile;
    int result = getNavCdLowerFile(driver, file, &lowerFile);
    if (result)
        return result;
    return readCdmSectors(&lowerFile, offset, buffer, length);
}

void ejectNavCd(SCdmDriver *driver, const SCdmFileHandle *file)
{
    if (!driver || !driver->m_data.m_lower)
        return;
    SNavCdData *data = getNavCdData(driver);
    if (file) {
        if (getNavCdHandleType(driver, file) == CDM_HANDLE_INVALID)
            return;
        if ((unsigned int)file->m_entry >= NAV_CD_FILE_COUNT) {
            CDM_TRACE(cdmFileError, ejectIgnoredText, -1, 0x2c9);
            return;
        }
        driver->m_data.m_lower->m_eject(driver->m_data.m_lower, &data->m_files[file->m_entry]);
    } else {
        driver->m_data.m_lower->m_eject(driver->m_data.m_lower, 0);
    }
}

int getNextNavCd(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file)
{
    if (CDM_UNLIKELY(!iterator || !file) || !driver) {
        CDM_TRACE(cdmError, getNextEntryCalledWithText);
        return CDM_INVALID_HANDLE;
    }
    SNavCdData *data = getNavCdData(driver);
    if (getNavCdHandleType(driver, &iterator->m_directory) != CDM_HANDLE_DIRECTORY)
        return CDM_MEDIUM_CHANGED;
    SCdmFileHandle lowerFile;
    SCdmDirectoryIterator lowerIterator;
    if (iterator->m_position < 0) {
        int result = openCdmDirectory(&lowerIterator, &data->m_files[iterator->m_position = 0]);
        if (result) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            return result;
        }
        iterator->m_lowerPosition = getIteratorPosition(&lowerIterator);
    }
    if (iterator->m_position >= NAV_CD_FILE_COUNT)
        return CDM_FAILED;
    for (;;) {
        SCdmDirectorySearch search;
        initCdmDirectorySearch(&search);
        int result = openCdmDirectory(&lowerIterator, &data->m_files[iterator->m_position]);
        if (result) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            closeCdmDirectorySearch(&search);
            return result;
        }
        setIteratorPosition(&lowerIterator, iterator->m_lowerPosition);
        setCdmDirectory(&search, &lowerIterator);
        result = getNextCdmFile(&search, &lowerFile);
        iterator->m_lowerPosition = getIteratorPosition(&lowerIterator);
        if (result == 0) {
            clearCdmFileHandle(file, driver);
            file->m_medium = iterator->m_directory.m_medium;
            file->m_entry = iterator->m_position;
            file->m_first = getHandleSecond(&lowerFile);
            closeCdmDirectorySearch(&search);
            return CDM_OK;
        }
        if (result != CDM_NO_ENTRY) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            closeCdmDirectorySearch(&search);
            return result;
        }
        iterator->m_position++;
        if (iterator->m_position >= NAV_CD_FILE_COUNT || !data->m_drivers[iterator->m_position]) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            closeCdmDirectorySearch(&search);
            return CDM_NO_ENTRY;
        }
        result = openCdmDirectory(&lowerIterator, &data->m_files[iterator->m_position]);
        if (result) {
            iterator->m_position = NAV_CD_FILE_COUNT;
            closeCdmDirectorySearch(&search);
            return result;
        }
        iterator->m_lowerPosition = getIteratorPosition(&lowerIterator);
        closeCdmDirectorySearch(&search);
    }
}

void clearNavCd(SCdmDriver *driver)
{
    if (!driver)
        return;
    SNavCdData *data = getNavCdData(driver);
    data->m_isValid = false;
    data->m_label[0] = 0;
    for (int i = 0; i < NAV_CD_FILE_COUNT; i++) {
        data->m_drivers[i] = 0;
        clearCdmFileHandle(&data->m_files[i], 0);
    }
    data->m_medium++;
}

void initNavCdDriver(SCdmDriver *driver, SNavCdData *data, SCdmDriver *lower, int disc)
{
    memset(driver, 0, sizeof(*driver));
    driver->m_getName = getNavCdDriverName;
    driver->m_update = updateNavCdDriver;
    driver->m_openRoot = openNavCdRoot;
    driver->m_getHandleType = getNavCdHandleType;
    driver->m_getInfo = getNavCdFileInfo;
    driver->m_getParent = getNavCdParent;
    driver->m_rewind = rewindNavCd;
    driver->m_getNext = getNextNavCd;
    driver->m_read = readNavCd;
    driver->m_eject = ejectNavCd;
    driver->m_cancel = cancelNavCd;
    driver->m_getState = getNavCdState;
    driver->m_checkReadability = checkNavCdReadability;
    driver->m_search = searchNavCd;
    driver->m_data.m_lower = lower;
    driver->m_data.m_extension = data;
    data->m_medium = 0;
    data->m_disc = disc;
    clearNavCd(driver);
}

void loadNavCd(SCdmDriver *driver)
{
    int count;
    int headerLabels = 0;
    int infoLabels = 0;
    if (!driver)
        return;
    SNavCdData *data = getNavCdData(driver);
    int locked = lockCdm(&cdmLock, cdmNavCdDriverNewText);
    clearNavCd(driver);
    count = 0;
    char label[64];
    for (SCdmDriver *navDb = getFirstNavDbDriver(); navDb; navDb = getNextNavDbDriver(navDb)) {
        if (isNavDbOnDisc(navDb, data->m_disc)) {
            if (count >= NAV_CD_FILE_COUNT) {
                CDM_TRACE(cdmFileFatal, cDHasTooManyDbText, -1, 0x37e);
                break;
            }
            data->m_drivers[count] = navDb;
            navDb->m_openRoot(navDb, &data->m_files[count]);
            count++;
            int result = getNavDbHeaderLabel(navDb, label, sizeof(label));
            if (result) {
                short error = result;
                if (error)
                    CDM_TRACE(cdmFileFatal, getLabelFailedText, error, 0x396);
            } else {
                CDM_TRACE(cdmInfo, foundDbheaderLabelText, label);
                headerLabels++;
                if (!data->m_label[0])
                    copyCdmName(data->m_label, sizeof(data->m_label), label, -1);
            }
            if (getNavDbInfoLabel(navDb, label, sizeof(label))) {
                CDM_TRACE(cdmInfo, noDbinfoLabelFoundText);
            } else {
                CDM_TRACE(cdmInfo, foundDbinfoLabelText, label);
                infoLabels++;
                copyCdmName(data->m_label, sizeof(data->m_label), label, -1);
            }
        }
    }
    data->m_isValid = true;
    if (locked >= 0)
        unlockCdm(&cdmLock, cdmNavCdDriverNewText);
    if (!(headerLabels | infoLabels)) {
        if (data->m_drivers[0]) {
            CDM_TRACE(cdmFileFatal, dbdriverWithoutLabelRemovedText, CDM_INTERNAL_ERROR, 0x3c4);
            clearNavCd(driver);
        }
    } else if (infoLabels != 1 && CDM_LIKELY(infoLabels || headerLabels != 1)) {
        CDM_TRACE(cdmFileFatal, errorInNumOfLabelsText, -1, 0x3d3, headerLabels, infoLabels);
    }
}

int getNextNavCdInfo(SCdmDriver *driver, SCdmDbInfoIterator *iterator, char *text, int size)
{
    int isNew = 0;
    if (CDM_UNLIKELY(!driver || !iterator))
        return CDM_INVALID_HANDLE;
    SNavCdData *data = getNavCdData(driver);
    if (iterator->m_entry < 0) {
        iterator->m_entry = 0;
        isNew = 1;
    }
    for (;;) {
        if (iterator->m_entry >= NAV_CD_FILE_COUNT)
            return CDM_NO_ENTRY;
        SCdmDriver *navDb = data->m_drivers[iterator->m_entry];
        if (!navDb) {
            iterator->m_entry++;
            isNew = 1;
            continue;
        }
        if (isNew) {
            rewindNavDbInfo(navDb, iterator);
            isNew = 0;
            continue;
        }
        int result = getNextNavDbInfo(navDb, iterator, text, size);
        if (result != CDM_NO_ENTRY)
            return result;
        iterator->m_entry++;
        isNew = 1;
    }
}
