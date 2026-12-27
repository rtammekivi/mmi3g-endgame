#ifndef CGRAIZEXPANDER_H
#define CGRAIZEXPANDER_H

#include "CGraIZRouteExpander.h"

struct SGraIZWayFlags {
    unsigned int m_unused : 22;
    unsigned int m_isTunnel : 1;
};

struct SGraIZVectInfo {
    enum { Ferry = 0x300 };

    int m_x;
    int m_y;
    signed char m_8;
    signed char m_layer;
    int m_12;
    SGraIZPosition m_end;
    int m_flags0;
    int m_flags1;
    SGraIZWayFlags m_flags2;
    int m_36[4];
};

struct SGraIZRouteVector {
    union {
        unsigned int m_way;
        signed char m_isReverse;
    };
    int m_attributes;
    int m_length;
};

struct SGraIZRoutePoint {
    int m_x;
    int m_y;
    int m_layer;
};

class CGraIZRoute {
public:
    int first() __asm__("FUN_08ecd214");
    int next() __asm__("FUN_08ecd2a8");
    int previous() __asm__("FUN_08ecd33c");
    int position() __asm__("FUN_08eccd98");
    int seek(int position) __asm__("FUN_08ecccf4");
    void open() __asm__("FUN_08ecdb84");
    int isInvalid() __asm__("FUN_08ecce40");

private:
    int m_data[222];
};

class CGraIZRouteExpander {
public:
    int create() __asm__("FUN_08f32a80");
    int findWay(CGraIZRoute *route, int way) __asm__("FUN_08f32ae0");
    int expand(CGraIZRoute *route, unsigned int from, unsigned int to) __asm__("FUN_08f32b34");
    int expand(CGraIZRoute *route, const CGraIZArea *area, int from, int to) __asm__("FUN_08f32d2c");
    int isInside(const CGraIZArea *area, unsigned int way, int isStart) __asm__("FUN_08f32c9c");
    void rewind() __asm__("FUN_08f32f3c");
    int next(CGraIZVector *vector) __asm__("FUN_08f32f50");
    const SGraIZRoutePoint *points(int *count) const __asm__("FUN_08f32fe8");
    int hasTunnel() const __asm__("FUN_08f32acc");
    int hasFerry() const __asm__("FUN_08f2ede4");

private:
    void append(int way);

    int m_firstWay;
    int m_lastWay;
    int m_isStartInside;
    int m_isInside;
    SGraIZRouteVector *m_vectors;
    unsigned int m_capacity;
    unsigned int m_count;
    unsigned int m_index;
    SGraIZRoutePoint *m_points;
    int m_length;
    SGraIZVectInfo m_info;
    int m_92[4];
    int m_isFailed;
    int m_hasTunnel;
    int m_hasFerry;
};

#endif
