#ifndef CGIZMANEUVERARRAY_H
#define CGIZMANEUVERARRAY_H

struct FILE;
class CHBByteArray;
struct CGManeuverTile;
class CGManeuverPath;

struct CGManeuver {
    enum Kind { TurnLeft = 1, TurnRight = 2, Roundabout = 3, Destination = 4 };
    enum State { Hidden = 0, Single = 1, Combined = 2 };

    CGManeuver();
    unsigned kind() const { return m_flags & 7; }
    int isTurn() const { return kind() == TurnLeft || kind() == TurnRight; }
    int isCombinedBefore() const { return m_flags >> 3 & 1; }
    int isCombinedAfter() const { return m_flags >> 4 & 1; }
    int isCombined() const { return isCombinedBefore() || isCombinedAfter(); }

    unsigned short m_id;
    int m_pointX;
    int m_pointY;
    int m_entryX;
    int m_entryY;
    int m_exitX;
    int m_exitY;
    int m_centreX;
    int m_centreY;
    unsigned short m_length;
    unsigned m_distanceToNext;
    unsigned short m_radius;
    unsigned m_flags;
    int m_34;
    unsigned char m_state;
};

class CGIZManeuverArray {
public:
    CGIZManeuverArray();
    void load(const CHBByteArray &data) __asm__("FUN_08d566e8");
    unsigned short id(int index) const { return m_maneuvers[index].m_id; }
    unsigned kind(int index) const { return m_maneuvers[index].kind(); }
    unsigned char count() const { return m_count; }
    const CGManeuver &operator[](int index) const { return m_maneuvers[index]; }
    const CGManeuver *find(unsigned short id) const __asm__("FUN_08d566a4");
    int contains(unsigned short id) const __asm__("FUN_08d56644");
    void select(const CGManeuverTile *tiles, unsigned amount, unsigned maxDistance, unsigned char mode,
                int withRoundabouts, int ignoreInfo) __asm__("FUN_08d56834");
    void write(unsigned id, FILE *file, unsigned char amount) const __asm__("FUN_08d56f94");
    int findNextIntersection(const CGManeuverTile *tiles, int amount, int &bottom, int &top, int &left, int &right,
                             unsigned short *ids, unsigned char &combination, const CGManeuverPath &path,
                             unsigned minimumRadius) const __asm__("FUN_08d56b3c");

private:
    int isLast(int index) const
    {
        const int last = index == m_count - 1 && index != 0;
        return last;
    }

    enum { SelectAll = 1, SelectCombined = 2 };
    enum { Capacity = 10 };

    unsigned char m_count;
    CGManeuver m_maneuvers[Capacity];
    int m_25c;
};

#endif
