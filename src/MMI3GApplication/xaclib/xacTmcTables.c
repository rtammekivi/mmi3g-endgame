/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc stricmp=0x0804a764 strncpy=0x0804b1ac */

#include "xacEndian.h"
#include "xacTrace.h"

typedef const char *(*XacTmcProvider)(int number);

typedef struct {
    XacTmcProvider m_provider;
    const char *m_block;
    const char *m_strings;
    const char *m_entries;
    unsigned short m_count;
    unsigned short m_index;
    short m_number;
} SXacTmcReader;

typedef struct {
    char m_country;
    char m_table;
    char m_version;
    unsigned char m_kind;
    unsigned char m_scope;
    unsigned char m_state;
    unsigned char m_rangeKind;
    unsigned char m_hasBox;
    unsigned short m_first;
    unsigned short m_last;
    unsigned m_box[4];
    int m_offset;
    char m_countryCode[3];
    char m_languageCode[5];
    char m_name[224];
    char m_title[224];
} SXacTmcEntry;

typedef struct {
    const char *m_data;
    const char *m_strings;
    unsigned m_index;
    unsigned m_count;
    int m_size;
} SXacTmcTable;

typedef struct {
    unsigned m_first;
    unsigned m_last;
    int m_value;
    char m_name[16];
} SXacTmcRow;

extern const char s_tableHeader[] __asm__("s_094335c0");
extern const char s_locationLocked[] __asm__("s_0943360c");
extern const char s_locationChanged[] __asm__("s_09433644");
extern const char s_serviceLocked[] __asm__("s_094336ec");
extern const char s_serviceChanged[] __asm__("s_09433724");
extern char g_readerLock[] __asm__("d_094337d4");
extern char g_locationNameLock[] __asm__("d_09433824");
extern char g_serviceLock[] __asm__("d_09433888");

void *memset(void *to, int value, unsigned size);
char *strncpy(char *to, const char *from, unsigned size);
int stricmp(const char *a, const char *b);
int memcmp(const void *a, const void *b, unsigned size) __asm__("FUN_0804b44c");

const char *xacFindTmcTable(unsigned char country, unsigned char table) __asm__("FUN_08eb3cbc");
const char *xacTmcCatalog(int number) __asm__("FUN_08eb3ce4");
int xacReadTmcLocationName(const char *table, int location, char *name, int size) __asm__("FUN_08277110");
int xacReadTmcService(const char *table, int index, void *service, void *identifier) __asm__("FUN_0827735c");
void xacClearTmcReader(SXacTmcReader *reader) __asm__("FUN_08276094");

int xacGetTmcString(const short *strings, unsigned index, char *text, unsigned size,
                    int terminate) __asm__("FUN_08275fa0");
int xacOpenTmcBlock(const char *data, SXacTmcReader *reader) __asm__("FUN_0827602c");
int xacNextTmcEntry(SXacTmcReader *reader, SXacTmcEntry *entry) __asm__("FUN_082760bc");
int xacFindTmcEntry(const char *data, const char *name, SXacTmcTable *found) __asm__("FUN_0827631c");
int xacNextTmcRow(SXacTmcTable *table, SXacTmcRow *row) __asm__("FUN_08276404");
int xacFirstTmcEntry(SXacTmcReader *reader, XacTmcProvider provider, SXacTmcEntry *entry) __asm__("FUN_08276494");
int xacGetTmcLocationName(unsigned country, unsigned table, int location, char *name, int size) __asm__("FUN_08277504");
int xacGetTmcService(unsigned country, unsigned table, int index, void *service,
                     void *identifier) __asm__("FUN_08277954");

int xacGetTmcString(const short *strings, unsigned index, char *text, unsigned size, int terminate)
{
    const unsigned char *data;
    unsigned length;

    if (!strings || !text || !size)
        return -1;
    length = XAC_BE16(*strings);
    if (index >= length)
        return -1;
    data = (const unsigned char *)(strings + 1);
    for (; index; index--) {
        length = *data;
        data += length;
        data++;
    }
    length = *data++;
    if (terminate)
        size--;
    while (length && size) {
        length--;
        size--;
        *text++ = *data++;
    }
    if (terminate || size)
        *text = 0;
    return 0;
}

int xacOpenTmcBlock(const char *data, SXacTmcReader *reader)
{
    unsigned count;
    unsigned offset;
    unsigned char kind;
    unsigned char version;

    if (!reader)
        return -1;
    if (!data)
        return -1;
    kind = data[0];
    version = data[1];
    if (kind != 16)
        return -1;
    if (version != 2)
        return -1;
    count = XAC_BE16(*(const short *)(data + 2));
    if (!count)
        return -1;
    offset = XAC_BE32(*(const unsigned *)(data + 4));
    if (!offset || (offset & 1))
        return -1;
    reader->m_count = count;
    reader->m_strings = data + offset;
    reader->m_index = 0;
    reader->m_entries = data + 8;
    return 0;
}

static inline unsigned xacReadWord(const unsigned *data)
{
    unsigned value = *data;

    __asm__("swap.b %0, %0" : "+r"(value));
    __asm__("swap.w %0, %0" : "+r"(value));
    __asm__("swap.b %0, %0" : "+r"(value));
    return value;
}

static inline unsigned short xacSwapShort(short value)
{
    unsigned short swapped;

    __asm__("swap.b %0, %0" : "=r"(swapped) : "0"(value));
    return swapped;
}

static inline const char *xacOpenNextBlock(SXacTmcReader *reader)
{
    short number;
    const char *block;

    if (reader->m_provider) {
        number = reader->m_number;
        do {
            block = reader->m_provider(++number);
            if (!block)
                break;
            if (!xacOpenTmcBlock(block + 24, reader))
                goto found;
        } while (1);
    }
    xacClearTmcReader(reader);
    return 0;
found:
    reader->m_number = number;
    reader->m_block = block;
    return block;
}

int xacNextTmcEntry(SXacTmcReader *reader, SXacTmcEntry *entry)
{
    const char *data;
    const char *end;
    const char *block;
    unsigned name;
    unsigned title;
    unsigned char bits;
    unsigned char size;
    int hasRange;
    int hasLanguage;
    int hasOffset;
    int hasBounds;
    int padding;
    short number;

    if (!entry)
        return -1;
    memset(entry, 0, sizeof(*entry));
    if (!reader)
        return -1;
    if (!reader->m_entries) {
        block = xacOpenNextBlock(reader);
        if (!block)
            return 0;
        if (!reader->m_entries)
            return 0;
    }
    if (reader->m_provider && (!reader->m_block || reader->m_number < 0
        || reader->m_provider(reader->m_number) != reader->m_block)) {
        xacClearTmcReader(reader);
        return 0;
    }
    data = reader->m_entries;
    name = xacSwapShort(*(const short *)data);
    data += 2;
    title = xacSwapShort(*(const short *)data);
    data += 2;
    strncpy(entry->m_countryCode, data, 2);
    data += 2;
    entry->m_countryCode[2] = 0;
    entry->m_country = *data++;
    entry->m_table = *data++;
    entry->m_version = *data++;
    bits = *data++;
    entry->m_state = bits & 3;
    bits >>= 2;
    bits >>= 2;
    entry->m_scope = bits & 3;
    entry->m_kind = bits >> 2 & 3;
    bits = *data++;
    hasBounds = bits & 0x80;
    size = *data;
    padding = size & 3;
    hasLanguage = bits & 0x40;
    hasOffset = bits & 0x20;
    hasRange = bits & 0x10;
    if (padding) {
        xacClearTmcReader(reader);
        return -1;
    }
    data++;
    end = data + size;
    if (hasBounds) {
        entry->m_hasBox = 1;
        entry->m_box[0] = xacReadWord((const unsigned *)data);
        data += 4;
        entry->m_box[1] = xacReadWord((const unsigned *)data);
        data += 4;
        entry->m_box[2] = xacReadWord((const unsigned *)data);
        data += 4;
        entry->m_box[3] = xacReadWord((const unsigned *)data);
        data += 4;
    }
    if (hasLanguage) {
        strncpy(entry->m_languageCode, data, 4);
        entry->m_languageCode[4] = 0;
        data += 4;
    }
    if (hasOffset) {
        entry->m_offset = xacReadWord((const unsigned *)data);
        data += 4;
    }
    if (hasRange) {
        entry->m_first = xacSwapShort(*(const short *)data);
        data += 2;
        entry->m_last = xacSwapShort(*(const short *)data);
        data += 2;
        if (!entry->m_first && !entry->m_last)
            entry->m_rangeKind = 1;
        else
            entry->m_rangeKind = 2;
    } else {
        entry->m_last = 0xffff;
    }
    if (data > end || xacGetTmcString((const short *)reader->m_strings, name, entry->m_name, 224, 1)
        || xacGetTmcString((const short *)reader->m_strings, title, entry->m_title, 224, 1)) {
        xacClearTmcReader(reader);
        return -1;
    }
    reader->m_index++;
    if (reader->m_index < reader->m_count)
        reader->m_entries = end;
    else
        reader->m_entries = 0;
    return 1;
}

int xacFindTmcEntry(const char *data, const char *name, SXacTmcTable *found)
{
    SXacTmcReader reader;
    SXacTmcEntry entry;
    const char *table;
    unsigned count;
    unsigned size;
    unsigned padding;

    if (!found)
        return -1;
    memset(found, 0, sizeof(*found));
    if (!name)
        return -1;
    if (!data)
        return -1;
    if (!memcmp(data, s_tableHeader, 16))
        data += 24;
    xacClearTmcReader(&reader);
    if (xacOpenTmcBlock(data, &reader))
        return -1;
    while (xacNextTmcEntry(&reader, &entry) > 0) {
        if (!entry.m_offset)
            continue;
        if (stricmp(name, entry.m_name))
            continue;
        table = data + entry.m_offset;
        count = XAC_BE16(*(const short *)table);
        size = (unsigned char)table[2];
        if (count && size > 11) {
            padding = size & 3;
            if (!padding) {
                found->m_size = size;
                found->m_index = padding;
                found->m_count = count;
                found->m_data = table + 4;
                found->m_strings = reader.m_strings;
                return 0;
            }
        }
    }
    return -1;
}

int xacNextTmcRow(SXacTmcTable *table, SXacTmcRow *row)
{
    unsigned name;

    if (!row)
        return -1;
    memset(row, 0, sizeof(*row));
    if (table && table->m_index < table->m_count) {
        row->m_first = XAC_BE32(((const unsigned *)table->m_data)[0]);
        row->m_last = XAC_BE32(((const unsigned *)table->m_data)[1]);
        name = XAC_BE16(((const short *)table->m_data)[4]);
        row->m_value = XAC_BE16(((const short *)table->m_data)[5]);
        table->m_index++;
        table->m_data += table->m_size;
        return xacGetTmcString((const short *)table->m_strings, name, row->m_name, 16, 0);
    }
    return -1;
}

int xacFirstTmcEntry(SXacTmcReader *reader, XacTmcProvider provider, SXacTmcEntry *entry)
{
    int result = -1;

    if (!reader)
        return -1;
    xacLock(g_readerLock);
    if (!provider)
        provider = xacTmcCatalog;
    memset(reader, 0, sizeof(*reader));
    reader->m_provider = provider;
    reader->m_number = -1;
    result = xacNextTmcEntry(reader, entry);
    if (result < 0)
        xacClearTmcReader(reader);
    xacUnlock(g_readerLock, 3167);
    return result;
}

int xacGetTmcLocationName(unsigned country, unsigned table, int location, char *name, int size)
{
    const char *data;
    int mark;

    xacLock(g_locationNameLock);
    if (!name)
        goto failed;
    *name = 0;
    if (!size)
        goto failed;
    if (country > 15)
        goto failed;
    if (table > 63)
        goto failed;
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locationLocked, country, table);
        goto failed;
    }
    data = xacFindTmcTable(country, table);
    if (!data)
        goto failed;
    if (xacReadTmcLocationName(data + 24, location, name, size))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_locationChanged, country, table);
        goto failed;
    }
    xacUnlock(g_locationNameLock, 3451);
    return 0;
failed:
    xacUnlock(g_locationNameLock, 3456);
    return -1;
}

int xacGetTmcService(unsigned country, unsigned table, int index, void *service, void *identifier)
{
    const char *data;
    int mark;

    xacLock(g_serviceLock);
    if (!service)
        goto failed;
    if (!identifier)
        goto failed;
    if (country > 15)
        goto failed;
    if (table > 63)
        goto failed;
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_serviceLocked, country, table);
        goto failed;
    }
    data = xacFindTmcTable(country, table);
    if (!data)
        goto failed;
    if (xacReadTmcService(data + 24, index, service, identifier))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_serviceChanged, country, table);
        goto failed;
    }
    xacUnlock(g_serviceLock, 3721);
    return 0;
failed:
    xacUnlock(g_serviceLock, 3726);
    return -1;
}
