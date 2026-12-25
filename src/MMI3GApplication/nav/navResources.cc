/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 stricmp=0x0804a764 strnicmp=0x0804c2bc memcpy=0x08049910 */
#include "navDatabase.h"

struct SNavResourceCursor {
    short m_index;
    unsigned short m_number;
    char m_version[20];
    char m_name[4];
};

enum { NAME_SIZE = 32, HEAD_SIZE = 20 };

extern "C" int strcmp(const char *first, const char *second);
extern "C" int strnicmp(const char *first, const char *second, unsigned int size);
extern "C" int stricmp(const char *first, const char *second);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
int readXacInfo(const char *data, char *name, short nameSize, unsigned short *depth, char *version, short versionSize,
    unsigned short *number) __asm__("FUN_08ea3498");
const char *getExternalPoiData(const SExternalPoi *poi, unsigned int offset, unsigned int end) __asm__("FUN_08ea4b34");
int xacReadLong(const char *data) __asm__("FUN_08277f0a");
int equalsLanguage(const char *driver, const char *language) __asm__("FUN_08e859ca");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void separateHead(SMemoryBlock *block, SMemoryBlock *head, int offset, int size) __asm__("FUN_08eaed40");
void resetData(SMemoryBlock *block) __asm__("FUN_08eae854");
int loadResources(SMemoryBlock *source, int isSearching, const char *language) __asm__("FUN_08ea4ee8");
int findNextResource(SNavResourceCursor *cursor) __asm__("FUN_08ea4c34");
const char *getResource(int handle) __asm__("FUN_08ea4e28");
int hasResource(int handle) __asm__("FUN_08ea4ecc");
int isDefaultConfiguration() __asm__("FUN_08e84a14");
void readSpeechLanguage(char *code) __asm__("FUN_08e84f00");
int findFirstResource(SNavResourceCursor *cursor, const char *language) __asm__("FUN_08ea4d80");
const char *builtInResources(int *size) __asm__("FUN_08ede45c");
int formatText(char *to, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");
const char *searchFile(const char *name) __asm__("FUN_08eb1848");
void addInstallFlags(unsigned int flags) __asm__("FUN_08eb2734");
void setInstallProgress(int done, int count) __asm__("FUN_08eb26b0");
char *allocateBlock(SMemoryBlock *block, int size) __asm__("FUN_08ec43e0");
void requestMemory(const char *name, int size) __asm__("FUN_08eb4fa8");
int loadFile(SMemoryBlock *block, const char *name) __asm__("FUN_08ec0840");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int unlinkBlock(SMemoryBlock *block) __asm__("FUN_08eae978");
void copyLanguage(char *text, const char *source) __asm__("FUN_08e84684");
int lockLogger() __asm__("FUN_08e88dc8");
int unlockLogger() __asm__("FUN_08e88de0");
int freeResource(SNavResource *resource) __asm__("FUN_08eae890");
int installResources(int from, const char *name, int isForced) __asm__("FUN_08ea5174");

extern const char resourcesLock[] __asm__("d_09880e90");

extern const char rscHeaderInfoFailedText[] __asm__("s_09880318");
extern const char dbmNotReadyText[] __asm__("s_09880390");
extern const char illegalNrcHandleText[] __asm__("s_098803fc");
extern const char memblokIsNULLText[] __asm__("s_098804c4");
extern const char invalidRscFileText[] __asm__("s_09880534");
extern const char nAVRESOURCEText[] __asm__("s_09880688");
extern const char rscHeaderInfoFailedIdText[] __asm__("s_0988069c");
extern const char nr10BeiRscid0xText[] __asm__("s_09880718");
extern const char cOMMENTText[] __asm__("s_09880790");
extern const char illegalChunkInRscFileText[] __asm__("s_098807a4");
extern const char tooManyResourcesText[] __asm__("s_098805a8");
extern const char fatalErrorText[] __asm__("s_0988061c");
extern const char invalidNameText[] __asm__("s_09880824");
extern const char notConfiguredText[] __asm__("s_09880898");
extern const char alreadyLoadedText[] __asm__("s_098808bc");
extern const char extensionText[] __asm__("s_098808fc");
extern const char patternFormat[] __asm__("s_09880900");
extern const char fileNameText[] __asm__("s_09880908");
extern const char notOnDiscText[] __asm__("s_09880914");
extern const char onlyBuiltInText[] __asm__("s_09880990");
extern const char loadingFileText[] __asm__("s_098809a8");
extern const char fileFoundText[] __asm__("s_098809d0");
extern const char emptyText[] __asm__("s_098809f8");
extern const char invalidLanguageText[] __asm__("s_098809fc");
extern const char languageMissingText[] __asm__("s_09880a8c");
extern const char testModeText[] __asm__("s_09880ab4");
extern const char copyText[] __asm__("s_09880ae0");
extern const char noMemoryText[] __asm__("s_09880aec");
extern const char allocationFailedText[] __asm__("s_09880b70");
extern const char loadCanceledText[] __asm__("s_09880b98");
extern const char loadFailedText[] __asm__("s_09880bb0");
extern const char testErrorText[] __asm__("s_09880c24");
extern const char englishText[] __asm__("s_09880c9c");
extern const char tryingGermanText[] __asm__("s_09880ca0");
extern const char germanText[] __asm__("s_09880d1c");
extern const char givingUpText[] __asm__("s_09880d20");
extern const char resourceErrorText[] __asm__("s_09880d88");
extern const char installErrorText[] __asm__("s_09880df8");

int findNextResource(SNavResourceCursor *cursor)
{
    unsigned short number;
    char name[NAME_SIZE];
    char version[NAME_SIZE];
    int handle = 0;
    if (!cursor)
        return 0;
    navCoreLock();
    while (cursor->m_index < MAX_RESOURCES - 1) {
        cursor->m_index++;
        const SNavResource *resource = &navDatabase->m_resources[cursor->m_index];
        if (!resource->m_data)
            continue;
        int result = readXacInfo(resource->m_data, name, sizeof(name), 0, version, sizeof(version), &number);
        if (result) {
            XAC_TRACE(rscHeaderInfoFailedText, result, 198);
            continue;
        }
        if (cursor->m_number && cursor->m_number != number)
            continue;
        if (cursor->m_name[0] && stricmp(cursor->m_name, name))
            continue;
        if (cursor->m_version[0] && stricmp(cursor->m_version, version))
            continue;
        int index = cursor->m_index;
        unsigned short resourceNumber = resource->m_number;
        handle = (resourceNumber << 16) + index;
        break;
    }
    navCoreUnlock();
    return handle;
}

const char *getResource(int handle)
{
    if (!navDatabase) {
        XAC_TRACE(dbmNotReadyText, -1, 322);
        return 0;
    }
    short index = handle;
    int number = (unsigned int)handle >> 16;
    if ((unsigned int)index >= MAX_RESOURCES) {
        XAC_TRACE(illegalNrcHandleText, -1, 331, handle);
        return 0;
    }
    navCoreLock();
    const char *data = navDatabase->m_resources[index].m_data;
    short current = navDatabase->m_resources[index].m_number;
    navCoreUnlock();
    if (!data)
        return 0;
    if (current != (short)number)
        return 0;
    return data;
}

int hasResource(int handle)
{
    if (getResource(handle))
        return 1;
    return 0;
}

int loadResources(SMemoryBlock *source, int isSearching, const char *language)
{
    unsigned short id;
    char name[NAME_SIZE];
    char version[NAME_SIZE];
    short count = 0;
    short found = 0;
    if (!source) {
        XAC_TRACE(memblokIsNULLText, -1, 696);
        return -1;
    }
    const char *data = source->m_memory;
    int size = source->m_size;
    while (size > 0) {
        if (size < HEAD_SIZE) {
            XAC_TRACE(invalidRscFileText, -1, 705, 1);
            return -1;
        }
        int total = xacReadLong(data + 16) + HEAD_SIZE;
        if (total > size) {
            XAC_TRACE(invalidRscFileText, -1, 712, 2);
            return -1;
        }
        int isWanted = 0;
        short number = 0;
        if (!strnicmp(data, nAVRESOURCEText, 16)) {
            int error = readXacInfo(data, name, sizeof(name), 0, version, sizeof(version), &id);
            if (error) {
                XAC_TRACE(rscHeaderInfoFailedIdText, error, 729, id);
            } else {
                if (!name[0])
                    isWanted = 1;
                if (equalsLanguage(name, language) == 1) {
                    isWanted = 1;
                    found++;
                }
                number = id;
                if (!number) {
                    XAC_TRACE(nr10BeiRscid0xText, -1, 749, id);
                    number = 1;
                }
            }
        } else if (strnicmp(data, cOMMENTText, 16)) {
            XAC_TRACE(illegalChunkInRscFileText, -1, 759, data);
        }
        if (isWanted && !isSearching) {
            if (count >= MAX_RESOURCES) {
                XAC_TRACE(tooManyResourcesText, -1, 766);
                return -1;
            }
            lockNdl(resourcesLock);
            separateHead(source, (SMemoryBlock *)&navDatabase->m_resources[count], data - source->m_memory, total);
            navDatabase->m_resources[count].m_number = number;
            resetData((SMemoryBlock *)&navDatabase->m_resources[count]);
            count++;
            unlockNdl(resourcesLock, 775);
            if (data == source->m_memory) {
                XAC_TRACE(fatalErrorText, -1, 781);
                return -1;
            }
            data = source->m_memory;
            size = source->m_size;
        } else {
            size -= total;
            data += total;
        }
    }
    return found;
}

int installResources(int from, const char *name, int isForced)
{
    char language[4];
    if (name && *name) {
        XAC_TRACE(invalidNameText, -1, 421, name);
        return -1;
    }
    if (isDefaultConfiguration())
        navTrace(navInfo, notConfiguredText);
    readSpeechLanguage(language);
    SNavResourceCursor cursor;
    int handle = findFirstResource(&cursor, language);
    if (handle) {
        navTrace(navInfo, alreadyLoadedText, language, handle);
        return 0;
    }
    int result = (int)builtInResources(0);
    char pattern[24];
    formatText(pattern, sizeof(pattern), patternFormat, fileNameText, extensionText);
    const char *file = searchFile(pattern);
    if (!file) {
        if (!result) {
            XAC_TRACE(notOnDiscText, -1, 470, pattern);
            return -1;
        }
        navTrace(navInfo, onlyBuiltInText);
    } else if (!result) {
        navTrace(navInfo, loadingFileText, file, language);
    } else {
        navTrace(navInfo, fileFoundText, file, language);
    }
    if (!stricmp(language, emptyText)) {
        XAC_TRACE(invalidLanguageText, -1, 501, language);
    } else if (!stricmp(language, navDatabase->m_language)) {
        navTrace(navInfo, languageMissingText, language);
        addInstallFlags(8);
        return 0;
    }
    if (isForced) {
        navTrace(navInfo, testModeText);
        return 1;
    }
    setInstallProgress(1, 10);
    if (result) {
        int size;
        result = (int)builtInResources(&size);
        SMemoryBlock *block = &navDatabase->m_transfer;
        allocateBlock(block, size);
        if (!block->m_memory) {
            requestMemory(copyText, size);
            allocateBlock(block, size);
            if (!block->m_memory) {
                if (navDatabase->m_96 == 2)
                    XAC_TRACE(noMemoryText, -1, 564, size);
                else
                    navTrace(navInfo, allocationFailedText, size);
                return -1;
            }
        }
        memcpy(block->m_memory, (const char *)result, size);
    } else if (!loadFile(&navDatabase->m_transfer, file)) {
        if (getLoadError(0)) {
            navTrace(navInfo, loadCanceledText, file);
            return -1;
        }
        XAC_TRACE(loadFailedText, -1, 592, file);
        return -1;
    }
    setInstallProgress(9, 10);
    result = loadResources(&navDatabase->m_transfer, 1, language);
    if (result < 0) {
        XAC_TRACE(testErrorText, result, 603);
        unlinkBlock(&navDatabase->m_transfer);
        return result;
    }
    if (result == 0) {
        copyLanguage(navDatabase->m_language, language);
        copyLanguage(language, englishText);
        addInstallFlags(8);
        result = loadResources(&navDatabase->m_transfer, 1, language);
        if (result <= 0) {
            if (result)
                XAC_TRACE(tryingGermanText, result, 617, language);
            copyLanguage(language, germanText);
            result = loadResources(&navDatabase->m_transfer, 1, language);
            if (result == 0) {
                result = -1;
                XAC_TRACE(givingUpText, -1, 623);
            }
            if (result <= 0) {
                if (result)
                    XAC_TRACE(resourceErrorText, result, 627);
                unlinkBlock(&navDatabase->m_transfer);
                return result;
            }
        }
    }
    lockLogger();
    for (short i = 0; i < 16; i++)
        freeResource(&navDatabase->m_resources[i]);
    unlockLogger();
    result = loadResources(&navDatabase->m_transfer, 0, language);
    unlinkBlock(&navDatabase->m_transfer);
    if (result < 0) {
        XAC_TRACE(installErrorText, result, 655);
        return result;
    }
    setInstallProgress(10, 10);
    return 0;
}
