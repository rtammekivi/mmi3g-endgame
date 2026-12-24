/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"
#include "pdrStream.h"

extern const char s_bounds[] __asm__("s_09a1f280");

void copyPdrStream(SPdrStream *stream, const SPdrStream *other)
{
    stream->m_position = other->m_start;
    stream->m_start = other->m_start;
    stream->m_end = other->m_end;
}

int skipPdrText(SPdrStream *stream)
{
    while (stream->m_position < stream->m_end) {
        unsigned char character = *stream->m_position++;
        if (!character)
            return 1;
    }
    return 0;
}

int limitPdrStream(SPdrStream *stream, const char *start, const char *end)
{
    if (start > end || start < stream->m_start || end > stream->m_end) {
        navTrace(&mostNotice, s_bounds, start, stream->m_start, end, stream->m_end);
        return 0;
    }
    stream->m_start = start;
    stream->m_end = end;
    stream->m_position = start;
    return 1;
}

int readPdrInt(SPdrStream *stream, int *value)
{
    if (getPdrSpace(stream) < sizeof(*value))
        return 0;
    *value = 0;
    for (unsigned i = 0; i < sizeof(*value); i++) {
        *value <<= 8;
        *value += (unsigned char)*stream->m_position++;
    }
    return 1;
}

int readPdrShort(SPdrStream *stream, unsigned short *value)
{
    if (getPdrSpace(stream) < sizeof(*value))
        return 0;
    *value = 0;
    for (unsigned i = 0; i < sizeof(*value); i++) {
        *value <<= 8;
        *value += (unsigned char)*stream->m_position++;
    }
    return 1;
}
