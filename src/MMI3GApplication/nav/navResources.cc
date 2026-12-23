/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 stricmp=0x0804a764 strnicmp=0x0804c2bc */
#include "navDatabase.h"

struct SNavResourceCursor {
    short m_index;
    unsigned short m_number;
    char m_version[20];
    char m_name[32];
};

enum { NAME_SIZE = 32 };

extern "C" int strcmp(const char *first, const char *second);
extern "C" int stricmp(const char *first, const char *second);
int readXacInfo(const char *data, char *name, short nameSize, unsigned short *depth, char *version, short versionSize,
    unsigned short *number) __asm__("FUN_08ea3498");
const char *getExternalPoiData(const SExternalPoi *poi, unsigned int offset, unsigned int end) __asm__("FUN_08ea4b34");
int findNextResource(SNavResourceCursor *cursor) __asm__("FUN_08ea4c34");
const char *getResource(int handle) __asm__("FUN_08ea4e28");
int hasResource(int handle) __asm__("FUN_08ea4ecc");

extern const char rscHeaderInfoFailedText[] __asm__("s_09880318");
extern const char dbmNotReadyText[] __asm__("s_09880390");
extern const char illegalNrcHandleText[] __asm__("s_098803fc");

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
