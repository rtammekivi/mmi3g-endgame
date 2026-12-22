/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcmp=0x0804b44c bsearch=0x08049600 strncpy=0x0804b1ac atoi=0x0804c9d8 */
#include "xacDatabase.h"
#include "../xaclib/xacEndian.h"

struct SXacResourceEntry {
    unsigned short m_key;
    unsigned char m_offset[3];
    unsigned char m_5;
};

struct SXacResource {
    unsigned short m_count;
    const char *m_entries;
};

struct SXacLockInfo {
    const char *m_file;
    int m_line;
};

enum {
    XAC_NO_ENTRIES = -2,
    XAC_EMPTY = -3,
    XAC_NOT_FOUND = -4,
    XAC_NULL = -6,
    XAC_NAME_KEY = 0xfffd,
    XAC_VERSION_KEY = 0xfffe,
    XAC_NUMBER_KEY = 0xffff
};

extern "C" int memcmp(const void *first, const void *second, unsigned int size);
extern "C" void *bsearch(const void *key, const void *items, unsigned int count, unsigned int size,
    int (*compare)(const void *first, const void *second));
extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" int atoi(const char *text);
void lockXacResource(const SXacLockInfo *lock) __asm__("FUN_08235d80");
void unlockXacResource(const SXacLockInfo *lock, int line) __asm__("FUN_08235cfc");
void setXacKey(SXacResourceEntry *entry, unsigned short key) __asm__("FUN_08ec1bde");
int getXacOffset(const unsigned char *offset) __asm__("FUN_08ec1bb0");
int openXacResource(SXacResource *resource, const char *data) __asm__("FUN_08ea2c60");
int openXacResourceData(SXacResource *resource, const char *data) __asm__("FUN_08ea2cb0");
int compareXacKeys(const void *first, const void *second) __asm__("FUN_08ea2ce4");
int findXacEntry(const SXacResource *resource, unsigned short key, const SXacResourceEntry **entry) __asm__("FUN_08ea2d3c");
int getXacTextLength(const SXacResourceEntry *entry) __asm__("FUN_08ea2dc8");
int getXacResourceLength(const char *data, unsigned short key, unsigned short *depth) __asm__("FUN_08ea2e00");
int formatXacText(const char *text, char *buffer, int size, unsigned short *depth, const void *first, const void *second,
    const void *third) __asm__("FUN_08ea2e98");
int readXacText(const SXacResource *resource, unsigned short key, char *buffer, int size, unsigned short *depth,
    const void *first, const void *second, const void *third) __asm__("FUN_08ea33bc");
int readXacInfo(const char *data, char *name, short nameSize, unsigned short *depth, char *version, short versionSize,
    short *number) __asm__("FUN_08ea3498");
int readXacName(const char *data, char *name, unsigned int size) __asm__("FUN_08ea3580");
int navFormatText(const char *data, unsigned short key, char *buffer, short size, unsigned short *depth,
    const void *first, const void *second, const void *third) __asm__("FUN_08ea3628");

extern const SXacLockInfo lengthLock __asm__("d_0987f6fc");
extern const SXacLockInfo nameLock __asm__("d_0987f728");
extern const SXacLockInfo textLock __asm__("d_0987f748");

extern const char text0001Text[] __asm__("s_0987f46c");
extern const char nrcpCompareArg1Arg2PtrText[] __asm__("s_0987f474");
extern const char nrcpGetIndexBlkPtrText[] __asm__("s_0987f4fc");
extern const char nrcpGetStringInternBlkText[] __asm__("s_0987f660");

int openXacResource(SXacResource *resource, const char *data)
{
    if (!resource)
        return XAC_NULL;
    if (!data)
        return XAC_NULL;
    resource->m_count = 0;
    resource->m_entries = 0;
    if (memcmp(text0001Text, data + 20, 4))
        return -1;
    data += 24;
    resource->m_count = xacSwap16(*(const short *)data);
    data += 2;
    resource->m_entries = data;
    return 0;
}

int compareXacKeys(const void *first, const void *second)
{
    unsigned short left = 0;
    unsigned short right;
    if (__builtin_expect(!first || !second, 0)) {
        left = 0;
        right = 1;
        navTrace(xacTraceChannel, nrcpCompareArg1Arg2PtrText, -1, 501);
    } else {
        left = xacSwap16(*(const short *)first);
        right = xacSwap16(*(const short *)second);
    }
    return left - right;
}

int findXacEntry(const SXacResource *resource, unsigned short key, const SXacResourceEntry **entry)
{
    SXacResourceEntry wanted;
    if (!resource) {
        navTrace(xacTraceChannel, nrcpGetIndexBlkPtrText, -1, 533);
        return XAC_NULL;
    }
    if (!entry)
        return XAC_NULL;
    if (!resource->m_entries)
        return XAC_NO_ENTRIES;
    if (!resource->m_count)
        return XAC_EMPTY;
    setXacKey(&wanted, key);
    *entry = (const SXacResourceEntry *)bsearch(&wanted, resource->m_entries, resource->m_count - 1,
        sizeof(SXacResourceEntry), compareXacKeys);
    if (!*entry)
        return XAC_NOT_FOUND;
    return 0;
}

int getXacResourceLength(const char *data, unsigned short key, unsigned short *depth)
{
    unsigned short localDepth;
    SXacResource resource;
    const SXacResourceEntry *entry;
    unsigned short *current = depth;
    if (!depth) {
        current = &localDepth;
        *current = 0;
        lockXacResource(&lengthLock);
    }
    ++*current;
    int result = openXacResourceData(&resource, data);
    if (!result) {
        result = findXacEntry(&resource, key, &entry);
        if (!result)
            result = getXacTextLength(entry);
    }
    if (!--*current)
        unlockXacResource(&lengthLock, 188);
    return result;
}

int readXacText(const SXacResource *resource, unsigned short key, char *buffer, int size, unsigned short *depth,
    const void *first, const void *second, const void *third)
{
    const SXacResourceEntry *entry;
    int result = findXacEntry(resource, key, &entry);
    if (result)
        return result;
    int length = getXacTextLength(entry);
    if (length < 0)
        return length;
    if (__builtin_expect(!resource || !buffer, 0)) {
        navTrace(xacTraceChannel, nrcpGetStringInternBlkText, -1, 1052);
        return -1;
    }
    const char *text = resource->m_entries + getXacOffset(entry->m_offset);
    int copied;
    if (__builtin_expect(!first || !second, 0)) {
        if (length > (short)size)
            length = (short)size;
        strncpy(buffer, text, length);
        if (size)
            buffer[size - 1] = 0;
        copied = length;
    } else {
        copied = formatXacText(text, buffer, size, depth, first, second, third);
    }
    return copied;
}

int readXacInfo(const char *data, char *name, short nameSize, unsigned short *depth, char *version, short versionSize,
    short *number)
{
    char text[100];
    SXacResource resource;
    int result = openXacResource(&resource, data);
    if (result)
        return result;
    if (name) {
        result = readXacText(&resource, XAC_NAME_KEY, name, nameSize, depth, 0, 0, 0);
        if (result < 0)
            return result;
    }
    if (version) {
        result = readXacText(&resource, XAC_VERSION_KEY, version, versionSize, depth, 0, 0, 0);
        if (result < 0)
            return result;
    }
    if (number) {
        result = readXacText(&resource, XAC_NUMBER_KEY, text, sizeof(text), depth, 0, 0, 0);
        if (result < 0)
            return result;
        *number = atoi(text);
    }
    return 0;
}

int readXacName(const char *data, char *name, unsigned int size)
{
    unsigned short depth;
    SXacResource resource;
    if (__builtin_expect(!name || size <= 1, 0))
        return -1;
    lockXacResource(&nameLock);
    depth = 1;
    int result = openXacResourceData(&resource, data);
    if (!result) {
        result = readXacText(&resource, XAC_NAME_KEY, name, size, &depth, 0, 0, 0);
        if (result >= 0)
        {
            bool isNamed = result > 1;
            result = isNamed - 1;
        }
    }
    unlockXacResource(&nameLock, 328);
    if (result < 0)
        *name = 0;
    return result;
}

int navFormatText(const char *data, unsigned short key, char *buffer, short size, unsigned short *depth,
    const void *first, const void *second, const void *third)
{
    unsigned short localDepth;
    SXacResource resource;
    unsigned short *current = depth;
    if (!depth) {
        localDepth = 0;
        lockXacResource(&textLock);
        current = &localDepth;
    }
    ++*current;
    int length = openXacResourceData(&resource, data);
    if (!length)
        length = readXacText(&resource, key, buffer, size, current, first, second, third);
    short result = length;
    if (!--*current)
        unlockXacResource(&textLock, 255);
    return result;
}
