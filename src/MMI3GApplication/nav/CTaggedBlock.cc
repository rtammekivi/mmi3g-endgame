/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strncmp */
/* asmtree-syms: strncmp=0x0804b0cc */
#include "CStreamData.h"

extern "C" int strncmp(const char *first, const char *second, unsigned size);

extern const char g_tooLong[] __asm__("s_09a1ea80");
extern const char g_noLength[] __asm__("s_09a1eab4");
extern const char g_noChecksumSpace[] __asm__("s_09a1eae0");
extern const char g_noChecksum[] __asm__("s_09a1eb20");
extern const char g_emptyName[] __asm__("s_09a1eb54");
extern const char g_directoryTag[] __asm__("s_09a1eb7c");
extern const char g_routeTag[] __asm__("s_09a1eb90");
extern const char g_thirdTag[] __asm__("s_09a1eba4");
extern const char g_emptyTag[] __asm__("s_09a1ebb8");
extern const char g_commentTag[] __asm__("s_09a1ebe4");
extern const char g_directoryRouteTag[] __asm__("s_09a1ebf0");
extern const char g_twidTag[] __asm__("s_09a1ebfc");
extern const char g_positionTag[] __asm__("s_09a1ec08");
extern const char g_viaTag[] __asm__("s_09a1ec14");

int CTaggedBlock::read(CStreamData *stream, int tagSize)
{
    const char *tag = stream->getPosition();
    int isKnown = tagSize == CFileBlock::TagSize || tagSize == CDirectoryBlock::TagSize;
    if (isKnown) {
        m_tag = tag;
        if (stream->setPosition(tag + tagSize)) {
            unsigned size;
            if (stream->readInteger(&size)) {
                if (size <= stream->getAvailable()) {
                    stream->setPosition(stream->getPosition() + size);
                    m_stream = *stream;
                    return m_stream.init(tag, stream->getPosition());
                } else {
                    warnStream(&g_streamWarning, g_tooLong, size, stream->getAvailable());
                }
            } else {
                warnStream(&g_streamWarning, g_noLength);
            }
        }
    }
    return 0;
}

int CFileBlock::read(CStreamData *stream)
{
    m_kind = Unknown;
    if (!CTaggedBlock::read(stream, TagSize))
        return 0;
    if (!m_stream.setPosition(m_stream.getEnd() - ChecksumSize)) {
        warnStream(&g_streamWarning, g_noChecksumSpace);
        return 0;
    }
    unsigned checksum;
    if (!m_stream.readInteger(&checksum)) {
        warnStream(&g_streamWarning, g_noChecksum);
        return 0;
    }
    if (!*m_tag) {
        warnStream(&g_streamWarning, g_emptyName);
        return 0;
    }
    if (strncmp(m_tag, g_directoryTag, TagSize) == 0)
        m_kind = Directory;
    else if (strncmp(m_tag, g_routeTag, TagSize) == 0)
        m_kind = Route;
    else if (strncmp(m_tag, g_thirdTag, TagSize) == 0)
        m_kind = Third;
    else
        m_kind = Unknown;
    return 1;
}

int CDirectoryBlock::read(CStreamData *stream)
{
    m_kind = Unknown;
    if (!CTaggedBlock::read(stream, TagSize))
        return 0;
    if (!*m_tag) {
        warnStream(&g_streamWarning, g_emptyTag);
        return 0;
    }
    if (strncmp(m_tag, g_commentTag, TagSize) == 0)
        m_kind = Comment;
    else if (strncmp(m_tag, g_directoryRouteTag, TagSize) == 0)
        m_kind = Route;
    else if (strncmp(m_tag, g_twidTag, TagSize) == 0)
        m_kind = Twids;
    else if (strncmp(m_tag, g_positionTag, TagSize) == 0)
        m_kind = Positions;
    else if (strncmp(m_tag, g_viaTag, TagSize) == 0)
        m_kind = Vias;
    else
        m_kind = Unknown;
    return 1;
}
