#ifndef CGDBLINEREF_H
#define CGDBLINEREF_H

#pragma interface

class CGdbLineRef {
public:
    enum { InvalidTileId = -1, RawVectorsTillNext = 0x7fff, InvalidRawPos = 0xffff };
    enum { FlagRawRoute = 2, FlagUnknownCount = 32, FlagUnresolvable = 64 };

    CGdbLineRef();

    void clear() __asm__("FUN_08cadd30");
    void setGdbLineReference(int tileId, unsigned short elementIndex, short firstPoint, short lastPoint)
        __asm__("FUN_08cadd60");
    void setRawRouteReference(unsigned short vectorIndex, int tileId, int direction) __asm__("FUN_08caddf4");
    void setRawRouteRange(unsigned short rawRoutePos, unsigned short rawRouteCount) __asm__("FUN_08cb8a48");
    static int compare(const CGdbLineRef *first, const CGdbLineRef *second) __asm__("FUN_08cae2fc");

    void reverse() __asm__("FUN_08cae234");
    int merge(const CGdbLineRef &next) __asm__("FUN_08cade90");
    void setUnresolvable() { m_flags |= FlagUnresolvable; }
    void setCountUnknown(int isUnknown) __asm__("FUN_08cae270");
    void clearDirection() { m_flags &= ~24; }
    void setDirection(int isForward)
    {
        if (isForward == 1)
            m_flags = (m_flags & ~16) | 8;
        else
            m_flags = (m_flags & ~8) | 16;
    }

    int isGdbLineReference() const { return (m_flags >> 1 ^ 1) & 1; }
    int isRawRouteReference() const { return m_flags >> 1 & 1; }
    int isMetaRoute() const { return m_flags >> 2 & 1; }
    int getFlags() const { return m_flags; }
    int needsCoordinateSearch() const
    {
        return isMetaRoute() || (isRawRouteCountUnknown() && m_tileId == InvalidTileId);
    }
    int isForward() const { return m_flags >> 3 & 1; }
    int isBackward() const { return m_flags >> 4 & 1; }
    int hasDirection() const { return (m_flags & 26) != 0; }
    int isUnresolvable() const { return m_flags >> 6 & 1; }
    short getRawRouteCount() const { return m_rawRouteCount; }
    int isRawRouteCountUnknown() const { return m_flags >> 5 & 1; }
    int getTileId() const { return m_tileId; }
    int getRawRoutePos() const { return m_rawRoutePos; }
    int getNextRawRoutePos() const
    {
        if (m_rawRouteCount >= 0)
            return m_rawRoutePos + m_rawRouteCount;
        return InvalidRawPos;
    }
    int containsRawPos(int rawPos) const __asm__("FUN_08cc117c");
    unsigned short getElementIndex() const __asm__("FUN_08cb0f2c");
    short getFirstPoint() const __asm__("FUN_08cb0fac");
    short getLastPoint() const __asm__("FUN_08cb1028");

protected:
    int m_tileId;
    unsigned short m_elementIndex;
    short m_firstPoint;
    short m_lastPoint;
    unsigned short m_rawRoutePos;
    short m_rawRouteCount;
    unsigned char m_flags;

    friend class CGdbConvRoute;
    friend int isSameLine(const CGdbLineRef &first, const CGdbLineRef &second);
};

#endif
