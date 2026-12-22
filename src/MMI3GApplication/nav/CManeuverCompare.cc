/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CRoadRecord {
    int m_values[4];
    unsigned int m_flags;
    int m_values2[2];
    char m_type;

    unsigned int getClass() const { return (m_flags >> 10) & 7; }
};

static inline bool isSameType(char first, char second)
{
    return second == first;
}

class CRoadCompare {
public:
    bool isSame(const CRoadRecord &first, const CRoadRecord &second) __asm__("FUN_082241ac");
};

bool CRoadCompare::isSame(const CRoadRecord &first, const CRoadRecord &second)
{
    bool same = false;
    if (first.getClass() == second.getClass()) {
        const char *firstType = &first.m_type;
        const char *secondType = &second.m_type;
        if (isSameType(*firstType, *secondType))
            same = true;
    }
    return same;
}

class CScoutRoadCompare {
public:
    bool isDifferent(const CRoadRecord &first, const CRoadRecord &second) __asm__("FUN_0823a774");
};

bool CScoutRoadCompare::isDifferent(const CRoadRecord &first, const CRoadRecord &second)
{
    char firstType = first.m_type;
    char secondType = second.m_type;
    return secondType != firstType;
}
