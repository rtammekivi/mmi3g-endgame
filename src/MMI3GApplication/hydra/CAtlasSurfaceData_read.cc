/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CAtlasSurfaceData.h"

typedef void (*AtlasPackedReader)(const char *data, unsigned index, const char *field, int count, void *target,
                                  int stride);
extern AtlasPackedReader atlasPackedReaders[] __asm__("d_09a5d8c8");

enum { FinestLevel = 31, BlockSize = 256 };

inline void readPacked(short *target, const CAtlasSurfaceReader &reader, const SAtlasIndexArray &array, unsigned index,
                       int count)
{
    const char *data = reader.m_data;
    data += *reinterpret_cast<const int *>(data + array.m_dataOffset);
    atlasPackedReaders[array.m_type](data, index, reinterpret_cast<const char *>(reader.m_container) + array.m_offset,
                                     count, target, sizeof(short));
}

inline int toUnits(double degrees)
{
    return static_cast<int>(degrees * 10000000.0);
}

bool readSurfaceData(SAtlasSurfaceData *surface, const CAtlasSurfaceReader &reader, int format)
{
    CGnTraceNull trace;
    bool isRead = surface->m_level <= FinestLevel;
    if (isRead) {
        surface->m_width = reader.readShort(&SAtlasSurfaceContainer::m_width);
        surface->m_height = reader.readShort(reader.m_container->m_height) + 0;
        unsigned scale = 1 << (FinestLevel - surface->m_level);
        double extentX = surface->m_width / static_cast<double>(scale) * 360.0;
        double extentY = surface->m_height / static_cast<double>(scale) * 360.0;
        surface->m_extentX = toUnits(extentX);
        surface->m_extentY = toUnits(extentY);
        CAtlasSurfaceReader position(reader.m_container, reader.m_data + reader.m_container->m_positions);
        surface->m_bounds.m_minimum.m_x = position.readCoordinate(&SAtlasSurfaceContainer::m_left);
        surface->m_bounds.m_minimum.m_y = position.readCoordinate(&SAtlasSurfaceContainer::m_bottom);
        surface->m_bounds.m_maximum.m_x = surface->m_bounds.m_minimum.m_x + surface->m_extentX;
        surface->m_bounds.m_maximum.m_y = surface->m_bounds.m_minimum.m_y + surface->m_extentY;
        unsigned char *pixels = reinterpret_cast<unsigned char *>(surface + 1);
        isRead = pixels != 0;
        if (isRead) {
            switch (format) {
            case SAtlasSurfaceData::Rgb565: {
                unsigned size = surface->m_width * surface->m_height;
                unsigned red = reader.readInt(reader.m_container->m_red.m_count);
                unsigned green;
                unsigned blue;
                if (red != size || (green = reader.readInt(reader.m_container->m_green.m_count)) != red ||
                    (blue = reader.readInt(reader.m_container->m_blue.m_count)) != green) {
                    isRead = false;
                } else {
                    unsigned index = blue - surface->m_width;
                    int lines = surface->m_height;
                    do {
                        short components[3][BlockSize];
                        readPacked(components[0], reader, reader.m_container->m_red, index, surface->m_width);
                        readPacked(components[1], reader, reader.m_container->m_green, index, surface->m_width);
                        readPacked(components[2], reader, reader.m_container->m_blue, index, surface->m_width);
                        const short *r = components[0];
                        const short *g = components[1];
                        const short *b = components[2];
                        int i = surface->m_width;
                        do {
                            *reinterpret_cast<unsigned short *>(pixels) = *r++ << 10 | *g++ << 5 | *b++;
                            pixels += 2;
                            i--;
                        } while (i > 0);
                        index -= surface->m_width;
                        lines--;
                    } while (lines > 0);
                }
                break;
            }
            case SAtlasSurfaceData::Rgb888: {
                unsigned size = surface->m_width * surface->m_height;
                unsigned red = reader.readInt(reader.m_container->m_red.m_count);
                unsigned green;
                unsigned blue;
                if (red != size || (green = reader.readInt(reader.m_container->m_green.m_count)) != red ||
                    (blue = reader.readInt(reader.m_container->m_blue.m_count)) != green) {
                    isRead = false;
                } else {
                    unsigned index = blue - surface->m_width;
                    int lines = surface->m_height;
                    do {
                        short components[3][BlockSize];
                        readPacked(components[0], reader, reader.m_container->m_red, index, surface->m_width);
                        readPacked(components[1], reader, reader.m_container->m_green, index, surface->m_width);
                        readPacked(components[2], reader, reader.m_container->m_blue, index, surface->m_width);
                        const short *r = components[0];
                        const short *g = components[1];
                        const short *b = components[2];
                        int i = surface->m_width;
                        do {
                            *pixels++ = *r++;
                            *pixels++ = *g++;
                            *pixels++ = *b++;
                            i--;
                        } while (i > 0);
                        index -= surface->m_width;
                        lines--;
                    } while (lines > 0);
                }
                break;
            }
            }
        }
    }
    return isRead;
}
