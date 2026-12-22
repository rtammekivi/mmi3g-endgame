/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CRoadClassC1Ev=0x0823a560 _ZN10CRoadClassD1Ev=0x0823a578 strncmp=0x0804b0cc */
extern "C" int strncmp(const char *first, const char *second, unsigned int size);

struct CRoadState {
    int m_values[6];
    int m_direction;
};

struct CRoadPoint {
    char m_header[54];
    char m_isOpen;
};

class CRoadClass {
public:
    CRoadClass();
    ~CRoadClass();
    bool isRamp(unsigned int type) __asm__("FUN_0822dc18");
    bool isClosed(const CRoadPoint &point, const CRoadState &state, int isReverse) __asm__("FUN_0823a5c4");

private:
    int m_value;
};

bool CRoadClass::isRamp(unsigned int type)
{
    switch (type) {
    case 2:
    case 4:
    case 5:
        return true;
    }
    return false;
}

bool CRoadClass::isClosed(const CRoadPoint &point, const CRoadState &state, int isReverse)
{
    switch (state.m_direction & 3) {
    case 1:
        return true;
    case 2:
        if (isReverse)
            return point.m_isOpen == 0;
        else
            return point.m_isOpen == 1;
    case 3:
        if (isReverse)
            return point.m_isOpen == 1;
        else
            return point.m_isOpen == 0;
    default:
        return false;
    }
}

struct CWayDetails {
    int m_values[56];
};

int readWayDetails(int way, CWayDetails *details, int size) __asm__("FUN_08279acc");
bool isSameWay(int first, int second) __asm__("FUN_082235cc");

inline bool isNoWay(int way)
{
    return way == 0x3ffff;
}

bool isSameWay(int first, int second)
{
    if (isNoWay(first) | isNoWay(second))
        return false;
    CWayDetails firstDetails;
    CWayDetails secondDetails;
    if (readWayDetails(first, &firstDetails, sizeof(firstDetails)))
        return false;
    if (!readWayDetails(second, &secondDetails, sizeof(secondDetails)) &&
        !strncmp((const char *)&firstDetails, (const char *)&secondDetails, sizeof(firstDetails)))
        return true;
    return false;
}

struct CScoutRoad {
    int m_values[5];
    unsigned int m_flags;
    unsigned int m_class : 2;
    unsigned int m_direction : 2;
    unsigned int m_unused : 28;
    int m_values2[6];
    short m_type;
    char m_isOpen;
};

extern bool usesRoadClass __asm__("d_09a5b277");
extern bool usesRoadFlags __asm__("d_09a5b276");

class CScoutRoadFilter {
public:
    int isAllowed(const CRoadPoint &point, const CScoutRoad &road, int isReverse) __asm__("FUN_0823a620");
};

int CScoutRoadFilter::isAllowed(const CRoadPoint &point, const CScoutRoad &road, int isReverse)
{
    if (usesRoadClass) {
        int isClosed;
        {
            CRoadClass roadClass;
            isClosed = roadClass.isClosed(point, (const CRoadState &)road, isReverse);
        }
        if (isClosed)
            return false;
    }
    if (usesRoadFlags)
        return (road.m_flags >> 8) & 1;
    switch ((int)road.m_direction) {
    case 1:
        return true;
    case 2:
        if (isReverse)
            return road.m_isOpen == 0;
        else
            return road.m_isOpen == 1;
    case 3:
        if (isReverse)
            return road.m_isOpen == 1;
        else
            return road.m_isOpen == 0;
    default:
        return false;
    }
}
