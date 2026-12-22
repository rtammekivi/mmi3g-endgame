#ifndef CWAYPOSITION_H
#define CWAYPOSITION_H

struct CWayPoint {
    int m_wayId;
    int m_segment;
    int m_offset;
};

class CWayPosition {
public:
    CWayPosition() __asm__("FUN_0820e17c");
    CWayPosition(const CWayPoint &point) __asm__("FUN_08208230");
    void clear() __asm__("FUN_08208248");
    int isValid() const __asm__("FUN_0820e15e");

    int m_wayId;
    int m_segment;
    int m_offset;
};

#endif
