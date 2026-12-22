/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacEndian.h"
#include "xacNameTables.h"
#include "xacTrace.h"

typedef struct {
    int m_factors[512];
    int m_sizes[8];
} SXacScaleTable;

extern const char s_xac_dbm[] __asm__("s_09436888");
extern const char s_zipNoParts[] __asm__("s_094368dc");
extern const char s_zipBadParts[] __asm__("s_0943690c");
extern const char s_zipFailed[] __asm__("s_0943693c");
extern const char s_areaNoParts[] __asm__("s_094369c8");
extern const char s_areaFailed[] __asm__("s_09436a28");
extern const char s_areaBadParts[] __asm__("s_094369f8");
extern const char s_streetNoParts[] __asm__("s_09436aac");
extern const char s_streetFailed[] __asm__("s_09436b0c");
extern const char s_streetBadParts[] __asm__("s_09436adc");
extern const char s_streetBadType[] __asm__("s_09436b48");
extern const char s_streetChunk[] __asm__("s_09436b74");
extern const char s_streetTokens[] __asm__("s_09436bac");
extern const char s_streetLetters[] __asm__("s_09436be8");
extern const char s_centerNoParts[] __asm__("s_09436c24");
extern const char s_centerBadParts[] __asm__("s_09436c54");
extern const char s_centerChunk[] __asm__("s_09436c84");
extern const char s_centerMmiChunk[] __asm__("s_09436cbc");
extern SXacScaleTable *g_scaleTable __asm__("d_09a32c2c");
extern SXacScaleTable g_scaleData __asm__("d_09c9a6a4");
#define XAC_SOURCE_FILE s_xac_dbm

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
char *xacGetZipChunk(int chunk) __asm__("FUN_08eb3c94");
char *xacGetAreaChunk(int chunk) __asm__("FUN_08eb3c80");
char *xacGetStreetChunk(int chunk, int part) __asm__("FUN_08eb3bd4");
char *xacGetTokenChunk(void) __asm__("FUN_08eb38ac");
char *xacGetLetterChunk(void) __asm__("FUN_08eb38e4");
char *xacGetCenterChunk(int chunk) __asm__("FUN_08eb3bfc");
char *xacGetCenterMmiChunk(int chunk) __asm__("FUN_08eb3c10");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
void xacGetLetters(int chunk, int kind, short *first, short *second) __asm__("FUN_08ea4090");
int xacFillZipTables(char *data, int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827e550");
int xacFillAreaTables(char *data, int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827e678");
int xacFillStreetTables(char *data, char *tokens, char *letters, unsigned type, int chunk, int part, unsigned parts,
                        SXacNameTables *info) __asm__("FUN_0827e810");
int xacFillCenterTables(char *data, char *mmi, int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827e98c");
int xacGetZipTables(int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827ef9c");
int xacGetAreaTables(int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827f0b0");
int xacGetStreetTables(unsigned type, int chunk, int part, unsigned parts,
                       SXacNameTables *info) __asm__("FUN_0827f1d0");
int xacRefreshStreetTables(SXacNameTables *info) __asm__("FUN_0827f2ec");
int xacGetCenterTables(int chunk, unsigned parts, SXacNameTables *info) __asm__("FUN_0827f3bc");
int xacRefreshCenterTables(SXacNameTables *info) __asm__("FUN_0827f45c");
int xacGetPartTables(char *data, int chunk, int kind, SXacPartTables *info) __asm__("FUN_0827f774");
int xacReadScales(char *data) __asm__("FUN_0827e350");
int xacGetTokenTable(char *data, SXacTokenTable *info) __asm__("FUN_0827e4c8");
int xacScale(int value, unsigned layer, unsigned kind, unsigned index) __asm__("FUN_0827e410");
int xacGetScaleFactor(unsigned layer, unsigned kind, unsigned index) __asm__("FUN_0827e458");
int xacScaleSize(int value, unsigned layer) __asm__("FUN_0827e49c");
int xacCountDigits(int value) __asm__("FUN_0827f84c");

int xacScale(int value, unsigned layer, unsigned kind, unsigned index)
{
    if ((unsigned short)layer > 7)
        return 0;
    if ((unsigned short)kind > 7)
        return 0;
    if ((unsigned short)index > 7)
        return 0;
    return value * g_scaleTable->m_factors[(layer * 8 + kind) * 8 + index];
}

int xacGetScaleFactor(unsigned layer, unsigned kind, unsigned index)
{
    if ((unsigned short)layer > 7)
        return 0;
    if ((unsigned short)kind > 7)
        return 0;
    if ((unsigned short)index > 7)
        return 0;
    return g_scaleTable->m_factors[(layer * 8 + kind) * 8 + index];
}

int xacScaleSize(int value, unsigned layer)
{
    if (layer < 8)
        return value * g_scaleTable->m_sizes[layer];
    return 0;
}

int xacCountDigits(int value)
{
    if (value <= 0)
        return 0;
    if (value <= 1)
        return 1;
    if (value <= 9)
        return 2;
    return 3;
}

int xacReadScales(char *data)
{
    char *next;
    int i, j, k;
    if (!data)
        return -1;
    next = data + xacReadLong(data + 24);
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            for (k = 0; k < 8; k++) {
                g_scaleData.m_factors[(i * 8 + j) * 8 + k] = xacReadLong(next);
                next += 4;
            }
    next = data + xacReadLong(data + 32);
    for (j = 0; j < 8; j++) {
        g_scaleData.m_sizes[j] = xacReadLong(next);
        next += 4;
    }
    g_scaleTable = &g_scaleData;
    return 0;
}

int xacGetTokenTable(char *data, SXacTokenTable *info)
{
    if (!data || !info)
        return -1;
    info->m_version = XAC_SHORT(data + 20);
    if (info->m_version <= 1) {
        info->m_version = 0;
        info->m_count = 0;
        info->m_data = 0;
        info->m_size = 0;
    } else {
        info->m_count = xacReadLong(data + 64);
        info->m_data = data + xacReadLong(data + 68);
        info->m_size = xacReadLong(data + 72);
    }
    return 0;
}

int xacGetZipTables(int chunk, unsigned parts, SXacNameTables *info)
{
    XAC_ASSERT(info, 856);
    if (!info)
        return -1;
    if (!parts)
        xacTrace(s_zipNoParts);
    if ((parts & 5) != parts) {
        xacTrace(s_zipBadParts);
        return -1;
    }
    if (xacFillZipTables(xacGetZipChunk(chunk), chunk, parts, info)) {
        xacTrace(s_zipFailed);
        return -1;
    }
    return 0;
}

int xacGetAreaTables(int chunk, unsigned parts, SXacNameTables *info)
{
    XAC_ASSERT(info, 930);
    if (!info)
        return -1;
    if (!parts)
        xacTrace(s_areaNoParts);
    if ((parts & 13) != parts) {
        xacTrace(s_areaBadParts);
        return -1;
    }
    if (xacFillAreaTables(xacGetAreaChunk(chunk), chunk, parts, info)) {
        xacTrace(s_areaFailed);
        return -1;
    }
    return 0;
}

int xacGetStreetTables(unsigned type, int chunk, int part, unsigned parts, SXacNameTables *info)
{
    XAC_ASSERT(info, 1010);
    if (!info)
        return -1;
    if (!parts)
        xacTrace(s_streetNoParts);
    type &= 0xf0000000;
    if (type == 0x50000000 || type == 0x60000000 || type == 0x70000000 || type == 0x40000000) {
        if ((parts & 1) != parts) {
            xacTrace(s_streetBadParts);
            return -1;
        }
        char *data = xacGetStreetChunk(chunk, part);
        char *tokens = xacGetTokenChunk();
        char *lettersData = xacGetLetterChunk();
        if (xacFillStreetTables(data, tokens, lettersData, type, chunk, part, parts, info)) {
            xacTrace(s_streetFailed);
            return -1;
        }
        return 0;
    }
    xacTrace(s_streetBadType, type);
    return -1;
}

int xacRefreshStreetTables(SXacNameTables *info)
{
    XAC_ASSERT(info, 1068);
    if (!info)
        return -1;
    char *data = xacGetStreetChunk(info->m_chunk, info->m_part);
    if (!data) {
        xacTrace(s_streetChunk);
        return -1;
    }
    char *tokens = xacGetTokenChunk();
    if (!tokens) {
        xacTrace(s_streetTokens);
        return -1;
    }
    info->m_layers.m_data = tokens + info->m_layers.m_offset;
    info->m_names.m_data = data + info->m_names.m_offset;
    info->m_tokens.m_data = data + info->m_tokens.m_offset;
    info->m_index.m_data = data + info->m_index.m_offset;
    if (info->m_version > 2) {
        char *map = xacGetLetterChunk();
        if (!map) {
            xacTrace(s_streetLetters);
            return -1;
        }
        info->m_letters.m_data = map + info->m_letters.m_offset;
    }
    return 0;
}

int xacGetCenterTables(int chunk, unsigned parts, SXacNameTables *info)
{
    XAC_ASSERT(info, 1122);
    if (!info)
        return -1;
    if (!parts)
        xacTrace(s_centerNoParts);
    if ((parts & 15) != parts) {
        xacTrace(s_centerBadParts);
        return -1;
    }
    char *data = xacGetCenterChunk(chunk);
    char *mmi = xacGetCenterMmiChunk(chunk);
    if (xacFillCenterTables(data, mmi, chunk, parts, info))
        return -1;
    return 0;
}

int xacRefreshCenterTables(SXacNameTables *info)
{
    char *data;
    XAC_ASSERT(info, 1167);
    if (!info)
        return -1;
    if (xacHasPart(info, 0) || xacHasPart(info, 1)) {
        data = xacGetCenterChunk(info->m_chunk);
        if (!data) {
            xacTrace(s_centerChunk);
            return -1;
        }
        info->m_names.m_data = data + info->m_names.m_offset;
        info->m_tokens.m_data = data + info->m_tokens.m_offset;
        info->m_layers.m_data = data + info->m_layers.m_offset;
        info->m_index.m_data = data + info->m_index.m_offset;
        info->m_letters.m_data = data + info->m_letters.m_offset;
        info->m_links.m_data = data + info->m_links.m_offset;
    }
    if (xacHasPart(info, 3) || xacHasPart(info, 2)) {
        data = xacGetCenterMmiChunk(info->m_chunk);
        if (!data) {
            xacTrace(s_centerMmiChunk);
            return -1;
        }
        info->m_numbers.m_data = data + info->m_numbers.m_offset;
        info->m_groups.m_data = data + info->m_groups.m_offset;
    }
    return 0;
}

int xacGetPartTables(char *data, int chunk, int kind, SXacPartTables *info)
{
    short first;
    if (!data || !info)
        return -1;
    if (chunk < 0 || chunk >= xacGetStreetChunkCount())
        return -1;
    if ((unsigned short)(kind - 1) > 3)
        return -1;
    xacGetLetters(chunk, kind, &first, &info->m_letters);
    if (!first && !info->m_letters)
        return -1;
    info->m_chunk = chunk;
    info->m_kind = kind;
    if (kind == 1) {
        info->m_nameCount = 0;
        info->m_names = 0;
        info->m_indexCount = 0;
        info->m_index = 0;
        info->m_size = 0;
    } else {
        info->m_nameCount = xacReadLong(data + 24);
        info->m_names = data + xacReadLong(data + 28);
        info->m_indexCount = xacReadLong(data + 36);
        info->m_index = data + xacReadLong(data + 40);
        info->m_size = xacReadLong(data + 44);
    }
    return 0;
}
