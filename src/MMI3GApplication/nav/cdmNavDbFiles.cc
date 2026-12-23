/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 stricmp=0x0804a764 strchr=0x0804ce00 strlen=0x0804cc08 strncpy=0x0804b1ac strstr=0x0804ae2c */
#include "cdmDbInfo.h"
#include "cdmNavDbMemory.h"
#include "cdmPosix.h"
#include "cdmTrace.h"

struct SNavDbStore;

struct SDbInfoEnd {
    char m_text[11];
};

extern const SDbInfoEnd dbInfoEnd __asm__("s_0987b618");

extern "C" char *strstr(const char *text, const char *pattern);
SNavDbStore *getNavDbStore() __asm__("FUN_08e8d52c");
const SCdmNavDbFile *findNavDbFile(SNavDbStore *store, int index, int position) __asm__("FUN_08e8e12c");

extern const char illegalIdxText[] __asm__("s_0987b598");
extern const char cdmAddEntryToDbinfoText[] __asm__("s_0987b624");
extern const char cdmAddEntryToDbinfoText2[] __asm__("s_0987b658");
extern const char canTFindInDbinfoText[] __asm__("s_0987b68c");
extern const char canTWriteToNobssText[] __asm__("s_0987b6a8");
extern const char xacText[] __asm__("s_0987b6e0");
extern const char skipDbText[] __asm__("s_0987b6e8");
extern const char searchSkipdbCalledWithWrongText[] __asm__("s_0987b6f4");
extern const char skipDbFoundText[] __asm__("s_0987b758");
extern const char updateText[] __asm__("s_0987b768");
extern const char skipDbUpdateFoundText[] __asm__("s_0987b770");
extern const char skipDbNotFoundText[] __asm__("s_0987b788");

int getNavDbFile(int index, int position, SCdmNavDbFile *file)
{
    const SCdmNavDbFile *entry = findNavDbFile(getNavDbStore(), index, position);
    if (CDM_UNLIKELY(!entry || !file))
        return CDM_FAILED;
    memcpy(file, entry, sizeof(*file));
    return CDM_OK;
}

int getNavDbFileRegion(int index, int position, int *start, int *size)
{
    SCdmNavDbFile file;
    int result = getNavDbFile(index, position, &file);
    if (result)
        return result;
    if (start)
        *start = file.m_sector << 11;
    if (size)
        *size = file.m_size;
    return CDM_OK;
}

int getNavDbFileAttributes(int index, int position, int *attributes)
{
    SCdmNavDbFile file;
    int result = getNavDbFile(index, position, &file);
    if (result)
        return result;
    if (attributes)
        *attributes = file.m_attributes;
    return CDM_OK;
}

const char *getNavDbInfo(int index, int *size)
{
    if (size)
        *size = 0;
    if (index < 0 || index >= 64) {
        CDM_TRACE(cdmFileFatal, illegalIdxText, -1, 0x1ea, index);
        return 0;
    }
    int offset = getNavDbInfoOffset(index);
    if (!offset)
        return 0;
    if (size)
        *size = getNavDbInfoSize(index);
    return getNavDbHeader(index) + offset;
}

void addNavDbInfo(char **end, char *info, int size, const char *text)
{
    int needed = 0;
    SDbInfoEnd marker = dbInfoEnd;
    if (!info) {
        CDM_TRACE(cdmError, cdmAddEntryToDbinfoText);
        return;
    }
    if (!text) {
        CDM_TRACE(cdmError, cdmAddEntryToDbinfoText2);
        return;
    }
    char *position = strstr(info, marker.m_text);
    if (!position)
        CDM_TRACE(cdmFatal, canTFindInDbinfoText, marker.m_text);
    else
        needed = position - info + strlen(marker.m_text) + strlen(text) + 1;
    if (CDM_UNLIKELY(needed < size && position)) {
        strncpy(position, text, strlen(text));
        char *next = position + strlen(text);
        strncpy(next, marker.m_text, strlen(marker.m_text) + 1);
        next = next + strlen(marker.m_text) + 1;
        *end = next;
    } else {
        CDM_TRACE(cdmError, canTWriteToNobssText, text, needed, size);
    }
}

static inline int buildNavDbExtension(const SCdmNavDbFile *file, char *name, int size)
{
    if (CDM_UNLIKELY(!file || !name))
        return -1;
    for (;;) {
        switch (file->m_extension) {
        case 0:
            if (size > 0)
                *name = 0;
            return 0;
        case 1:
            if (size > 4) {
                memcpy(name, xacText, 5);
                return 5;
            }
            strncpy(name, xacText, size);
            return size;
        case 2:
            file--;
            break;
        case 3: {
            int count = 0;
            const char *text = strchr(file->m_name, '.');
            if (!text)
                return -1;
            for (;;) {
                if (!size)
                    return count;
                char character = *text++;
                *name++ = character;
                if (!character)
                    return count;
                count++;
                size--;
            }
        }
        default:
            return -1;
        }
    }
}

int getNavDbFileText(const SCdmNavDbFile *file, char *name, int size)
{
    if (!size)
        return -1;
    int length = buildNavDbFileName(file, name, size);
    name[size - 1] = 0;
    if (length < 0)
        return length;
    if (size <= (unsigned int)length)
        return 0;
    int result = buildNavDbExtension(file, name + length, size - length);
    name[size - 1] = 0;
    if (result < 0)
        return result;
    return 0;
}

int searchSkipDb(const char *begin, const char *end, int disc)
{
    int result = 1;
    SCdmDbInfoIterator iterator;
    char text[32];
    text[0] = 0;
    initDbInfoIterator(&iterator, disc, skipDbText);
    setDbInfoFlags(&iterator, 7);
    int error;
    if (CDM_UNLIKELY(begin && end)) {
        error = searchDbInfo(begin, end, &iterator, text, sizeof(text));
    } else if (disc != -1) {
        error = getNextDbInfo(&iterator, text, sizeof(text));
    } else {
        CDM_TRACE(cdmError, searchSkipdbCalledWithWrongText, begin, end, disc);
        error = CDM_INVALID_PARAMETER;
    }
    if (error == 0) {
        if (!text[0]) {
            CDM_TRACE(cdmInfo, skipDbFoundText);
            result = 2;
        } else if (stricmp(text, updateText) == 0) {
            CDM_TRACE(cdmInfo, skipDbUpdateFoundText);
            result = 3;
        }
    } else if (error == CDM_NO_ENTRY) {
        CDM_TRACE(cdmInfo, skipDbNotFoundText);
    } else {
        result = 0;
    }
    return result;
}
