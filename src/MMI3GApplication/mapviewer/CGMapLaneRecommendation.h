#ifndef CGMAPLANERECOMMENDATION_H
#define CGMAPLANERECOMMENDATION_H

#pragma interface

#include "CHBList.h"

struct CGLaneVertex {
    CGLaneVertex() : m_x(0), m_y(0), m_type(0) {}
    ~CGLaneVertex() {}
    CGLaneVertex &operator=(const CGLaneVertex &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_type = other.m_type;
        return *this;
    }

    int m_x;
    int m_y;
    int m_type;
};

struct CGLaneColor {
    CGLaneColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);

    unsigned char m_red;
    unsigned char m_green;
    unsigned char m_blue;
    unsigned char m_alpha;
};

struct CGLaneData {
    unsigned char m_type;
    char m_direction1;
    int m_multiDirection1;
    char m_direction2;
    int m_multiDirection2;
    char m_direction3;
    int m_multiDirection3;
    char m_direction4;
    int m_multiDirection4;
    int m_32[4];
    unsigned char m_highlight;
};

struct CGLaneImageSize {
    int isValid() const { return m_width && m_height; }

    int m_width;
    int m_height;
};

struct CGLaneImageSource {
    int m_0[2];
    CGLaneImageSize m_size;
};

class CGLaneImageSet {
public:
    int hasImages() const;

private:
    const CGLaneImageSource *m_day;
    const CGLaneImageSource *m_night;
};

class CGMapLaneRecommendation {
public:
    int setLanes(const CHBList<CGLaneData> &lanes);

private:
    int m_0[3];
    CHBList<CGLaneData> m_lanes;
};

unsigned directionMask(unsigned char direction);

#endif
