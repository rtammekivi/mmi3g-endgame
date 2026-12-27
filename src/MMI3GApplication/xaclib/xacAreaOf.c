/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacNameTables.h"
#include "xacTrace.h"

extern const char s_nameSource[] __asm__("s_09433b14");
#define XAC_SOURCE_FILE s_nameSource
#define XAC_NO_NAME 0x3ffff

unsigned xacNameId(unsigned type, int area, int number) __asm__("FUN_082828dc");
int xacIsNameId(unsigned name) __asm__("FUN_08282790");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");

int xacAreaOf(SXacNameTables *chunk, int index) __asm__("FUN_08278cd0");

int xacAreaOf(SXacNameTables *chunk, int index)
{
    const unsigned char *data;

    if (!chunk) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 679);
        return XAC_NO_NAME;
    }
    if (!xacIsNameId(xacNameId(chunk->m_type, chunk->m_chunk, index)))
        return XAC_NO_NAME;
    data = (const unsigned char *)chunk->m_numbers.m_data;
    data += index * 3;
    index = data[0] & 3;
    index <<= 8;
    index |= data[1];
    index <<= 8;
    index |= data[2];
    return xacNameIndex(index);
}
