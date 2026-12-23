/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 */
#include "CAtlasImageAccessor.h"

extern "C" void *memcpy(void *to, const void *from, size_t size);

void CAtlasImageAccessor::getHeader(unsigned index, SAtlasImageHeader &header) const
{
    CAtlasPointer<SAtlasImageContainerHeader> image;
    image.assign(m_container, &SAtlasImageContainerHeader::m_imageTable, index);
    header.m_width = image.readShort(&SAtlasImageContainerHeader::m_width);
    header.m_height = image.readShort(&SAtlasImageContainerHeader::m_height);
    unsigned char format = image.readByte(&SAtlasImageContainerHeader::m_format);
    if (format != 0) {
        if (format != 147)
            header.m_format = format;
        else
            header.m_format = 115;
    } else {
        header.m_format = 130;
    }
}

void CAtlasImageAccessor::getData(unsigned index, void *data) const
{
    CAtlasPointer<SAtlasImageContainerHeader> image;
    image.assign(m_container, &SAtlasImageContainerHeader::m_imageTable, index);
    unsigned size = image.readInt(&SAtlasImageContainerHeader::m_size);
    const char *pixels = reinterpret_cast<const char *>(image.m_container) + image.m_container->m_pixelOffset;
    memcpy(data, pixels + image.readInt(&SAtlasImageContainerHeader::m_offset), size);
}
