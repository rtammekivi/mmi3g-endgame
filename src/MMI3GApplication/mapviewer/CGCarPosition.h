#ifndef CGCARPOSITION_H
#define CGCARPOSITION_H

#include "CGMap2DCtrl.h"

struct CGMapTileKey {
    CGMapTileKey() : m_x(0), m_y(0), m_level(0), m_offset(0), m_layer(-18) {}
    CGMapTileKey(const CGMapTileKey &other)
    {
        m_layer = other.m_layer;
        m_x = other.m_x;
        m_y = other.m_y;
        m_level = other.m_level;
        m_offset = other.m_offset;
    }
    void clear()
    {
        m_x = 0;
        m_y = 0;
        m_level = 0;
        m_offset = 0;
        m_layer = -18;
    }
    CGMapTileKey &operator=(const CGMapTileKey &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_level = other.m_level;
        m_offset = other.m_offset;
        m_layer = other.m_layer;
        return *this;
    }

    int m_x;
    int m_y;
    int m_level;
    int m_offset;
    signed char m_layer;
};

struct CGRoadPosition {
    CGRoadPosition() : m_offset(0), m_direction(0) {}
    void clear()
    {
        m_offset = 0;
        m_direction = 0;
    }

    int m_offset;
    int m_direction;
};

class CGCarPosition {
public:
    CGCarPosition();

    CGMapPosition m_car;
    CGMapPosition m_map;
    short m_direction;
    int m_index;
    int m_segment;
    CGRoadPosition m_road;
    CGMapTileKey m_tile;
    int m_offset;
    int m_counter;
};

#endif
