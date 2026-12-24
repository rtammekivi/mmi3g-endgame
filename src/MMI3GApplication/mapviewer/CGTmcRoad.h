#ifndef CGTMCROAD_H
#define CGTMCROAD_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *memcpy(void *to, const void *from, unsigned size);

struct CGTmcPoint {
    CGTmcPoint() : m_x(0), m_y(0) {}
    CGTmcPoint(int x, int y) : m_x(x), m_y(y) {}
    CGTmcPoint(const CGTmcPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGTmcPoint &operator=(const CGTmcPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGTmcPointList {
    CGTmcPointList(const CGTmcPointList &other);
    ~CGTmcPointList();
    CGTmcPointList &operator=(const CGTmcPointList &other)
    {
        resize(0, CGTmcPoint());
        if (other.m_count)
            insert(0, other.m_count, &other.at(0));
        return *this;
    }
    void assign(const CGTmcPointList &other) __asm__("FUN_08d13210");
    CGTmcPoint &operator[](int index) { return at(index); }
    CGTmcPoint &at(int index) __asm__("FUN_08d136b0");
    const CGTmcPoint &at(int index) const __asm__("FUN_08d133ec");
    void resize(int n, const CGTmcPoint &fill) __asm__("FUN_0925c85c");
    void reserve(int n) __asm__("FUN_0925c7b0");
    void insert(int index, int n, const CGTmcPoint *points) __asm__("FUN_08d16108");
    void append(const CGTmcPoint &point) { insert(m_count, 1, &point); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcPoint *m_data;
    CGTmcPoint m_default;
};

struct CGTmcRoadEventList {
    void addAll(const CGTmcRoadEventList &other)
    {
        if (other.m_count)
            insert(0, other.m_count, &other.at(0));
    }
    const unsigned short &at(int index) const __asm__("FUN_080860a8");
    void resize(int n, const unsigned short &fill) __asm__("FUN_0806b6c8");
    void insert(int index, int n, const unsigned short *events) __asm__("FUN_08064668");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

struct CGTmcRoadKey {
    int operator==(const CGTmcRoadKey &other) const
    {
        return m_location == other.m_location && m_extent == other.m_extent;
    }

    unsigned short m_country;
    unsigned short m_location;
    unsigned short m_extent;
    char m_6[26];
};

struct CGTmcRoad {
    CGTmcRoad &operator=(const CGTmcRoad &other) __asm__("FUN_09349de4");
    int isSameRoad(const CGTmcRoad &other) const
    {
        return m_direction == other.m_direction && m_side == other.m_side && m_key == other.m_key;
    }

    CGTmcPointList m_points;
    signed char m_direction;
    signed char m_side;
    int m_start;
    int m_end;
    CGTmcRoadEventList m_events;
    CGTmcRoadKey m_key;
};

#endif
