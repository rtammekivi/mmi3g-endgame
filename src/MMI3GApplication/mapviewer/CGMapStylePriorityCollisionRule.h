#ifndef CGMAPSTYLEPRIORITYCOLLISIONRULE_H
#define CGMAPSTYLEPRIORITYCOLLISIONRULE_H

extern "C" void *memset(void *memory, int value, unsigned size);

class CGMapStylePriorityCollisionRule {
public:
    CGMapStylePriorityCollisionRule();
    void clear() __asm__("FUN_092726a0");
    void setOrder(const int *kinds, int count) __asm__("FUN_092726e8");
    void setPriorities(const unsigned *kinds, unsigned count, int otherPriority, int firstPriority)
        __asm__("FUN_092727b0");
    void clearOverlaps() { memset(m_mayOverlap, 0, sizeof(m_mayOverlap)); }
    void setOverlap(unsigned first, unsigned second, bool mayOverlap)
    {
        m_mayOverlap[first][second] = mayOverlap;
        m_mayOverlap[second][first] = mayOverlap;
    }

private:
    enum { KindCount = 13, StreetKind = 9, SignKind = 10 };

    int m_alpha;
    int m_kindAt[KindCount];
    int m_positionOf[KindCount];
    int m_isHidden[KindCount];
    int m_priorities[KindCount];
    int m_mayOverlap[KindCount][KindCount];
    int m_count;
};

#endif
