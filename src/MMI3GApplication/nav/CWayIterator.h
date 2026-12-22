#ifndef CWAYITERATOR_H
#define CWAYITERATOR_H

class CWayIterator {
public:
    CWayIterator() __asm__("FUN_0822a308");
    void skipSegment() __asm__("FUN_0822e7d0");

    int m_handle;
    int m_buffer;
    char m_way[896];
    short m_segment;
    unsigned long m_index;
    short m_wayNumber;
    int m_atEnd;
};

bool operator==(const CWayIterator &first, const CWayIterator &second) __asm__("FUN_0822e81c");

#endif
