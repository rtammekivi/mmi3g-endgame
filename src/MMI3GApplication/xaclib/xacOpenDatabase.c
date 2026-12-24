/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncmp=0x0804b0cc strncpy=0x0804b1ac */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    short m_encoding;
    unsigned char m_bits0;
    unsigned char m_bits1;
    unsigned char m_bits2;
    unsigned char m_bits3;
    unsigned char m_bits4;
    unsigned char m_bits5;
    unsigned char m_bits6;
    unsigned char m_bits7;
    unsigned char m_bits8;
    unsigned char m_bits9;
    unsigned char m_bits10;
    unsigned char m_bits11;
} SXacFormat;

typedef struct {
    short m_version;
    char m_name[16];
    char m_date[16];
    char m_reserved34[6];
    SXacFormat m_format;
    short m_elements;
    short m_groups;
    int m_count0;
    int m_count1;
    int m_count2;
    int m_count3;
    int m_count4;
    int m_count5;
    int m_count6;
    int m_count7;
    int m_count8;
    int m_count9;
} SXacDatabase;

extern const char s_noHeader[] __asm__("s_0943754c");
extern const char s_magic[] __asm__("s_09437568");
extern const char s_badMagic[] __asm__("s_0943757c");
extern const char s_badVersion[] __asm__("s_094375c4");
extern const char s_badFormatVersion[] __asm__("s_09437608");
extern const char s_badHeader[] __asm__("s_09437648");
extern const char s_noIndex[] __asm__("s_0943767c");
extern const char s_noElements[] __asm__("s_094376a0");
extern const char s_fewElements[] __asm__("s_094376c0");
extern const char s_noGroups[] __asm__("s_094376f0");
extern const char s_noBuildInfos[] __asm__("s_094374a4");
extern const char s_buildInfosFailed[] __asm__("s_094374d4");
extern const char s_buildInfosChecked[] __asm__("s_094374f8");
extern const char s_boundsFailed[] __asm__("s_09437478");
extern const char s_noFactors[] __asm__("s_0943771c");
extern const char s_factorsFailed[] __asm__("s_0943773c");
extern const char s_storeFailed[] __asm__("s_0943751c");

int strncmp(const char *a, const char *b, unsigned size);
char *strncpy(char *destination, const char *source, unsigned size);
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
const char *xacHeaderChunk(void) __asm__("FUN_08eb3778");
const char *xacIndexChunk(void) __asm__("FUN_08eb37b0");
const char *xacElementChunk(void) __asm__("FUN_08eb3aec");
const char *xacGroupChunk(void) __asm__("FUN_08eb3b5c");
const char *xacBuildInfoChunk(void) __asm__("FUN_08eb398c");
const char *xacFactorChunk(void) __asm__("FUN_08eb391c");
int xacCheckBuildInfos(int force) __asm__("FUN_0828223c");
int xacCheckBits(const SXacDatabase *database) __asm__("FUN_0828078c");
int xacSetTextEncoding(int encoding) __asm__("FUN_08277b74");
int xacReadFactors(const char *data) __asm__("FUN_0827e350");
int xacStoreDatabase(const SXacDatabase *database) __asm__("FUN_08280690");
int xacOpenDatabase(void) __asm__("FUN_08280f50");

static inline short xacReadFormat(const char *data, SXacFormat *format)
{
    int version;

    if (!data)
        return -1;
    if (!format)
        return -1;
    format->m_encoding = 1;
    format->m_bits0 = 32;
    format->m_bits1 = 32;
    format->m_bits2 = 32;
    format->m_bits3 = 10;
    format->m_bits4 = 18;
    format->m_bits5 = 10;
    format->m_bits6 = 18;
    format->m_bits7 = 10;
    format->m_bits8 = 18;
    format->m_bits9 = 0;
    format->m_bits10 = 0;
    format->m_bits11 = 0;
    version = XAC_SHORT(data + 20);
    if (version <= 1) {
        xacTrace(s_badFormatVersion);
        return -1;
    }
    if (version <= 3) {
        if (version == 3)
            format->m_encoding = xacReadLong(data + 68);
        return 0;
    } else {
        format->m_encoding = xacReadLong(data + 104);
        if (version > 4) {
            format->m_bits0 = data[108];
            format->m_bits1 = data[109];
            format->m_bits2 = data[110];
            format->m_bits3 = data[111];
            format->m_bits4 = data[112];
            format->m_bits5 = data[113];
            format->m_bits6 = data[114];
            format->m_bits7 = data[115];
            format->m_bits8 = data[116];
            format->m_bits9 = data[117];
            format->m_bits10 = data[118];
            format->m_bits11 = data[119];
        }
    }
    return 0;
}

static inline short xacReadHeader(const char *data, SXacDatabase *database)
{
    int version;

    database->m_count0 = 0;
    database->m_count1 = 0;
    database->m_count2 = 0;
    database->m_count3 = 0;
    database->m_count4 = 0;
    database->m_count5 = 0;
    database->m_count6 = 0;
    database->m_count7 = 0;
    database->m_count8 = 0;
    database->m_count9 = 0;
    if (strncmp(data, s_magic, 16)) {
        xacTrace(s_badMagic);
        return -1;
    }
    version = XAC_SHORT(data + 20);
    database->m_version = version;
    if (version <= 1) {
        xacTrace(s_badVersion);
        return -1;
    }
    if (xacReadFormat(data, &database->m_format))
        return -1;
    strncpy(database->m_name, data + 24, 16);
    strncpy(database->m_date, data + 40, 16);
    if (version <= 3) {
        database->m_elements = XAC_SHORT(data + 58);
        database->m_groups = XAC_SHORT(data + 62);
    } else {
        database->m_elements = xacReadLong(data + 72);
        database->m_groups = xacReadLong(data + 76);
        if (version > 5) {
            database->m_count0 = xacReadLong(data + 120);
            database->m_count1 = xacReadLong(data + 124);
            database->m_count2 = xacReadLong(data + 128);
            database->m_count3 = xacReadLong(data + 132);
            database->m_count4 = xacReadLong(data + 136);
            database->m_count5 = xacReadLong(data + 140);
            database->m_count6 = xacReadLong(data + 144);
            database->m_count7 = xacReadLong(data + 148);
            database->m_count8 = xacReadLong(data + 152);
            database->m_count9 = xacReadLong(data + 156);
        }
    }
    return 0;
}

int xacOpenDatabase(void)
{
    SXacDatabase database;
    const char *data;

    data = xacHeaderChunk();
    if (!data) {
        xacTrace(s_noHeader);
        return -1;
    }
    if (xacReadHeader(data, &database)) {
        xacTrace(s_badHeader);
        return -1;
    }
    if (!xacIndexChunk()) {
        xacTrace(s_noIndex);
        return -1;
    }
    data = xacElementChunk();
    if (!data) {
        xacTrace(s_noElements);
    } else {
        int first = xacReadLong(data + 24);
        int size = xacReadLong(data + 16) - first + 20;
        if (size < (database.m_elements + 3) / 4)
            xacTrace(s_fewElements, size, (database.m_elements + 3) / 4);
    }
    if (!xacGroupChunk())
        xacTrace(s_noGroups);
    if (database.m_version > 7 && !xacBuildInfoChunk()) {
        xacTrace(s_noBuildInfos, database.m_version);
        return -1;
    }
    if (xacCheckBuildInfos(1)) {
        xacTrace(s_buildInfosFailed);
        return -10;
    }
    xacTrace(s_buildInfosChecked);
    if (xacCheckBits(&database)) {
        xacTrace(s_boundsFailed);
        return -10;
    }
    xacSetTextEncoding(database.m_format.m_encoding);
    data = xacFactorChunk();
    if (!data) {
        xacTrace(s_noFactors);
    } else if (xacReadFactors(data)) {
        xacTrace(s_factorsFailed);
        return -1;
    }
    if (xacStoreDatabase(&database)) {
        xacTrace(s_storeFailed);
        return -1;
    }
    return 0;
}
