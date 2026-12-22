#ifndef CGDBLINEREFUPDATES_H
#define CGDBLINEREFUPDATES_H

#pragma interface

class CGdbLineState {
public:
    int isForward() const { return m_isForward; }
    int isBackward() const { return m_isBackward; }
    void reverse()
    {
        if (isForward()) {
            m_isForward = 0;
            m_isBackward = 1;
        } else if (isBackward()) {
            m_isBackward = 0;
            m_isForward = 1;
        }
    }

private:
    unsigned char m_isAtEnd : 1;
    unsigned char m_isRawRoute : 1;
    unsigned char m_isExact : 1;
    unsigned char m_isForward : 1;
    unsigned char m_isBackward : 1;
    unsigned char m_reserved : 3;
};

class CGdbLineRef {
public:
    CGdbLineRef();
    void clear() __asm__("FUN_08cadd30");
    void setGdbLineReference(int tile, short line, short from, short to) __asm__("FUN_08cadd60");
    int isGdbLineReference() const { return !(m_state & RAW_ROUTE_BIT); }
    void setRawRouteReference(short vector, int tile, int isExact) __asm__("FUN_08caddf4");
    void setToEndOfLine(int isAtEnd) __asm__("FUN_08cae270");
    static int compare(const CGdbLineRef *first, const CGdbLineRef *second) __asm__("FUN_08cae2fc");
    void reverse() __asm__("FUN_08cae234");

private:
    CGdbLineState &state() { return reinterpret_cast<CGdbLineState &>(m_state); }

    enum {
        WHOLE_LINE = 1,
        RAW_ROUTE_BIT = 2,
        RAW_ROUTE = 7,
        EXACT = 4,
        DIRECTION_BITS = 0xf8
    };

    int m_tile;
    short m_line;
    short m_from;
    short m_to;
    unsigned short m_rawVector;
    short m_vectorCount;
    unsigned char m_state;
};

#endif
