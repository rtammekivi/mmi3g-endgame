/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: stricmp=0x0804a764 */

#include "xacIniReader.h"

int stricmp(const char *, const char *);

extern const char s_buildInfosChunk[] __asm__("s_09437bf8");

const char *xacBuildInfoChunk(void) __asm__("FUN_08eb398c");
int xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacReadIniEntry(SXacIniReader *reader, SXacIniEntry *entry) __asm__("FUN_08281fdc");

int xacFirstIniEntry(SXacIniReader *reader, SXacIniEntry *entry) __asm__("FUN_08282170");

static inline short xacOpenBuildInfos(SXacIniReader *reader, const char *chunk)
{
    int size;
    int start;

    if (!reader | !chunk)
        return -1;
    if (stricmp(chunk, s_buildInfosChunk))
        return -1;
    size = xacReadLong(chunk + 16);
    reader->m_line = (unsigned char)chunk[20] << 8 | (unsigned char)chunk[21];
    start = xacReadLong(chunk + 24);
    if ((reader->m_line <= 0) | (start > size))
        return -1;
    reader->m_reserved = (int)chunk;
    reader->m_buffer = (char *)chunk + start;
    reader->m_end = chunk + size + 20;
    return 0;
}

int xacFirstIniEntry(SXacIniReader *reader, SXacIniEntry *entry)
{
    if (!reader | !entry)
        return -1;
    if (xacOpenBuildInfos(reader, xacBuildInfoChunk()))
        return -1;
    reader->m_token = reader->m_buffer;
    reader->m_position = reader->m_buffer;
    return xacReadIniEntry(reader, entry);
}
