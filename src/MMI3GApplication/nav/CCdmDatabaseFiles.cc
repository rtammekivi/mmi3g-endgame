/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 _ZN23CCdmOSDirectoryIteratorC1EPKc=0x08e9a6e0 close=0x0804d12c lseek64=0x0804cc24 memchr=0x0804ac6c memmove=0x0804929c memset=0x0804b7cc open=0x0804cc5c open64=0x0804b9a8 read=0x0804af98 strchr=0x0804ce00 strcmp=0x0804bcd4 strcpy=0x08048cd0 strerror=0x080491bc stricmp=0x0804a764 strlen=0x0804cc08 strnicmp=0x0804c2bc strrchr=0x0804a550 */
#include "CCdmDatabaseFiles.h"
#include "CCdmJobManager.h"
#include "CCdmOSDirectoryIterator.h"
#include "cdmFiles.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

extern int isImageSupported __asm__("d_09d1d7c4");
extern const char systemSignalsAnErrorWhileText[] __asm__("s_0987ae7c");
extern const char theErrnoIsText[] __asm__("s_0987aebc");
extern const char theReasonMightBeAText[] __asm__("s_0987aed4");
extern const char closeFileText[] __asm__("s_0987af14");
extern const char getDatabasesFromDirectoriesInvalidPathText[] __asm__("s_0987af78");
extern const char noFilesInDirectoryFoundText[] __asm__("s_0987afa4");
extern const char cdmGetDbFromDirectoriesText[] __asm__("s_0987afc8");
extern const char c2dText[] __asm__("s_0987aff4");
extern const char addDirectoryFiles2ListFoundFileText[] __asm__("s_0987b0b4");
extern const char addDirectoryFiles2ListIgnoreFileText[] __asm__("s_0987b0dc");
extern const char canTAddFilesFromText[] __asm__("s_0987b104");
extern const char removeEntryFromListIdxOutOfBoundsText[] __asm__("s_0987b144");
extern const char removeEntryFromListNumberOfDatabasesOutText[] __asm__("s_0987b174");
extern const char setDatabaseNameNameIs0Text[] __asm__("s_0987b26c");
extern const char cannotSetDbNameBecauseText[] __asm__("s_0987b288");
extern const char setDatabaseNameNameIsNotAText[] __asm__("s_0987b2b8");
extern const char setDatabaseNameNameIsTooLongText[] __asm__("s_0987b2ec");
extern const char setDatabaseNameFileNameIsInvalidText[] __asm__("s_0987b310");
extern const char checkDatabaseReadableStartDatabaseReadabilyCheckText[] __asm__("s_0987b338");
extern const char checkDatabaseReadableReturnsErrorWhenReadingText[] __asm__("s_0987b374");
extern const char checkDatabaseReadableNoReadErrorExistentText[] __asm__("s_0987b3b4");
extern const char checkDatabaseReadableReadErrorExistentCheckText[] __asm__("s_0987b3fc");

int isDatabaseName(const char *name) __asm__("FUN_08e903b8");
int isDatabasePath(const char *path) __asm__("FUN_08e90488");
static inline const char *getExtension(const char *path)
{
    const char *extension = strrchr(path, '.');
    if (extension && !CDM_IS_LETTER(extension[1]) && !CDM_IS_DIGIT(extension[1]))
        extension = 0;
    return extension;
}

void CCdmDatabaseFiles::closeFiles()
{
    createCdmMutex(&m_mutex);
    int locked = acquireCdmMutex(&m_mutex);
    if (m_count > 0 && m_count <= MAX_FILES) {
        for (int i = 0; i < m_count; i++) {
            if (m_files[i].m_file != -1) {
                if (::close(m_files[i].m_file) == -1) {
                    CDM_TRACE(cdmInfo, systemSignalsAnErrorWhileText, m_files[i].m_name, CDM_ERRNO, strerror(CDM_ERRNO));
                    CDM_TRACE(cdmInfo, theErrnoIsText, CDM_ERRNO, strerror(CDM_ERRNO));
                    CDM_TRACE(cdmInfo, theReasonMightBeAText);
                } else {
                    CDM_TRACE(cdmInfo, closeFileText, m_files[i].m_name);
                }
                m_files[i].m_file = -1;
                m_files[i].m_size = -1;
                m_files[i].m_changeTime = 0;
            }
        }
    }
    m_current = -1;
    if (locked >= 0)
        releaseCdmMutex(&m_mutex);
}

int CCdmDatabaseFiles::isOpen()
{
    int result = 1;
    for (int i = 0; CDM_UNLIKELY(i < m_count && result == 1); i++) {
        if (m_files[i].m_file == -1) {
            closeFiles();
            result = 0;
        }
    }
    if (!m_count)
        result = 0;
    return result;
}

void CCdmDatabaseFiles::reset(int isForced)
{
    if (CDM_UNLIKELY(!m_isReset || isForced == 1)) {
        if (m_isReset == 1 && isOpen())
            closeFiles();
        createCdmMutex(&m_mutex);
        int locked = acquireCdmMutex(&m_mutex);
        memset(m_files, 0, sizeof(m_files));
        m_count = 0;
        m_isDevice = 0;
        m_kind = 0;
        for (int i = 0; i < MAX_FILES; i++) {
            m_files[i].m_file = -1;
            m_files[i].m_size = -1;
            m_files[i].m_changeTime = 0;
            m_files[i].m_name[0] = 0;
        }
        m_isReset = 1;
        if (locked >= 0)
            releaseCdmMutex(&m_mutex);
    }
}

int CCdmDatabaseFiles::addPath(const char *path)
{
    int result = -1;
    if (!path || !*path) {
        CDM_TRACE(cdmInfo, getDatabasesFromDirectoriesInvalidPathText);
        return -1;
    }
    CCdmOSDirectoryIterator iterator(path);
    int count = 0;
    const char *name = iterator.getFirstFileName();
    if (!name) {
        CDM_TRACE(cdmInfo, noFilesInDirectoryFoundText, path);
    } else {
        while (name && strlen(name) && count <= 30) {
            if (!iterator.isDirectory()) {
                CDM_TRACE(cdmInfo, cdmGetDbFromDirectoriesText, name);
                strcpy(m_files[count].m_name, name);
                count++;
            }
            name = iterator.getNextFileName();
        }
        if (count > 0) {
            m_count = result = count;
        }
    }
    return result;
}

int CCdmDatabaseFiles::getImageContainer()
{
    int result = 0;
    if (isImageSupported) {
        createCdmMutex(&m_mutex);
        acquireCdmMutex(&m_mutex);
        if (m_count == 1) {
            result = -1;
            if (m_files[0].m_name)
                if (isDatabaseName(getExtension(m_files[0].m_name)))
                    result = 0;
                else
                    result = -1;
        }
        releaseCdmMutex(&m_mutex);
    }
    return result;
}

int CCdmDatabaseFiles::getImageModes()
{
    int result = 0;
    if (isImageSupported) {
        createCdmMutex(&m_mutex);
        acquireCdmMutex(&m_mutex);
        if (m_count == 1) {
            const char *extension = getExtension(m_files[0].m_name);
            if (extension && stricmp(c2dText, extension) == 0)
                result = 0x20000;
        }
        releaseCdmMutex(&m_mutex);
    }
    return result;
}

void CCdmDatabaseFiles::addDirectoryFiles(const char *directory)
{
    if (!directory || !*directory)
        return;
    if ((unsigned int)m_count <= MAX_FILES) {
        CCdmOSDirectoryIterator iterator(directory);
        const char *name = iterator.getFirstFileName();
        if (!name) {
            CDM_TRACE(cdmInfo, noFilesInDirectoryFoundText, directory);
        } else {
            int count = m_count;
            while (name && CDM_UNLIKELY(*name && count <= 30)) {
                if (!iterator.isDirectory()) {
                    CDM_TRACE(cdmInfo, addDirectoryFiles2ListFoundFileText, name);
                    strcpy(m_files[count].m_name, name);
                    count++;
                } else {
                    CDM_TRACE(cdmInfo, addDirectoryFiles2ListIgnoreFileText, name);
                }
                name = iterator.getNextFileName();
            }
            m_count = count;
        }
    } else {
        CDM_TRACE(cdmInfo, canTAddFilesFromText, directory, m_count);
    }
    m_current = -1;
}

void CCdmDatabaseFiles::removeFile(int index)
{
    if (m_count > 0 && m_count <= MAX_FILES) {
        int last = m_count - 1;
        if (CDM_UNLIKELY(index >= 0 && index <= last)) {
            if (m_files[index].m_file != -1) {
                ::close(m_files[index].m_file);
                m_files[index].m_file = -1;
                m_files[index].m_size = -1;
                m_files[index].m_changeTime = 0;
                m_files[index].m_name[0] = 0;
            }
            if (index < last)
                memmove(&m_files[index], &m_files[index + 1], (last - index) * sizeof(SFile));
            m_count--;
        } else {
            CDM_TRACE(cdmError, removeEntryFromListIdxOutOfBoundsText, index);
        }
    } else {
        CDM_TRACE(cdmError, removeEntryFromListNumberOfDatabasesOutText, m_count);
    }
}

int CCdmDatabaseFiles::areFilesReadable()
{
    int result = 1;
    if (m_count <= 0)
        result = 0;
    createCdmMutex(&m_mutex);
    int locked = acquireCdmMutex(&m_mutex);
    if (!getCdmJobManager()->m_queue.isPending()) {
        for (int i = 0; CDM_UNLIKELY(i < m_count && result); i++) {
            if (m_files[i].m_file != -1) {
                if (!fileExists(m_files[i].m_file)) {
                    result = 0;
                    break;
                }
            } else {
                result = 0;
                break;
            }
        }
    }
    if (locked >= 0)
        releaseCdmMutex(&m_mutex);
    return result;
}

int CCdmDatabaseFiles::setDatabaseName(const char *name)
{
    if (!name || strlen(name) == 0) {
        CDM_TRACE(cdmFatal, setDatabaseNameNameIs0Text);
        return -22;
    }
    if (getIniFile()) {
        CDM_TRACE(cdmError, cannotSetDbNameBecauseText);
        return -1;
    }
    if (!isDatabasePath(name)) {
        CDM_TRACE(cdmError, setDatabaseNameNameIsNotAText);
        return -1;
    }
    if (strlen(name) > 296) {
        CDM_TRACE(cdmError, setDatabaseNameNameIsTooLongText);
        return -1;
    }
    if (getCdmPathType(name) == CDM_PATH_INVALID) {
        CDM_TRACE(cdmError, setDatabaseNameFileNameIsInvalidText);
        return -1;
    }
    if (isOpen()) {
        closeFiles();
        reset(1);
    }
    strcpy(m_files[0].m_name, name);
    m_count = 1;
    m_kind = KIND_SINGLE;
    return 0;
}

int CCdmDatabaseFiles::check(int index)
{
    long long offset = 0;
    int result = 0;
    int data = 0;
    int start = getTicks();
    CDM_TRACE(cdmInfo, checkDatabaseReadableStartDatabaseReadabilyCheckText);
    while (offset < m_files[index].m_size) {
        long long length = readCdmDevice(m_files[index].m_file, &data, 4, m_files[index].m_changeTime, offset);
        if (length < 0) {
            CDM_TRACE(cdmError, checkDatabaseReadableReturnsErrorWhenReadingText, (int)length, m_files[index].m_file);
            result = -101;
            if (isDiskFailure() == 1)
                result = -1;
            break;
        }
        if (offset == 0 && m_files[index].m_size > 4)
            offset = m_files[index].m_size - 4;
        else
            offset += 4;
    }
    if (result == 0)
        CDM_TRACE(cdmInfo, checkDatabaseReadableNoReadErrorExistentText, getTicks() - start);
    else
        CDM_TRACE(cdmError, checkDatabaseReadableReadErrorExistentCheckText, getTicks() - start);
    return result;
}

int CCdmDatabaseFiles::checkReadability()
{
    int index = m_current;
    if (index >= 0 && index < m_count) {
        if (getTicks() - m_files[index].m_failTime > 2000) {
            if (check(index) == 0) {
                m_files[index].m_failTime = 0;
                m_current = -1;
            } else {
                m_files[index].m_failTime = getTicks();
            }
        }
        return m_files[index].m_failTime;
    }
    return 0;
}
