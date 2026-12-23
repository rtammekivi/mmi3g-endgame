#ifndef CATLASSURFACEDATA_H
#define CATLASSURFACEDATA_H

#pragma interface

#include "CAtlasFields.h"

typedef __SIZE_TYPE__ size_t;
inline void *operator new(size_t, void *memory) throw() { return memory; }

struct SAtlasSurfaceContainer {
    int m_0[77];
    SAtlasField m_left;
    SAtlasField m_bottom;
    int m_332[40];
    int m_positions;
    int m_496[9];
    SAtlasField m_width;
    SAtlasField m_height;
    SAtlasIndexArray m_red;
    SAtlasIndexArray m_green;
    SAtlasIndexArray m_blue;
};

typedef CAtlasPointer<SAtlasSurfaceContainer> CAtlasSurfaceReader;

struct SAtlasSurfacePoint {
    SAtlasSurfacePoint() : m_x(0), m_y(0) {}

    int m_x;
    int m_y;
};

struct SAtlasSurfaceBounds {
    SAtlasSurfacePoint m_minimum;
    SAtlasSurfacePoint m_maximum;
};

struct SAtlasSurfaceData {
    SAtlasSurfaceData();

    enum { NoFormat = 255, Rgb565 = 98, Rgb888 = 130 };

    unsigned long long m_key;
    SAtlasSurfaceBounds m_bounds;
    unsigned short m_width;
    unsigned short m_height;
    int m_extentX;
    int m_extentY;
    int m_format;
    unsigned char m_level;
};

extern const unsigned char surfaceBitsPerPixel[][8] __asm__("d_099f2b38");

int surfaceDataSize(const CAtlasSurfaceReader &reader, int format) __asm__("FUN_0924a9f0");
bool readSurfaceData(SAtlasSurfaceData *surface, const CAtlasSurfaceReader &reader, int format) __asm__("FUN_0924a55c");
int unpackSurfaceData(const CAtlasSurfaceReader &reader, unsigned long long key, int format, void *memory)
    __asm__("FUN_0924b100");

#endif
