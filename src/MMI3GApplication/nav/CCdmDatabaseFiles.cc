/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 _ZN23CCdmOSDirectoryIteratorC1EPKc=0x08e9a6e0 close=0x0804d12c lseek64=0x0804cc24 memchr=0x0804ac6c memmove=0x0804929c memset=0x0804b7cc open=0x0804cc5c open64=0x0804b9a8 read=0x0804af98 strchr=0x0804ce00 strcmp=0x0804bcd4 strcpy=0x08048cd0 strerror=0x080491bc stricmp=0x0804a764 strlen=0x0804cc08 strnicmp=0x0804c2bc strrchr=0x0804a550 */
#include "CCdmDatabaseFiles.h"
#include "CCdmJobManager.h"
#include "CCdmOSDirectoryIterator.h"
#include "cdmFiles.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

struct SCdmSettings {
    int m_0[2];
    int m_region;
};

enum {
    REGION_EUROPE = 1,
    REGION_AMERICA = 2
};

struct SIniLines {
    enum { SIZE = 0x400 };

    char m_data[SIZE];
    char *m_position;
    unsigned int m_length;
};

class CCdmDeviceState;

extern const SCdmSettings *const cdmSettings __asm__("d_09874968");
extern SIniLines iniLines __asm__("d_09d1d7c8");
extern int isImageSupported __asm__("d_09d1d7c4");
extern const char *const imageExtensions[] __asm__("d_0987b4e8");
extern const char cdmOpen64ReturnsErrnoText[] __asm__("s_0987b200");
extern const char cdmLseek64ErrorText[] __asm__("s_0987b224");
extern const char eCEText[] __asm__("s_0987ae74");
extern const char uSAText[] __asm__("s_0987ae78");
extern const char systemSignalsAnErrorWhileText[] __asm__("s_0987ae7c");
extern const char theErrnoIsText[] __asm__("s_0987aebc");
extern const char theReasonMightBeAText[] __asm__("s_0987aed4");
extern const char closeFileText[] __asm__("s_0987af14");
extern const char getDatabasesFromIniFileCanTOpenIniText[] __asm__("s_0987af24");
extern const char aUDIMMI3GText[] __asm__("s_0987af68");
extern const char aNYText[] __asm__("s_0987af74");
extern const char getDatabasesFromDirectoriesInvalidPathText[] __asm__("s_0987af78");
extern const char noFilesInDirectoryFoundText[] __asm__("s_0987afa4");
extern const char cdmGetDbFromDirectoriesText[] __asm__("s_0987afc8");
extern const char c2dText[] __asm__("s_0987aff4");
extern const char addDirectoryFiles2ListFoundFileText[] __asm__("s_0987b0b4");
extern const char addDirectoryFiles2ListIgnoreFileText[] __asm__("s_0987b0dc");
extern const char canTAddFilesFromText[] __asm__("s_0987b104");
extern const char removeEntryFromListIdxOutOfBoundsText[] __asm__("s_0987b144");
extern const char removeEntryFromListNumberOfDatabasesOutText[] __asm__("s_0987b174");
extern const char removeDirectoryFromListAndText[] __asm__("s_0987b1c8");
extern const char couldNotOpenFileText[] __asm__("s_0987b1b0");
extern const char openedFileFdSizeText[] __asm__("s_0987b248");
extern const char setDatabaseNameNameIs0Text[] __asm__("s_0987b26c");
extern const char cannotSetDbNameBecauseText[] __asm__("s_0987b288");
extern const char setDatabaseNameNameIsNotAText[] __asm__("s_0987b2b8");
extern const char setDatabaseNameNameIsTooLongText[] __asm__("s_0987b2ec");
extern const char setDatabaseNameFileNameIsInvalidText[] __asm__("s_0987b310");
extern const char checkDatabaseReadableStartDatabaseReadabilyCheckText[] __asm__("s_0987b338");
extern const char checkDatabaseReadableReturnsErrorWhenReadingText[] __asm__("s_0987b374");
extern const char checkDatabaseReadableNoReadErrorExistentText[] __asm__("s_0987b3b4");
extern const char checkDatabaseReadableReadErrorExistentCheckText[] __asm__("s_0987b3fc");
extern const char readFromFileHandleFailedText[] __asm__("s_0987b440");
extern const char returnsErrorText[] __asm__("s_0987b474");
extern const char sysRead64Text[] __asm__("s_0987b48c");
extern const char readsBytesInsteadOfText[] __asm__("s_0987b49c");
extern const char readFailsFiveTimesDiskText[] __asm__("s_0987b4c0");

int isInNameList(const char *name, const char *const *patterns) __asm__("FUN_08e90364");
int isDatabaseName(const char *name) __asm__("FUN_08e903b8");
int isDatabasePath(const char *path) __asm__("FUN_08e90488");
int navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int matchIniLine(const char *line, const char *key, char *value, unsigned int size) __asm__("FUN_08e936c4");
CCdmDeviceState *getDeviceState() __asm__("FUN_08e8c020");
ECdmUser getActiveUser(CCdmJobManager *manager) __asm__("FUN_08e93448");
int isUserCanceled(CCdmDeviceState *state, ECdmUser user) __asm__("FUN_08e8cc44");

static inline const char *getExtension(const char *path)
{
    const char *extension = strrchr(path, '.');
    if (extension && !CDM_IS_LETTER(extension[1]) && !CDM_IS_DIGIT(extension[1]))
        extension = 0;
    return extension;
}

static inline int openCdmFile(const char *path)
{
    if (!path)
        return -1;
    lockReader();
    CDM_ERRNO = 0;
    int file = open64(path, 0x8000);
    unlockReader();
    if (file < 0)
        CDM_TRACE(cdmError, cdmOpen64ReturnsErrnoText, path, strerror(CDM_ERRNO));
    return file;
}

static inline long long seekCdmFile(int file, long long offset, int origin)
{
    CDM_ERRNO = 0;
    long long result = lseek64(file, offset, origin);
    int error = CDM_ERRNO;
    if (result < 0)
        CDM_TRACE(cdmError, cdmLseek64ErrorText, file, offset, origin, strerror(error));
    return result;
}

static inline char *readIniLine(int file)
{
    for (;;) {
        if (!iniLines.m_position) {
            int length = read(file, iniLines.m_data, SIniLines::SIZE);
            if (length <= 0)
                return 0;
            iniLines.m_length = length;
            iniLines.m_position = iniLines.m_data;
        }
        if (iniLines.m_position != iniLines.m_data) {
            iniLines.m_length = iniLines.m_length - (iniLines.m_position - iniLines.m_data);
            if (iniLines.m_length) {
                memmove(iniLines.m_data, iniLines.m_position, iniLines.m_length);
                iniLines.m_position = iniLines.m_data;
            } else {
                iniLines.m_position = 0;
                continue;
            }
        }
        char *end = (char *)memchr(iniLines.m_data, '\n', iniLines.m_length);
        if (end) {
            *end = 0;
            iniLines.m_position = end + 1;
            return iniLines.m_data;
        }
        if (iniLines.m_length < SIniLines::SIZE) {
            int length = read(file, iniLines.m_data + iniLines.m_length, SIniLines::SIZE - iniLines.m_length);
            if (length < 0)
                return 0;
            if (length == 0) {
                iniLines.m_data[iniLines.m_length] = '\n';
                length = 1;
            }
            iniLines.m_length += length;
        } else {
            iniLines.m_position = 0;
            iniLines.m_length = 0;
            return iniLines.m_data;
        }
    }
}

int matchIniLine(const char *line, const char *key, char *value, unsigned int size)
{
    if (line) {
        int length = key ? strlen(key) : 0;
        if (strnicmp(line, key, length) != 0)
            return 0;
        line += length;
        if (*line == '.') {
            switch (cdmSettings->m_region) {
            case REGION_EUROPE:
                if (strnicmp(line + 1, eCEText, 3) != 0)
                    return 0;
                line += 4;
                break;
            case REGION_AMERICA:
                if (strnicmp(line + 1, uSAText, 3) != 0)
                    return 0;
                line += 4;
                break;
            default:
                return 0;
            }
        }
        while (*line != ':') {
            if (!CDM_IS_SPACE(*line))
                return 0;
            line++;
        }
        const char *text = line + 1;
        if (CDM_UNLIKELY(value && text)) {
            char *end = value;
            while (isSpace(*text))
                text++;
            while (*text && (unsigned int)(end - value) < size)
                *end++ = *text++;
            while (end > value && isSpace(end[-1]))
                end--;
            *end = 0;
        }
        return 1;
    }
    return 0;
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

static inline int isIniLine(const char *line, const char *key, char *value, unsigned int size)
{
    if (matchIniLine(line, key, value, size))
        return 1;
    return 0;
}

int CCdmDatabaseFiles::readIniFile(const char *iniFile)
{
    int kind = 0;
    CDM_ERRNO = 0;
    lockReader();
    int file = open(iniFile, 0);
    unlockReader();
    if (file == -1) {
        CDM_TRACE(cdmError, getDatabasesFromIniFileCanTOpenIniText, iniFile, strerror(CDM_ERRNO));
        sleepTicks(20);
        return -1;
    }
    memset(&iniLines, 0, sizeof(iniLines));
    int count = 0;
    char *line;
    while ((line = readIniLine(file))) {
        while (isSpace(*line))
            line++;
        switch (*line) {
        case 0:
        case '!':
        case '#':
        case ';':
            continue;
        case '/':
            if (line[2] == '/')
                continue;
        }
        if (isIniLine(line, aUDIMMI3GText, m_files[count].m_name, NAME_SIZE)) {
            if (kind == 1) {
                reset(1);
                count = 0;
                isIniLine(line, aUDIMMI3GText, m_files[0].m_name, NAME_SIZE);
            }
            count++;
            kind = 2;
        } else if (!(kind == 2)) {
            if (isIniLine(line, aNYText, m_files[count].m_name, NAME_SIZE)) {
                count++;
                kind = 1;
            }
        }
    }
    m_count = count;
    ::close(file);
    return count;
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

int CCdmDatabaseFiles::openFiles()
{
    int i;
    const char *name;
    if (getCdmJobManager()->m_queue.isPending())
        return m_count;
    if (m_count > 0 && m_count <= MAX_FILES) {
        for (i = 0; i < m_count; i++) {
            name = m_files[i].m_name;
            if (getCdmPathType(name) == CDM_PATH_DIRECTORY) {
                CDM_TRACE(cdmInfo, removeDirectoryFromListAndText, name);
                removeFile(i);
                addDirectoryFiles(m_files[i].m_name);
            }
        }
        if (checkConsistency() == 1) {
            switch (m_kind) {
            case KIND_SINGLE:
            case KIND_MULTIPLE:
            case KIND_IMAGE:
                for (i = 0; i < m_count; i++) {
                    m_files[i].m_size = -1;
                    name = m_files[i].m_name;
                    m_files[i].m_file = openCdmFile(name);
                    if (m_files[i].m_file == -1) {
                        CDM_TRACE(cdmError, couldNotOpenFileText, m_files[i].m_name);
                        sleepTicks(50);
                        return -1;
                    }
                    SFile *file = &m_files[i];
                    updateSize(file);
                    file->m_size = seekCdmFile(m_files[i].m_file, 0, 2);
                    readCdmFile(m_files[i].m_file, &m_files[i].m_region, REGION_SIZE, REGION_OFFSET);
                    CDM_TRACE(cdmInfo, openedFileFdSizeText, m_files[i].m_name, m_files[i].m_file, m_files[i].m_size);
                }
                break;
            }
        }
    }
    m_current = -1;
    return m_count;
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

int CCdmDatabaseFiles::read(long long offset, int start, void *buffer, int length, int index)
{
    int result;
    int retries;
    int file = m_files[index].m_file;
    if (file == -1) {
        CDM_TRACE(cdmError, readFromFileHandleFailedText);
        return -101;
    }
    long long position = offset + start;
    retries = 4;
    do {
        lockReader();
        long long count = readCdmDevice(file, buffer, length, m_files[index].m_changeTime, position);
        unlockReader();
        if (count < 0) {
            navTrace(cdmError, returnsErrorText, sysRead64Text, count);
            if (isDiskFailure() == 1) {
                result = -1;
            } else {
                result = -101;
                break;
            }
        } else if ((int)count != length) {
            CDM_TRACE(cdmError, readsBytesInsteadOfText, sysRead64Text, (int)count, length);
            result = -1;
        } else {
            result = 0;
            break;
        }
    } while (retries-- > 0);
    if (CDM_UNLIKELY(result != 0 && result != -101)) {
        CCdmJobManager *manager = getCdmJobManager();
        if (!isUserCanceled(getDeviceState(), getActiveUser(manager))) {
            m_files[index].m_failTime = getTicks();
            m_current = index;
        }
        CDM_TRACE(cdmFatal, readFailsFiveTimesDiskText);
        return result;
    }
    m_files[index].m_failTime = 0;
    if (index == m_current)
        m_current = -1;
    return result;
}
