#ifndef CGGRJOBGEOMETRY_H
#define CGGRJOBGEOMETRY_H

#pragma interface

class CGGRCounters {
public:
    CGGRCounters();
    virtual ~CGGRCounters();

private:
    int m_4[10];
};

class CGGRTileCounters : public CGGRCounters {
public:
    CGGRTileCounters();
    virtual ~CGGRTileCounters();
    void moveOffsets(int distance) __asm__("FUN_093206ac");

private:
    int m_first[3];
    int m_last[3];
    int m_offset[3];
    int m_count[3];
};

#endif
