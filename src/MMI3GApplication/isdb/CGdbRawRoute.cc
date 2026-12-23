/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN19CGdbRawRoutePointerC1ERKS_=0x08cbbe28 _ZN12CGdbRawRouteC1Ejt=0x08cbbe34 _ZN12CGdbRawRouteD1Ev=0x08cbbf54 _ZN12CGdbRawRouteD0Ev=0x08cbbff4 _ZTV12CGdbRawRoute=0x09823024 _ZN16CGdbRawRouteDataC1Eiii=0x08ca9240 _ZN16CGdbRawRouteDataD1Ev=0x08ca92a4 _ZN20CGdbConvRoutePointerC1Ev=0x08c901b4 _ZN17CGdbRouteTileListC1EP22CHeapObjectBasePointer=0x08cb70ec */
#include "CGdbRawRoute.h"
#include "CGdb.h"
#include "CGnTrace.h"

static inline int isNull(const void *pointer) { return pointer == 0; }
static inline int getVectorSize(int amount) { int size = amount * 12; return size; }
static inline int getLevelSize(int amount) { int size = amount * 4; return size; }
static inline int getDataSize(int amount) { int size = amount * 12; int blocks = ((amount - 1) >> 7) + 1; return size + blocks * 16; }
static inline int isIndex(int index) { return index >= 0; }

inline void *operator new(unsigned, void *memory) { return memory; }

extern const CGnTraceContext traceCGdbRawRoute __asm__("d_09823450");
extern const CGnTraceContext traceFreeAllConvRoutes __asm__("d_09823468");
extern const CGnTraceContext traceReleaseUserLock __asm__("d_09823474");
extern const CGnTraceContext traceSetConvRoute __asm__("d_0982348c");
extern const char s_mConvRoutes[] __asm__("s_09823198");
extern const char s_noConvertedRoutes[] __asm__("s_098231a4");
extern const char s_mUserLockCounter0[] __asm__("s_098231dc");
extern const char s_noUserLockForRawRoute[] __asm__("s_098231f4");
extern const char s_mConvRoutesLevelIndexMNumberOfLevels[] __asm__("s_098233c0");
extern const char s_levelIndexInvalid[] __asm__("s_098233ec");

CGdbRawRoute::CGdbRawRoute(unsigned numberOfVectors, unsigned short numberOfLevels)
    : CHeapObject(21, 0),
      m_data(numberOfVectors, sizeof(CGdbRawRoute) - 28,
             sizeof(CGdbRawRoute) - 28 + (numberOfVectors * 3 + numberOfLevels) * 4),
      m_convRoutes((CGdbConvRoutePointer *)((char *)(this + 1) + numberOfVectors * sizeof(TGdbRawRouteVector)))
{
    CGnTraceScope trace(&traceCGdbRawRoute);
    for (unsigned level = 0; level < numberOfLevels; level++)
        new (&m_convRoutes[level]) CGdbConvRoutePointer;
    m_numberOfLevels = numberOfLevels;
    m_hasLastPosition = 0;
    m_lastPositionIndex = 0;
    m_lastPosition.m_x = 0;
    m_lastPosition.m_y = 0;
    m_nextSearchIndex = 0;
    m_userLockCounter = 0;
}

CGdbRawRoute *CGdbRawRoute::create(int numberOfVectors, CGdb *gdb)
{
    unsigned short numberOfLevels = gdb->getLevelAmount();
    CGdbRawRoute *route = new (gdb->getManagement(), getVectorSize(numberOfVectors) + getFlagSize(numberOfVectors) + numberOfLevels * 4)
        CGdbRawRoute(numberOfVectors, numberOfLevels);
    return route;
}

CGdbRawRoute::~CGdbRawRoute()
{
    if (m_convRoutes) {
        for (unsigned level = 0; level < m_numberOfLevels; level++)
            m_convRoutes[level] = CGdbConvRoutePointer();
    }
    m_convRoutes = 0;
}

void CGdbRawRoute::freeAllConvRoutes()
{
    CGnTraceScope trace(&traceFreeAllConvRoutes);
    if (!m_convRoutes)
        GN_ASSERT(&traceFreeAllConvRoutes, GnError, 556, s_mConvRoutes, (s_noConvertedRoutes));
    if (m_convRoutes) {
        for (unsigned level = 0; level < m_numberOfLevels; level++)
            m_convRoutes[level] = CGdbConvRoutePointer();
    }
}

void CGdbRawRoute::addUserLock()
{
    CHeapLock lock(heapObjectMutex);
    m_userLockCounter++;
    addReference();
}

void CGdbRawRoute::releaseUserLock()
{
    CGnTraceScope trace(&traceReleaseUserLock);
    CHeapLock lock(heapObjectMutex);
    if (!(m_userLockCounter > 0))
        GN_ASSERT(&traceReleaseUserLock, GnError, 176, s_mUserLockCounter0, (s_noUserLockForRawRoute));
    if (m_userLockCounter > 0) {
        m_userLockCounter--;
        release();
    }
}

int CGdbRawRoute::getEqualVectorAmount(const CGdbRawRoute &other) const
{
    if (!(m_data.getDestinationIndex() == other.m_data.getDestinationIndex() &&
          m_data.getDestinationId() == other.m_data.getDestinationId() && m_data.getExit() == other.m_data.getExit() &&
          m_data.getDestination() == other.m_data.getDestination()))
        return 0;
    int amount = 0;
    int index = m_data.getVectorAmount() - 1;
    int otherIndex = other.m_data.getVectorAmount() - 1;
    while (isIndex(index) & isIndex(otherIndex)) {
        if (!(m_data.getVector(index) == other.m_data.getVector(otherIndex)))
            break;
        amount++;
        index--;
        otherIndex--;
    }
    return amount;
}

void CGdbRawRoute::setConvRoute(unsigned short levelIndex, const CGdbConvRoutePointer &route)
{
    CGnTraceScope trace(&traceSetConvRoute);
    if (m_convRoutes && levelIndex < m_numberOfLevels) {
        m_convRoutes[levelIndex] = route;
    } else if (!(m_convRoutes && levelIndex < m_numberOfLevels))
        GN_ASSERT(&traceSetConvRoute, GnError, 524, s_mConvRoutesLevelIndexMNumberOfLevels, (s_levelIndexInvalid));
}

CGdbRouteTileListPointer CGdbRawRoute::getTileList(CGdb *gdb)
{
    CGdbRouteTileListPointer tileList(m_tileList);
    if (tileList.m_object || isNull(gdb)) {
        return tileList;
    } else {
        m_tileList.assign(new (gdb->getManagement(), 0) CGdbRouteTileList(&m_tileList));
        return CGdbRouteTileListPointer(m_tileList);
    }
}

CGdbRawRoutePointer::CGdbRawRoutePointer(const CGdbRawRoutePointer &other) : CHeapObjectPointer(other) {}

void CGdbRawRouteData::set24(int value)
{
    m_24 = value;
}

static inline int isUnwanted(int value) { return value == 0; }

static inline int isPresent(unsigned value) { return value != 0; }

static inline int isSet(int x, int y) { return x || y; }

void CGdbRawRoute::findLastPosition(int x, int y, unsigned twid, int index, int isKept, int isNearest)
{
    if (isSet(x, y) & isPresent(twid)) {
        if (index >= 0 && index < m_data.getVectorAmount() - 1 && m_data.getVector(index).m_twid == twid) {
            m_hasLastPosition = 1;
            m_lastPosition.m_x = x;
            m_lastPosition.m_y = y;
            m_lastPositionIndex = index;
            return;
        }
        if (m_hasLastPosition && m_lastPositionIndex >= 0 && m_lastPositionIndex < m_data.getVectorAmount() - 1) {
            for (int distance = 0; distance <= 5; distance++) {
                int next = m_lastPositionIndex + distance;
                if (next < m_data.getVectorAmount() - 1 && m_data.getVector(next).m_twid == twid) {
                    setLastPosition(next, x, y);
                    return;
                }
                int previous = m_lastPositionIndex - distance;
                if (previous >= 0 && m_data.getVector(previous).m_twid == twid) {
                    setLastPosition(previous, x, y);
                    return;
                }
            }
        }
        int first;
        if (m_hasLastPosition) {
            first = m_lastPositionIndex - 50;
            if (first < 0)
                first = 0;
        } else {
            first = m_nextSearchIndex;
            if (first > m_data.getVectorAmount() - 1)
                first = 0;
            m_nextSearchIndex = first + 500;
        }
        if (!isKept || m_lastPositionIndex < 0 || m_lastPositionIndex >= m_data.getVectorAmount() - 1)
            m_hasLastPosition = 0;
        for (int i = first; i < first + 500 && i < m_data.getVectorAmount() - 1; i++) {
            if (m_data.getVector(i).m_twid == twid) {
                setLastPosition(i, x, y);
                return;
            }
        }
    } else if (twid == 0 && !isUnwanted(isNearest)) {
        int first = m_lastPositionIndex - 5;
        if (first < 0 || !m_hasLastPosition)
            first = 0;
        m_hasLastPosition = 0;
        int best = -1;
        int last = first + 10;
        for (int i = first; i < last && i < m_data.getVectorAmount() - 1; i++) {
            TGdbRawRouteVector matched;
            matched.m_x = x;
            matched.m_y = y;
            const TGdbRawRouteVector &start = m_data.getVector(i);
            const TGdbRawRouteVector &end = m_data.getVector(i + 1);
            int distance = getDistanceToVector(start.m_x, start.m_y, end.m_x, end.m_y, &matched.m_x, &matched.m_y);
            if (distance < 2000 && (distance < best || !m_hasLastPosition)) {
                best = distance;
                setLastPosition(i, x, y);
            }
        }
    } else {
        m_hasLastPosition = 0;
        m_lastPosition.m_x = 0;
        m_lastPosition.m_y = 0;
    }
}
