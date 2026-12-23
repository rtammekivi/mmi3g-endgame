/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17SAtlasSurfaceDataC1Ev=0x0924b0c6 _ZdlPv=0x0807e414 */
#include "CAtlasSurfaceData.h"

SAtlasSurfaceData::SAtlasSurfaceData()
    : m_key(0), m_width(0), m_height(0), m_extentX(0), m_extentY(0), m_format(NoFormat), m_level(0)
{
    CGnTraceNull trace;
}

int unpackSurfaceData(const CAtlasSurfaceReader &reader, unsigned long long key, int format, void *memory)
{
    CGnTraceNull trace;
    SAtlasSurfaceData *surface = new (memory) SAtlasSurfaceData;
    if (!surface)
        return 0;
    surface->m_key = key;
    surface->m_level = key >> 54 & 31;
    surface->m_format = format;
    if (readSurfaceData(surface, reader, format))
        return 1;
    operator delete(surface);
    return 0;
}

int surfaceDataSize(const CAtlasSurfaceReader &reader, int format)
{
    CGnTraceNull trace;
    SAtlasField SAtlasSurfaceContainer::*const width = &SAtlasSurfaceContainer::m_width;
    SAtlasField SAtlasSurfaceContainer::*const height = &SAtlasSurfaceContainer::m_height;
    int size = atlasShortReaders[(reader.m_container->*width).m_type](
                   reader.m_data, (reader.m_container->*width).m_width, reader.field(reader.m_container->*width)) *
               atlasShortReaders[(reader.m_container->*height).m_type](
                   reader.m_data, (reader.m_container->*height).m_width, reader.field(reader.m_container->*height));
    unsigned char type = format;
    return sizeof(SAtlasSurfaceData) + size * (surfaceBitsPerPixel[type >> 3 & 1][type >> 5] >> 3);
}
