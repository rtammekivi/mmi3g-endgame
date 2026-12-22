/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strncpy=0x0804b1ac strncmp=0x0804b0cc memcpy=0x08049910 */
#include "dbmData.h"
#include "dbmTrace.h"

enum { TMC_TABLE_COUNT = 4, FORMAT_LENGTH = 16, NO_ROW = -1, PART_CHUNK = 2, PART_XY = 4, PART_BRANCH = 8 };

struct STmcRecord {
    char m_unknown0;
    unsigned char m_country;
    unsigned char m_table;
    char m_unknown3[37];
    char m_file[448];
};

struct SRecordIterator {
    char m_unknown0[24];
};

struct STmcCursor {
    int m_unknown0[5];
};

struct STmcRow {
    int m_offset;
    int m_size;
    int m_unknown8;
    char m_format[FORMAT_LENGTH];
};

extern const char s_fileFormat[] __asm__("s_0989a23c");

extern "C" char *strncpy(char *to, const char *from, unsigned size);
extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);

int formatText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int firstRecord(SRecordIterator *iterator, STmcRecord *record) __asm__("FUN_08276520");
int nextRecord(SRecordIterator *iterator, STmcRecord *record) __asm__("FUN_0827653c");
int tmcFileName(int table, int country, char *text, int size) __asm__("FUN_08ec53ec");

int tmcFileName(int table, int country, char *text, int size)
{
    SRecordIterator iterator;
    STmcRecord record;
    int isMissing = 0;
    if (isEither(text == 0, size == 0))
        return -1;
    int found = firstRecord(&iterator, &record);
    if (found <= 0)
        isMissing = 1;
    while (found > 0) {
        if (country == record.m_country && table == record.m_table) {
            if (record.m_file[0]) {
                strncpy(text, record.m_file, size);
                text[size - 1] = 0;
                return 0;
            }
            isMissing = 1;
        }
        found = nextRecord(&iterator, &record);
    }
    if (isMissing) {
        formatText(text, size, s_fileFormat, s_dbmHeader->m_name, country, table);
        text[size - 1] = 0;
        return 0;
    }
    *text = 0;
    return -1;
}
