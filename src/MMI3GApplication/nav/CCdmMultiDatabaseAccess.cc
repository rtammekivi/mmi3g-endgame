/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 _ZN23CCdmMultiDatabaseAccessC1Ev=0x08e916c0 _ZN17CCdmDatabaseFilesC1Ev=0x08e93a8c */
#include "CCdmMultiDatabaseAccess.h"
#include "cdmTrace.h"

extern "C" unsigned int strlen(const char *text);

extern const char rewindDirectoryIteratorCalledWithText[] __asm__("s_09879f80");
extern const char driverInIteratorDoesnotCorrespondText[] __asm__("s_09879fb8");
extern const char handleNULLText[] __asm__("s_09879fe8");
extern const char multiDatabaseAccessConfiguredButText[] __asm__("s_0987a06c");
extern const char getDriverStateText[] __asm__("s_0987a204");
extern const char invalidStartLenText[] __asm__("s_0987a0b8");
extern const char readAlignedHandleZeroText[] __asm__("s_0987a148");
extern const char readFailedDiscChangeText[] __asm__("s_0987a17c");
extern const char pcFileNotOpenText[] __asm__("s_0987a1a8");
extern const char readingCanceledText[] __asm__("s_0987a1bc");
extern const char readFromDatabaseFailedText[] __asm__("s_0987a1e4");
extern SCdmDriver multiDatabaseDriver __asm__("d_09d1cc68");
extern int lastStateCheck __asm__("d_09a5bc34");

CCdmMultiDatabaseAccess::CCdmMultiDatabaseAccess()
    : m_isReady(0), m_count(0), m_imageType(0), m_imageModes(0)
{
    m_state.reset();
}

int CCdmMultiDatabaseAccess::rewind(SCdmDriver *driver, SCdmDirectoryIterator *iterator)
{
    if (CDM_UNLIKELY(!driver || !iterator)) {
        CDM_TRACE(cdmFatal, rewindDirectoryIteratorCalledWithText);
        return CDM_INVALID_HANDLE;
    }
    if (driver != iterator->m_driver) {
        CDM_TRACE(cdmError, driverInIteratorDoesnotCorrespondText);
        return CDM_INVALID_HANDLE;
    }
    if (getHandleType(driver, &iterator->m_directory) != CDM_HANDLE_DIRECTORY)
        return CDM_MEDIUM_CHANGED;
    iterator->m_position = -1;
    return 0;
}

int CCdmMultiDatabaseAccess::openRoot(SCdmDriver *driver, SCdmFileHandle *root)
{
    int result = 0;
    if (CDM_UNLIKELY(!root || !driver)) {
        CDM_TRACE(cdmFileFatal, handleNULLText, -21, 431);
        return CDM_INVALID_HANDLE;
    }
    if (m_state.m_state <= 1u) {
        result = -1;
    } else {
        driver->m_data.m_entries = m_files.getCount();
        root->m_medium = m_state.m_changes;
        root->m_driver = driver;
        if (m_files.getKind() == 2)
            root->m_entry = 1;
        else if (m_files.getKind() == 1)
            root->m_entry = 2;
    }
    return result;
}

int CCdmMultiDatabaseAccess::init(int isForced)
{
    if (!isReady() || isForced == 1) {
        m_files.reset(0);
        if (m_files.getCount() == 0 || !m_files.isOpen()) {
            const char *iniFile = m_files.getIniFile();
            if (iniFile)
                m_files.readIniFile(iniFile);
            m_files.openFiles();
        }
    }
    if (m_files.getKind() != 0 && m_files.getKind() != 1 && m_files.getKind() != 2)
        return 0;
    m_count = m_files.getCount();
    if (m_files.getKind() != 0 && m_files.getKind() != 1 && m_files.getKind() != 2) {
        CDM_TRACE(cdmInfo, multiDatabaseAccessConfiguredButText, m_files.getKind());
    } else {
        if (isForced != 1)
            m_state.reset();
    m_imageType = m_files.getImageType();
    m_imageModes = m_files.getImageModes();
    m_isReady = 1;
    }
    return 1;
}

SCdmDriver *getMultiDatabaseDriver()
{
    SCdmDriver *driver = &multiDatabaseDriver;
    driver->m_getProperties = getMultiDatabaseProperties;
    driver->m_update = updateMultiDatabase;
    driver->m_openRoot = openMultiDatabaseRoot;
    driver->m_openFile = openMultiDatabaseRoot;
    driver->m_getHandleType = getMultiDatabaseHandleType;
    driver->m_getInfo = getMultiDatabaseInfo;
    driver->m_getParent = getMultiDatabaseParent;
    driver->m_rewind = rewindMultiDatabase;
    driver->m_getNext = getNextMultiDatabase;
    driver->m_read = readMultiDatabase;
    driver->m_eject = ejectMultiDatabase;
    driver->m_cancel = cancelMultiDatabase;
    driver->m_getState = getMultiDatabaseState;
    driver->m_checkReadability = checkMultiDatabaseReadability;
    driver->m_search = searchCdmFile;
    CCdmMultiDatabaseAccess *access = getMultiDatabaseAccess();
    if (!access->init(0))
        return 0;
    multiDatabaseDriver.m_data.m_entries = access->m_count;
    return &multiDatabaseDriver;
}

int CCdmMultiDatabaseAccess::getInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size,
    int *length, int *attributes)
{
    int result = 0;
    if (!file)
        return CDM_INVALID_HANDLE;
    if (type)
        *type = 0;
    if (CDM_UNLIKELY(name && size))
        *name = 0;
    if (length)
        *length = 0;
    if (attributes)
        *attributes = 0;
    int handleType = getHandleType(driver, file);
    if (type)
        *type = handleType;
    switch (handleType) {
    case CDM_HANDLE_INVALID:
        result = CDM_FAILED;
        break;
    case CDM_HANDLE_DIRECTORY:
        break;
    case CDM_HANDLE_FILE:
        if (name) {
            const char *fileName = m_files.getName(file->m_first);
            result = copyCdmText(name, fileName, size, strlen(fileName));
        }
        if (length)
            *length = m_files.getSize(file->m_first);
        break;
    default:
        result = CDM_INTERNAL_ERROR;
        break;
    }
    return result;
}

int getMultiDatabaseInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes)
{
    return getMultiDatabaseAccess()->getInfo(driver, file, type, name, size, length, attributes);
}

int CCdmMultiDatabaseAccess::getParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
{
    clearCdmFileHandle(parent, 0);
    return getHandleType(driver, file) == CDM_HANDLE_FILE ? CDM_NO_ENTRY : CDM_FAILED;
}

int CCdmMultiDatabaseAccess::read(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, int length)
{
    if (CDM_UNLIKELY(offset < 0 || !length)) {
        CDM_TRACE(cdmFileFatal, invalidStartLenText, -22, 721, offset, length);
        return -22;
    }
    if (!file) {
        CDM_TRACE(cdmError, readAlignedHandleZeroText);
        return CDM_INVALID_HANDLE;
    }
    if (file->m_medium != m_state.m_changes) {
        CDM_TRACE(cdmInfo, readFailedDiscChangeText);
        return -101;
    }
    if (!m_files.isOpen()) {
        CDM_TRACE(cdmError, pcFileNotOpenText);
        return CDM_FAILED;
    }
    if (m_state.m_isCanceled) {
        CDM_TRACE(cdmInfo, readingCanceledText);
        m_state.m_isCanceled = 0;
        return -105;
    }
    if (buffer) {
        int result = m_files.read(offset, 0, buffer, length, file->m_first);
        if (result) {
            CDM_TRACE(cdmError, readFromDatabaseFailedText, result);
            return result;
        }
    }
    m_state.m_isCanceled = 0;
    return 0;
}

int readMultiDatabase(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
{
    return getMultiDatabaseAccess()->read(driver, file, offset, buffer, length);
}

void CCdmMultiDatabaseAccess::getState(SCdmDriver *driver, SCdmDriverState *state)
{
    int isValid = 1;
    if (lastStateCheck == 0 || getTicks() - lastStateCheck > 100) {
        if (!m_files.isOpen()) {
            const char *iniFile = m_files.getIniFile();
            if (iniFile && m_files.readIniFile(iniFile) < 0)
                isValid = 0;
            if (m_files.openFiles() > 0) {
                int locked = lockCdm(&m_state.m_lock, getDriverStateText);
                if (m_state.m_state == SCdmDatabaseState::NO_MEDIUM)
                    m_state.m_changes++;
                m_state.m_state = SCdmDatabaseState::READY;
                if (locked >= 0)
                    unlockCdm(&m_state.m_lock, getDriverStateText);
                init(1);
            } else {
                int locked = lockCdm(&m_state.m_lock, getDriverStateText);
                if (m_state.m_state != SCdmDatabaseState::NO_MEDIUM)
                    m_state.m_changes++;
                m_state.m_state = SCdmDatabaseState::NO_MEDIUM;
                if (locked >= 0)
                    unlockCdm(&m_state.m_lock, getDriverStateText);
                isValid = 1;
            }
        }
        if (isValid == 1) {
            if (!m_files.areFilesReadable()) {
                m_files.closeFiles();
                int locked = lockCdm(&m_state.m_lock, getDriverStateText);
                if (m_state.m_state == SCdmDatabaseState::READY)
                    m_state.m_changes++;
                m_state.m_state = SCdmDatabaseState::NO_MEDIUM;
                if (locked >= 0)
                    unlockCdm(&m_state.m_lock, getDriverStateText);
                init(1);
            } else if (m_state.m_state != SCdmDatabaseState::READY) {
                int locked = lockCdm(&m_state.m_lock, getDriverStateText);
                m_state.m_state = SCdmDatabaseState::READY;
                if (locked >= 0)
                    unlockCdm(&m_state.m_lock, getDriverStateText);
            }
        }
    }
    if (state) {
        state->m_state = m_state.m_state;
        state->m_medium = m_state.m_medium;
        state->m_isChecked = m_files.checkReadability();
    }
}
