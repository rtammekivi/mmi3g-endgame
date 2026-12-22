/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x08049910 */

#include "xacTrace.h"

typedef struct {
    short m_version;
    short m_offset;
    short m_size;
} SXacStructureHeader;

typedef struct {
    char m_code[4];
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20[14];
    int m_76;
    int m_80;
} SXacStructure;

extern const char s_noStructures[] __asm__("s_094372b8");
extern const char s_badStructure[] __asm__("s_094372ec");
extern char g_structureLock[] __asm__("d_094378bc");

void *memcpy(void *to, const void *from, unsigned size);
const char *xacStructureChunk(void) __asm__("FUN_08eb37b0");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
int xacReadStructureHeader(const char *chunk, SXacStructureHeader *header) __asm__("FUN_08280a5c");
unsigned xacReadLong(const void *data) __asm__("FUN_08277f0a");
int xacGetStructure(int chunk, SXacStructure *structure) __asm__("FUN_08280afc");

static inline short xacReadStructure(int number, SXacStructure *structure)
{
    SXacStructureHeader header;
    const char *data;

    data = xacStructureChunk();
    if (!data) {
        xacTrace(s_noStructures);
        return -1;
    }
    if (number < 0 || number >= xacGetStreetChunkCount()) {
        xacTrace(s_badStructure);
        return -1;
    }
    if (xacReadStructureHeader(data, &header)) {
        return -1;
    }
    data += header.m_offset;
    data += (short)number * header.m_size;
    memcpy(structure->m_code, data, 4);
    structure->m_8 = xacReadLong(data + 4);
    structure->m_12 = xacReadLong(data + 8);
    structure->m_20[0] = xacReadLong(data + 12);
    structure->m_20[1] = xacReadLong(data + 16);
    structure->m_20[2] = xacReadLong(data + 20);
    structure->m_20[3] = xacReadLong(data + 24);
    structure->m_20[4] = xacReadLong(data + 28);
    structure->m_20[5] = xacReadLong(data + 32);
    structure->m_20[6] = xacReadLong(data + 36);
    structure->m_20[7] = xacReadLong(data + 40);
    structure->m_20[8] = xacReadLong(data + 44);
    structure->m_20[9] = xacReadLong(data + 48);
    structure->m_20[10] = xacReadLong(data + 52);
    structure->m_20[11] = xacReadLong(data + 56);
    structure->m_20[12] = xacReadLong(data + 60);
    structure->m_20[13] = xacReadLong(data + 64);
    if (header.m_size < 76) {
        structure->m_4 = 0;
        structure->m_16 = 0;
        structure->m_76 = 0;
        structure->m_80 = 0;
    } else {
        structure->m_4 = xacReadLong(data + 68);
        structure->m_16 = xacReadLong(data + 72);
        if (header.m_size < 84) {
            structure->m_76 = 0;
            structure->m_80 = 0;
        } else {
            structure->m_76 = xacReadLong(data + 76);
            structure->m_80 = xacReadLong(data + 80);
        }
    }
    return 0;
}

int xacGetStructure(int number, SXacStructure *structure)
{
    int result;

    xacLock(g_structureLock);
    result = xacReadStructure(number, structure);
    xacUnlock(g_structureLock, 4574);
    return result;
}
