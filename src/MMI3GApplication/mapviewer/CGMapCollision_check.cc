/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CGMapName;

struct SGCollisionRect {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    SGCollisionRect *m_next;
};

struct SGCollisionEntry {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    SGCollisionEntry *m_next;
    SGCollisionEntry *m_previous;
    int m_type;
    unsigned m_layer;
    short m_element;
    CGMapName *m_name;
    SGCollisionRect *m_rects;
};

struct SGCollisionHit {
    CGMapName *m_name;
    int m_isBelow;
};

class CGPriorityTable {
public:
    unsigned char distance(unsigned first, unsigned second) const
    {
        unsigned char distance = 0;
        if (m_rows) {
            int row = m_rowCount - 1;
            int column = m_columnCount - 1;
            if (first >= m_firstFrom && first <= m_firstTo)
                row = first - m_firstFrom;
            if (second >= m_secondFrom && second <= m_secondTo)
                column = second - m_secondFrom;
            distance = m_rows[row][column];
        }
        return distance;
    }

private:
    unsigned char **m_rows;
    unsigned m_firstFrom;
    unsigned m_firstTo;
    unsigned m_secondFrom;
    unsigned m_secondTo;
    int m_rowCount;
    int m_columnCount;
};

static inline int areBoth(int first, int second) { return first & second; }

enum { TypeCount = 13 };

struct SGCollisionRule {
    int m_alpha;
    int m_kindAt[TypeCount];
    int m_positionOf[TypeCount];
    int m_isHidden[TypeCount];
    int m_priorities[TypeCount];
    int m_mayOverlap[TypeCount][TypeCount];
};

class CGMapCollision {
public:
    enum { ResultFree = 0, ResultOverlap = 1, ResultOccupied = 2, ResultLayerOccupied = 3 };

    virtual ~CGMapCollision();
    virtual int check(int left, int top, int right, int bottom, int type, short element, int wantedType, SGCollisionHit *hits,
                      unsigned maximum, unsigned id) __asm__("FUN_092a1024");

private:
    int distance(const SGCollisionEntry *entry, int type, short element) const
    {
        int isSwapped = type > entry->m_type;
        const CGPriorityTable *table = m_tables[isSwapped ? entry->m_type * TypeCount + type : type * TypeCount + entry->m_type];
        if (!table)
            return 0;
        return table->distance(isSwapped ? entry->m_element : element, isSwapped ? element : entry->m_element);
    }

    SGCollisionEntry *m_entries;
    int m_8[3];
    unsigned char m_highestPriority;
    int m_isActive;
    CGPriorityTable *m_tables[TypeCount * TypeCount];
    SGCollisionRule *m_rule;
};

int CGMapCollision::check(int left, int top, int right, int bottom, int type, short element, int wantedType, SGCollisionHit *hits,
                          unsigned maximum, unsigned id)
{
    if (!m_isActive)
        return ResultFree;
    unsigned count = 0;
    SGCollisionEntry *entry = m_entries;
    int result = ResultFree;
    if (wantedType < 0) {
        for (; entry; entry = entry->m_next) {
            if (areBoth(top > entry->m_bottom + m_highestPriority, count >= maximum))
                break;
            int space = distance(entry, type, element);
            if (left - space <= entry->m_right && right + space >= entry->m_left && top - space <= entry->m_bottom
                && bottom + space >= entry->m_top) {
                for (SGCollisionRect *rect = entry->m_rects; rect; rect = rect->m_next) {
                    if (left - space <= rect->m_right && right + space >= rect->m_left && top - space <= rect->m_bottom
                        && bottom + space >= rect->m_top) {
                        if (areBoth(hits != 0, count < maximum)) {
                            hits[count].m_name = entry->m_name;
                            int isBelow = 0;
                            int first = m_rule->m_positionOf[entry->m_type];
                            int second = m_rule->m_positionOf[type];
                            if (first < second || (first == second && entry->m_layer > id))
                                isBelow = 1;
                            hits[count].m_isBelow = isBelow;
                            count++;
                        }
                        if (!m_rule->m_mayOverlap[entry->m_type][type]) {
                            if (count >= maximum)
                                return ResultOccupied;
                            result = ResultOccupied;
                        } else if (result != ResultOccupied) {
                            result = ResultOverlap;
                        }
                    }
                }
            }
        }
    } else {
        for (; entry; entry = entry->m_next) {
            if (areBoth(top > entry->m_bottom + m_highestPriority, count >= maximum))
                break;
            int space = distance(entry, type, element);
            if (entry->m_type == wantedType && left - space <= entry->m_right && right + space >= entry->m_left
                && top - space <= entry->m_bottom && bottom + space >= entry->m_top) {
                for (SGCollisionRect *rect = entry->m_rects; rect; rect = rect->m_next) {
                    if (left - space <= rect->m_right && right + space >= rect->m_left && top - space <= rect->m_bottom
                        && bottom + space >= rect->m_top) {
                        if (areBoth(hits != 0, count < maximum)) {
                            hits[count].m_name = entry->m_name;
                            int isBelow = 0;
                            int first = m_rule->m_positionOf[entry->m_type];
                            int second = m_rule->m_positionOf[type];
                            if (first < second || (first == second && entry->m_layer > id))
                                isBelow = 1;
                            hits[count].m_isBelow = isBelow;
                            count++;
                        }
                        if (count >= maximum)
                            return ResultLayerOccupied;
                        result = ResultOccupied;
                    }
                }
            }
        }
    }
    return result;
}
