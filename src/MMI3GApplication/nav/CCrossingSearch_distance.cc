/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
struct SNavPoint {
    int m_x;
    int m_y;
    int m_z;
};

struct SCrossingBranch {
    int m_way;
    int m_4[3];
    unsigned m_kind;
    unsigned m_flags;
    int m_24[7];
    short m_52;
    char m_isReverse;
};

struct SCrossingTree {
    enum { BranchAmount = 12 };

    int m_0[4];
    SNavPoint m_point;
    int m_28[10];
    short m_count;
    SCrossingBranch m_branches[BranchAmount];
};

struct SCrossingLink {
    SNavPoint m_start;
    int m_12;
    SNavPoint m_end;
    int m_28[10];
};

extern const SNavPoint noPosition __asm__("d_0943586c");

int readCrossingTree(int way, int isReverse, SCrossingTree *tree) __asm__("FUN_082700f0");
int readCrossingLink(int way, int isReverse, SCrossingLink *link) __asm__("FUN_082731a4");
int getPointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");

static inline int isSet(int value)
{
    return value;
}

static inline int isWithin(int index, int amount, int maximum)
{
    return index < amount && amount <= maximum;
}

static inline int flagWay(int flag, int way)
{
    return way | flag;
}

class CCrossingSearch {
public:
    int getDistance(const int *way, int hasSecondName) __asm__("FUN_0938b81c");

private:
    enum { WayAmount = 256, Unknown = -1, Unlimited = 0x7fffffff };

    enum { WayMask = 0xffff7ffe };

    bool isInside(const SNavPoint &point) const __asm__("FUN_0938b57e");
    int getScore(int way, int isFirst) __asm__("FUN_0938b5c4");

    int m_0[2];
    SNavPoint m_center;
    int m_20[7];
    SNavPoint m_position;
    SCrossingLink m_link;
    int m_name;
    int m_crossing;
    int m_distance;
};

int CCrossingSearch::getDistance(const int *const way, int hasSecondName)
{
    if (readCrossingLink(*way, 1, &m_link) == Unknown)
        return Unlimited;
    SNavPoint position = noPosition;
    SNavPoint start = noPosition;
    SNavPoint end = noPosition;
    unsigned ways[WayAmount];
    SCrossingTree tree;
    int amount = 0;
    int distance;
    int current;
    int index = 0;
    char isReverse;
    bool isFound = false;
    int score = 0;
    if (!isInside(m_link.m_start) && !isInside(m_link.m_end))
        return Unlimited;
    for (isReverse = 0; isReverse <= 1 && !isFound; isReverse++) {
        if (readCrossingTree(*way, isReverse, &tree) == 0) {
            if (m_center.m_x == 0 && m_center.m_y == 0) {
                start = m_link.m_start;
                end = m_link.m_end;
            }
            for (int i = 0; i < tree.m_count; i++) {
                if (tree.m_branches[i].m_way != *way) {
                    if (getScore(tree.m_branches[i].m_way, 1) != Unknown) {
                        position = tree.m_point;
                        isFound = true;
                        break;
                    }
                    if ((tree.m_branches[i].m_flags >> 24) & 1 || (tree.m_branches[i].m_flags >> 21) & 1 || (tree.m_branches[i].m_flags >> 22) & 1 ||
                        (tree.m_branches[i].m_flags >> 20) & 1 || (tree.m_branches[i].m_flags >> 23) & 1 || (tree.m_branches[i].m_kind >> 8) & 3 ||
                        (hasSecondName && getScore(tree.m_branches[i].m_way, 0) != Unknown)) {
                        if (amount >= WayAmount)
                            break;
                        ways[amount] = flagWay(tree.m_branches[i].m_isReverse == 1, tree.m_branches[i].m_way);
                        amount++;
                    }
                }
            }
        }
    }
    while (isWithin(index, amount, WayAmount - 1) && !isFound) {
        current = ways[index] & WayMask;
        int direction = ways[index] & 1;
        index++;
        if (readCrossingTree(current, direction, &tree) == 0) {
            if (m_center.m_x != 0 || m_center.m_y != 0) {
                if (getPointDistance(&tree.m_point, &m_center) > m_distance)
                    continue;
            } else {
                int first = getPointDistance(&tree.m_point, &m_center);
                int second = getPointDistance(&tree.m_point, &m_center);
                distance = first < second ? first : second;
                if (distance > m_distance)
                    continue;
            }
            int isDone = isInside(tree.m_point);
            isDone ^= 1;
            for (int i = 0; i < tree.m_count && !isSet(isDone); i++) {
                if (tree.m_branches[i].m_way != current) {
                    score = getScore(tree.m_branches[i].m_way, 1);
                    if (score == 0) {
                        position = tree.m_point;
                        isFound = true;
                        break;
                    }
                    if (score >= 0) {
                        if (score <= 2)
                            position = tree.m_point;
                    }
                    if ((tree.m_branches[i].m_flags >> 24) & 1 || (tree.m_branches[i].m_flags >> 21) & 1 || (tree.m_branches[i].m_flags >> 22) & 1 ||
                        (tree.m_branches[i].m_flags >> 20) & 1 || (tree.m_branches[i].m_flags >> 23) & 1 || (tree.m_branches[i].m_kind >> 8) & 3 ||
                        (hasSecondName && getScore(tree.m_branches[i].m_way, 0) != Unknown)) {
                        if (amount < WayAmount) {
                            ways[amount] = flagWay(tree.m_branches[i].m_isReverse == 1, tree.m_branches[i].m_way);
                            for (int j = 0; j < amount; j++) {
                                if ((ways[j] & WayMask) == tree.m_branches[i].m_way) {
                                    amount--;
                                    isDone = 1;
                                }
                            }
                            amount++;
                        } else {
                            isDone = 1;
                        }
                    }
                }
            }
        }
    }
    distance = Unlimited;
    if (position.m_x != 0 || position.m_y != 0) {
        if (m_center.m_x != 0 || m_center.m_y != 0) {
            distance = getPointDistance(&position, &m_center);
        } else {
            int first = getPointDistance(&position, &start);
            int second = getPointDistance(&position, &end);
            distance = first < second ? first : second;
        }
        distance += score;
    }
    if (distance < m_distance) {
        m_distance = distance;
        m_crossing = m_name;
        m_position = position;
    }
    return distance;
}
