/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcmp=0x0804b44c memcpy=0x08049910 memmove=0x0804929c sortEntries=0x09388e40 strcpy=0x08048cd0 stricmp=0x0804a764 strlen=0x0804cc08 strncmp=0x0804b0cc strncpy=0x0804b1ac */
#include "cdmDbInfo.h"
#include "cdmFileHandle.h"
#include "cdmNavDbMemory.h"
#include "cdmPosix.h"
#include "cdmTools.h"
#include "cdmTrace.h"

enum {
    NAV_DBS = 64,
    HEADER_SIZE = 32,
    SECTOR_SIZE = 2048,
    DESCRIPTION_SIZE = 108,
    LINE_SIZE = 100,
    NAME_SIZE = 24,
    LAST_NAME_POSITION = 22,
    MAX_SHARED_NAMES = 15,
    NO_MEMORY = -20,
    TOO_SMALL = -103,
    LOAD_AGAIN = -104,
    WRONG_HEADER = -109,
    ALIGNMENT = 3
};

enum ESkipDb {
    SKIP_DB_MISSING = 1,
    SKIP_DB_FOUND,
    SKIP_DB_UPDATE
};

enum EFileExtension {
    EXTENSION_NONE,
    EXTENSION_XAC,
    EXTENSION_PREVIOUS,
    EXTENSION_OWN
};

struct SNavDbHeader {
    int m_size;
    int m_4[2];
    int m_files;
    int m_fileSize;
    char m_magic[4];
    int m_24[2];
};

struct SNavDbEntry {
    int m_offset;
    int m_size;
    char m_name[NAME_SIZE];
    int m_attributes;
};

struct SDbInfoEnd {
    char m_text[11];
};

struct SDbInfoText {
    char m_text[12];
} __attribute__((aligned(4)));

extern const SDbInfoEnd dbInfoEnd __asm__("s_0987b618");
extern const SDbInfoText dbInfoBegin __asm__("s_0987bb8c");
extern const SDbInfoText dbInfoClose __asm__("s_0987bb98");
extern const CNavTraceChannel cdmWarning __asm__("d_09a5bbf4");
extern const CNavTraceChannel cdmCritical __asm__("d_09a5bc14");
extern const short *lowerCase __asm__("d_09a610ec");

extern "C" {
int memcmp(const void *first, const void *second, unsigned int size);
void sortEntries(void *data, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
int strncmp(const char *first, const char *second, unsigned int size);
}
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
void traceMemory(const CNavTraceChannel &channel, const void *data, int size) __asm__("FUN_09388980");
void traceDbInfo(const CNavTraceChannel &channel, const void *data, int size) __asm__("FUN_08e94dbc");
void traceNavDbHeader(const CNavTraceChannel &channel, const void *data, int size) __asm__("FUN_08e94e10");
void traceComparison(const CNavTraceChannel &channel, const void *data, int size, int result) __asm__("FUN_08e94e64");
void failAssertion(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
int calcChecksum(int seed, const void *data, int size) __asm__("FUN_08e83524");
const char *describeNavDb(const void *header) __asm__("FUN_08e94fdc");
void getFreeNavDbMemory(char **buffer, unsigned int *size) __asm__("FUN_08e9505c");
void findFreeNavDbMemory(char **buffer, unsigned int *size, int *index) __asm__("FUN_08e95024");
void setNavDbData(int index, const char *data) __asm__("FUN_08e951b4");
void setNavDbFilesOffset(int index, int offset) __asm__("FUN_08e95294");
void setNavDbFileCount(int index, int count) __asm__("FUN_08e9531c");
void setNavDbInfoOffset(int index, int offset) __asm__("FUN_08e95374");
void setNavDbInfoSize(int index, int size) __asm__("FUN_08e953cc");
unsigned int getNavDbSize(int index) __asm__("FUN_08e953fc");
void setNavDbSize(int index, int size) __asm__("FUN_08e95424");
void setNavDbNamesOffset(int index, int offset) __asm__("FUN_08e95454");
void setNavDbChecksum(int index, int checksum) __asm__("FUN_08e95484");
int getLastNavDbUse() __asm__("FUN_08e954b4");
void setLastNavDbUse(int use) __asm__("FUN_08e954d4");
void setNavDbUse(int index, int use) __asm__("FUN_08e9555c");
int compareNavDbEntries(const void *first, const void *second) __asm__("FUN_08e95b94");

extern const char nobssNoDbinfosFoundGenerateText[] __asm__("s_0987bb60");
extern const char onlyByteMemoryText[] __asm__("s_0987b9e0");
extern const char cdmNavDbDriverNobssText[] __asm__("s_0987bca0");
extern const char skipDbFoundAndUsedText[] __asm__("s_0987bce4");
extern const char skipDbUpdateFoundAndText[] __asm__("s_0987bd00");
extern const char skipDbUpdateFoundAndText2[] __asm__("s_0987bd20");
extern const char cdmNavDbDriverSearchText[] __asm__("s_0987bd44");
extern const char compressFilenamesAlignmentFailsText[] __asm__("s_0987be38");
extern const char qPlatformMostdevCollectNavsubsystemText[] __asm__("s_0987be60");
extern const char filenameTruncatedToText[] __asm__("s_0987bec0");
extern const char xacText[] __asm__("s_0987bf4c");
extern const char compressFilenamesMoveAlignmentFailsText[] __asm__("s_0987bf50");
extern const char dumpDBDRVFoundDbHeaderText[] __asm__("s_0987b968");
extern const char dumpText[] __asm__("s_0987b98c");
extern const char nULLPointerText[] __asm__("s_0987b79c");
extern const char noMoreMemoryText[] __asm__("s_0987b818");
extern const char sizeText[] __asm__("s_0987b898");
extern const char fLDBText[] __asm__("s_0987b910");
extern const char dBDRVDirSeemsAlreadyBeenText[] __asm__("s_0987b918");
extern const char dbinfosNotYetLoadedText[] __asm__("s_0987b994");
extern const char dBDRVOnlyLoadedFromByteText[] __asm__("s_0987b9ac");
extern const char oopsCanGetEnoughMemoryText[] __asm__("s_0987ba6c");
extern const char dbinfo00Text[] __asm__("s_0987bb0c");
extern const char cdmNavDbDriverNobssText2[] __asm__("s_0987bb18");
extern const char physicalFileNameText[] __asm__("s_0987bba4");
extern const char filenameIsTooLongStoreText[] __asm__("s_0987bbb8");
extern const char physicalFileNameText2[] __asm__("s_0987bbe0");
extern const char cannotAddPhysicalFileToText[] __asm__("s_0987bbf8");
extern const char dBDRVDirAlreadyLoadedAtText[] __asm__("s_0987bc38");
extern const char noDbinfosFoundText[] __asm__("s_0987bc60");
extern const char dBDRVDirSeemsAlreadyLoadedText[] __asm__("s_0987bc74");
extern const char couldNotGetEnoughMemoryText[] __asm__("s_0987bd78");
extern const char dataNotLongalignedText[] __asm__("s_0987bf7c");
extern const char dBDRVDirNowStoredAtText[] __asm__("s_0987c008");

static inline int alignSector(int size)
{
    return (size + SECTOR_SIZE - 1) & ~(SECTOR_SIZE - 1);
}

static inline int buildDbInfo(char **end, char **info, int headerSize, int loaded, char *&source)
{
    CDM_TRACE(cdmDebug, nobssNoDbinfosFoundGenerateText);
    int size = headerSize - HEADER_SIZE;
    SDbInfoText begin = dbInfoBegin;
    SDbInfoText close = dbInfoClose;
    char *target = *end;
    int length = strlen(begin.m_text) + sizeof(close);
    if (size < length) {
        CDM_TRACE(cdmFileFatal, onlyByteMemoryText, TOO_SMALL, 822, size, length + loaded);
        return TOO_SMALL;
    }
    memmove(target + length, target, loaded);
    char *start = target;
    strncpy(target, begin.m_text, strlen(begin.m_text));
    target += strlen(begin.m_text);
    strncpy(target, close.m_text, sizeof(close));
    target += sizeof(close);
    source += length;
    *end = target;
    *info = start;
    return CDM_OK;
}

static inline int isDbSkipped(const char *info, int size)
{
    int isSkipped = 0;
    int isUpdate = 0;
    SCdmFileHandle root;
    if (!info) {
        CDM_TRACE(cdmError, cdmNavDbDriverNobssText);
        return 0;
    }
    if (!getCdmRoot(&root, 1))
        isUpdate = 1;
    int result = searchSkipDb(info, info + size, -1);
    switch (result) {
    case SKIP_DB_MISSING:
        break;
    case SKIP_DB_FOUND:
        CDM_TRACE(cdmInfo, skipDbFoundAndUsedText);
        isSkipped = 1;
        break;
    case SKIP_DB_UPDATE:
        if (isUpdate == 1) {
            CDM_TRACE(cdmInfo, skipDbUpdateFoundAndText);
            isSkipped = 1;
        } else {
            CDM_TRACE(cdmInfo, skipDbUpdateFoundAndText2);
        }
        break;
    default:
        CDM_TRACE(cdmError, cdmNavDbDriverSearchText, result);
        break;
    }
    return isSkipped;
}

static inline int compressNames(const char *source, int index, char **buffer, char **end)
{
    SCdmNavDbFile file;
    char lastName[NAME_SIZE];
    char lastExtension[NAME_SIZE];
    char *target = *end;
    const char *header = *buffer;
    int count = readBothEndian32(header + 12);
    int size = readBothEndian32(header + 16);
    int length = size * count;
    int tableSize = count * sizeof(SCdmNavDbFile);
    const char *sourceEnd = source + length;
    SCdmNavDbFile *entry;
    char *table = (char *)sourceEnd + ALIGNMENT;
    table = (char *)((unsigned int)table & ~ALIGNMENT);
    if (table < sourceEnd) {
        CDM_TRACE(cdmFatal, compressFilenamesAlignmentFailsText);
        return CDM_FAILED;
    }
    entry = (SCdmNavDbFile *)table;
    lastName[0] = 0;
    lastExtension[0] = 0;
    unsigned int shared = 0;
    while (count > 0) {
        int offset = readBothEndian32(source);
        int fileSize = readBothEndian32(source + 4);
        int attributes = readBothEndian32(source + 32);
        memmove(target, source + 8, NAME_SIZE);
        file.m_size = fileSize;
        file.m_attributes = attributes;
        if (offset & (SECTOR_SIZE - 1))
            failAssertion(0, qPlatformMostdevCollectNavsubsystemText, 972);
        file.m_sector = offset / SECTOR_SIZE;
        file.m_name = target;
        file.m_common = 0;
        file.m_extension = 0;
        SCdmNavDbFile *current = entry;
        memcpy(current, &file, sizeof(file));
        source += size;
        entry++;
        int length = 0;
        char *dot = 0;
        char *name = target;
        while (*target) {
            if (length > LAST_NAME_POSITION) {
                *target = 0;
                CDM_TRACE(cdmFileError, filenameTruncatedToText, -1, 991, target - length);
                break;
            }
            if (*target == '.')
                dot = target;
            target++;
            length++;
        }
        target++;
        if (length >= NAME_SIZE) {
            lastName[0] = 0;
            lastExtension[0] = 0;
            shared = 0;
        } else {
            const char *last;
            int isSameExtension;
            const char *position = name;
            last = lastName;
            const char *nameEnd = target;
            isSameExtension = 0;
            if (dot) {
                nameEnd = dot;
                if (!stricmp(dot + 1, lastExtension))
                    isSameExtension = 1;
            }
            while (position != nameEnd) {
                if (!*last || !*position || lowerCase[*last] != lowerCase[*position])
                    break;
                position++;
                last++;
            }
            int common = position - name;
            if (dot) {
                int nameLength = dot - name;
                strncpy(lastName, name, nameLength);
                lastName[nameLength] = 0;
                strcpy(lastExtension, dot + 1);
            } else {
                strcpy(lastName, name);
                lastExtension[0] = 0;
            }
            if (shared > MAX_SHARED_NAMES) {
                isSameExtension = 0;
                common = 0;
                shared = 0;
            }
            int isCut = 0;
            int isShared = 0;
            if (dot) {
                if (!stricmp(dot, xacText)) {
                    current->m_extension = EXTENSION_XAC;
                    *dot = 0;
                    isCut = 1;
                } else if (isSameExtension) {
                    current->m_extension = EXTENSION_PREVIOUS;
                    *dot = 0;
                    isCut = 1;
                    isShared = 1;
                } else {
                    current->m_extension = EXTENSION_OWN;
                }
            } else {
                current->m_extension = EXTENSION_NONE;
            }
            int newLength;
            if (common) {
                current->m_common = common;
                char *rest = name + common;
                newLength = strlen(rest) + 1;
                memmove(name, rest, newLength);
                isShared = 1;
                isCut = 1;
            } else if (isCut) {
                newLength = strlen(name) + 1;
            }
            if (isCut) {
                target = name + newLength;
                *target = 0;
            }
            if (isShared)
                shared++;
            else
                shared = 0;
        }
        count--;
    }
    char *files = target + ALIGNMENT;
    files = (char *)((unsigned int)files & ~ALIGNMENT);
    if (files < target) {
        CDM_TRACE(cdmFatal, compressFilenamesMoveAlignmentFailsText);
        return CDM_FAILED;
    }
    memmove(files, table, tableSize);
    *end = files + tableSize;
    setNavDbFilesOffset(index, files - *buffer);
    return CDM_OK;
}

static inline void dumpHeader(const char *header)
{
    char description[DESCRIPTION_SIZE];
    CDM_TRACE(cdmInfo, dumpDBDRVFoundDbHeaderText, describeNavDb(header));
    traceMemory(cdmInfo, header, HEADER_SIZE);
    CDM_TRACE(cdmInfo, dumpText);
}

int storeNavDb(char **buffer, unsigned int *size, int discs, int *index, const char *fileName)
{
    int newIndex;
    char *end;
    char *info;
    int error;
    int isSkipped;
    int oldIndex = -1;
    do {
        if (CDM_UNLIKELY(!buffer || !size)) {
            CDM_TRACE(cdmFileFatal, nULLPointerText, CDM_INVALID_HANDLE, 1509);
            error = CDM_INVALID_HANDLE;
            break;
        }
        char *header = *buffer;
        if (!header || !*size) {
            getFreeNavDbMemory(buffer, size);
            if (!*buffer || !*size) {
                CDM_TRACE(cdmFileFatal, noMoreMemoryText, TOO_SMALL, 1524);
                error = TOO_SMALL;
                break;
            }
            error = LOAD_AGAIN;
            break;
        }
        if (*size < HEADER_SIZE) {
            CDM_TRACE(cdmFileFatal, sizeText, -1, 1536, *size);
            getFreeNavDbMemory(buffer, size);
            error = LOAD_AGAIN;
            break;
        }
        if (strncmp(header + 20, fLDBText, 4)) {
            traceNavDbHeader(cdmInfo, header, 160);
            error = WRONG_HEADER;
            break;
        }
        dumpHeader(header);
        for (int i = 0; i < NAV_DBS; i++) {
            if (getNavDbDiscs(i) && getNavDbHeader(i) && getNavDbSize(i) >= HEADER_SIZE
                && !memcmp(header, getNavDbHeader(i), HEADER_SIZE)) {
                CDM_TRACE(cdmInfo, dBDRVDirSeemsAlreadyBeenText, i);
                oldIndex = i;
                break;
            }
        }
        int headerSize = readBothEndian32(header);
        int fileSize;
        int count = readBothEndian32(header + 12);
        fileSize = readBothEndian32(header + 16);
        int needed = headerSize + count * fileSize;
        int loaded = *size;
        if (headerSize > loaded) {
            CDM_TRACE(cdmInfo, dbinfosNotYetLoadedText);
            getFreeNavDbMemory(buffer, size);
            int aligned = alignSector(needed);
            CDM_TRACE(cdmInfo, dBDRVOnlyLoadedFromByteText, *size, needed, aligned);
            if (aligned <= (int)*size) {
                *size = aligned;
                error = LOAD_AGAIN;
                break;
            }
            aligned = alignSector(headerSize);
            CDM_TRACE(cdmInfo, dBDRVOnlyLoadedFromByteText, *size, headerSize, aligned);
            if (aligned <= (int)*size) {
                *size = aligned;
                error = LOAD_AGAIN;
                break;
            }
            CDM_TRACE(cdmFileFatal, onlyByteMemoryText, TOO_SMALL, 1652, *size, aligned);
            error = TOO_SMALL;
            break;
        }
        findFreeNavDbMemory(buffer, size, &newIndex);
        end = *buffer;
        if (!end || !*size) {
            CDM_TRACE(cdmFileFatal, noMoreMemoryText, NO_MEMORY, 1683);
            error = NO_MEMORY;
            break;
        }
        if (end > header || (int)*size <= headerSize) {
            CDM_TRACE(cdmFileFatal, oopsCanGetEnoughMemoryText, NO_MEMORY, 1689, *size);
            error = NO_MEMORY;
            break;
        }
        memmove(end, header, HEADER_SIZE);
        const char *source = header + HEADER_SIZE;
        end += HEADER_SIZE;
        info = 0;
        char *files;
        int infoSize = 0;
        files = header + headerSize;
        if (files > header + HEADER_SIZE + 10 && !strncmp(source, dbinfo00Text, 9)) {
            SDbInfoEnd marker = dbInfoEnd;
            char *&foundEnd = end;
            char *&foundInfo = info;
            if (!files) {
                CDM_TRACE(cdmError, cdmNavDbDriverNobssText2);
            } else {
                char *start = end;
                char *target = start;
                char *line = start;
                while (source < files) {
                    char character = *source;
                    unsigned char code = character;
                    if (!code) {
                        *target++ = code;
                        break;
                    }
                    if (CDM_UNLIKELY(code == '\n' || code == '\r')) {
                        if (line != target) {
                            if (!strncmp(line, marker.m_text, strlen(marker.m_text))) {
                                *target++ = 0;
                                break;
                            }
                            *target++ = '\n';
                            line = target;
                        }
                        source++;
                    } else {
                        *target = character;
                        source++;
                        target++;
                    }
                }
                foundEnd = target;
                foundInfo = start;
            }
        } else {
            error = buildDbInfo(&end, &info, headerSize, loaded, files);
            if (error)
                break;
        }
        if (fileName) {
            char line[LINE_SIZE];
            unsigned int length = strlen(physicalFileNameText) + strlen(fileName) + 2;
            unsigned int limit = sizeof(line);
            if (limit < length)
                CDM_TRACE(cdmWarning, filenameIsTooLongStoreText, fileName);
            printText(line, sizeof(line), physicalFileNameText2, fileName);
            addNavDbInfo(&end, info, headerSize - HEADER_SIZE, line);
        } else {
            CDM_TRACE(cdmInfo, cannotAddPhysicalFileToText);
        }
        if (info) {
            infoSize = end - info;
            traceDbInfo(cdmInfo, info, infoSize);
            if (oldIndex > -1) {
                const char *newInfo = info;
                if (infoSize == getNavDbInfoSize(oldIndex)) {
                    const char *oldInfo = getNavDbHeader(oldIndex) + getNavDbInfoOffset(oldIndex);
                    int difference = memcmp(oldInfo, newInfo, infoSize);
                    traceComparison(cdmInfo, oldInfo, infoSize, difference);
                    if (!difference) {
                        CDM_TRACE(cdmInfo, dBDRVDirAlreadyLoadedAtText, oldIndex);
                        setNavDbDiscs(oldIndex, getNavDbDiscs(oldIndex) | discs);
                        error = oldIndex;
                        break;
                    }
                }
            }
        } else {
            CDM_TRACE(cdmInfo, noDbinfosFoundText);
            if (oldIndex >= 0) {
                CDM_TRACE(cdmInfo, dBDRVDirSeemsAlreadyLoadedText, oldIndex);
                setNavDbDiscs(oldIndex, getNavDbDiscs(oldIndex) | discs);
                error = oldIndex;
                break;
            }
        }
        isSkipped = 0;
        if (CDM_LIKELY(info && infoSize))
            isSkipped = isDbSkipped(info, infoSize);
        if (!isSkipped && (int)*size <= needed) {
            CDM_TRACE(cdmFileFatal, couldNotGetEnoughMemoryText, NO_MEMORY, 1807, *size, needed);
            error = NO_MEMORY;
            break;
        }
        needed = count * fileSize + count * sizeof(SCdmNavDbFile) + headerSize;
        if (!isSkipped) {
            if (needed > loaded) {
                int aligned = alignSector(needed);
                CDM_TRACE(cdmInfo, dBDRVOnlyLoadedFromByteText, loaded, needed, aligned);
                getFreeNavDbMemory(buffer, size);
                if (aligned > (int)*size) {
                    CDM_TRACE(cdmFileFatal, onlyByteMemoryText, TOO_SMALL, 1824, *size, aligned);
                    error = TOO_SMALL;
                    break;
                }
                *size = aligned;
                error = LOAD_AGAIN;
                break;
            }
        }
        if (index)
            ++*index;
        if (!info) {
            setNavDbInfoOffset(newIndex, 0);
            setNavDbInfoSize(newIndex, 0);
        } else {
            setNavDbInfoOffset(newIndex, info - *buffer);
            setNavDbInfoSize(newIndex, infoSize);
        }
        setNavDbNamesOffset(newIndex, end - *buffer);
        if (!isSkipped) {
            sortEntries(files, count, fileSize, compareNavDbEntries);
            error = compressNames(files, newIndex, buffer, &end);
            if (error)
                break;
            setNavDbFileCount(newIndex, count);
        }
        if ((unsigned int)*buffer & ALIGNMENT)
            CDM_TRACE(cdmCritical, dataNotLongalignedText, NO_MEMORY, 1872, buffer);
        while ((unsigned int)end & ALIGNMENT)
            *end++ = 0;
        setNavDbDiscs(newIndex, discs);
        setNavDbData(newIndex, *buffer);
        setNavDbSize(newIndex, end - *buffer);
        int checksum = calcChecksum(0, getNavDbHeader(newIndex), getNavDbSize(newIndex));
        setNavDbChecksum(newIndex, checksum);
        setLastNavDbUse(getLastNavDbUse() + 1);
        if (getLastNavDbUse() <= 0)
            setLastNavDbUse(1);
        setNavDbUse(newIndex, getLastNavDbUse());
        *size = getNavDbSize(newIndex);
        setNavDbDiscs(newIndex, getNavDbDiscs(newIndex) | discs);
        CDM_TRACE(cdmInfo, dBDRVDirNowStoredAtText, describeNavDb(getNavDbHeader(newIndex)), newIndex);
        error = newIndex;
    } while (0);
    return error;
}
