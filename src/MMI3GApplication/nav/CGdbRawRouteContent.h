#ifndef CGDBRAWROUTECONTENT_H
#define CGDBRAWROUTECONTENT_H

struct SRoutePoint {
    int isSet() const { return m_x | m_y; }

    int m_x;
    int m_y;
};

struct SRouteVector {
    int m_0;
    int m_x;
    int m_y;
};

struct SRouteBox {
    void clear()
    {
        m_left = 0x7fffffff;
        m_bottom = 0x7fffffff;
        m_right = 0x80000000;
        m_top = 0x80000000;
    }

    template <class T> void add(const T &point)
    {
        if (point.m_x < m_left)
            m_left = point.m_x;
        if (point.m_y < m_bottom)
            m_bottom = point.m_y;
        if (point.m_x > m_right)
            m_right = point.m_x;
        if (point.m_y > m_top)
            m_top = point.m_y;
    }

    void add(const SRouteBox &box)
    {
        if (box.m_left < m_left)
            m_left = box.m_left;
        if (box.m_bottom < m_bottom)
            m_bottom = box.m_bottom;
        if (box.m_right > m_right)
            m_right = box.m_right;
        if (box.m_top > m_top)
            m_top = box.m_top;
    }

    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

class CGdbRawRouteContent {
public:
    CGdbRawRouteContent(int size, int vectors, int boxes);
    void clear() __asm__("FUN_08ca92a4");
    void setStart(int mode, const SRoutePoint &start) __asm__("FUN_08ca94e0");
    void setEnd(const SRoutePoint &end) __asm__("FUN_08ca9534");
    void setBackwardStart(int limit, int mode, const SRoutePoint &start) __asm__("FUN_08ca9596");
    void buildBoxes() __asm__("FUN_08ca90ec");
    void getBounds(unsigned iFromVectorIndex, unsigned iToVectorIndex, SRouteBox &box) const __asm__("FUN_08ca92fc");
    int findVectorInArea(int left, int bottom, int right, int top, int margin, int isWithEnds) __asm__("FUN_08ca9660");
    int findVector(int id, int x, int y, int isNear, int start) const __asm__("FUN_08ca9820");
    int moveAlong(unsigned id, int isExact, int index, int x, int y, int distance, int isOnRoute, int *movedIndex, int *movedX, int *movedY) __asm__("FUN_08ca99b4");
    void setBackwardEnd(const SRoutePoint &end) __asm__("FUN_08ca95fa");

private:
    const SRouteVector *vectors() const
    {
        return reinterpret_cast<const SRouteVector *>(reinterpret_cast<const char *>(this) + m_vectorOffset);
    }

    int segmentCount() const { return m_vectorCount - 1; }
    const SRouteVector &vector(int index) const { return vectors()[index]; }
    SRouteBox *boxes() { return reinterpret_cast<SRouteBox *>(reinterpret_cast<char *>(this) + m_boxOffset); }
    const SRouteBox *boxes() const { return reinterpret_cast<const SRouteBox *>(reinterpret_cast<const char *>(this) + m_boxOffset); }

    int m_0;
    int m_id;
    int m_8;
    char m_12;
    char m_13;
    int m_16;
    int m_20;
    int m_24;
    int m_backwardLimit;
    int m_mode;
    int m_backwardMode;
    SRoutePoint m_start;
    SRoutePoint m_position;
    SRoutePoint m_end;
    SRoutePoint m_target;
    SRoutePoint m_backwardStart;
    SRoutePoint m_backwardPosition;
    SRoutePoint m_backwardEnd;
    SRoutePoint m_backwardTarget;
    int m_104;
    int m_vectorCount;
    int m_size;
    int m_vectorOffset;
    int m_hasBoxes;
    SRouteBox m_box;
    int m_boxOffset;
};

#endif
