/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -ffunction-sections -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI7SGPointEixEi=0x08c8fbb0 _ZN30CGAtlasGetContainersInAreaTask7deliverEy=0x08c8fdfc _ZThn4_N30CGAtlasGetContainersInAreaTask7deliverEy=0x08c8fdf0 _ZN7CHBListI18SGContainerElementE6insertEiiPKS0_=0x08c8f5d4 .rodata=0x0980c9b8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"

template <> SGPoint &CHBList<SGPoint>::operator[](int i);

template <> void CHBList<SGContainerElement>::insert(int index, int n, const SGContainerElement *values);

unsigned long long getMortonCode(int x, int y) __asm__("FUN_08cf62c0");
void getMortonCoordinates(unsigned long long code, unsigned &x, unsigned &y) __asm__("FUN_08cf6304");

struct COrionDatabaseModule : public CHeapObject {
    COrionDatabaseModule();
    bool getContainersInRange(unsigned long long from, COrionContainerReceiver *receiver, unsigned long long to)
        __asm__("FUN_08ce09f0");

    int m_28[5];
    unsigned char m_version;
    unsigned char m_minorVersion;
};

enum { TileSize = 32768 };

const unsigned long long PixelContainer = 0x1000000000000000ULL;
const unsigned long long TileContainer = 0x0000010000000000ULL;

static inline int getTile(const int &coordinate)
{
    return coordinate / TileSize;
}

bool CGAtlasGetContainersInAreaTask::execute()
{
    static const char name[] = "CGAtlasGetContainersInAreaTask::execute";
    CGnTraceNull trace;
    SGArea area;
    area.m_from.m_x = m_area[0].m_x;
    area.m_from.m_y = m_area[0].m_y;
    area.m_to.m_x = m_area[0].m_x;
    area.m_to.m_y = m_area[0].m_y;
    for (int i = 1; i < m_area.count(); i++) {
        SGPoint &point = m_area[i];
        if (point.m_x < area.m_from.m_x)
            area.m_from.m_x = point.m_x;
        if (point.m_y < area.m_from.m_y)
            area.m_from.m_y = point.m_y;
        if (point.m_x > area.m_to.m_x)
            area.m_to.m_x = point.m_x;
        if (point.m_y > area.m_to.m_y)
            area.m_to.m_y = point.m_y;
    }
    if (static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_version == 4
        && static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_minorVersion > 1) {
        m_bounds.m_from.m_x = (area.m_from.m_x + 0x80000000) >> 8;
        m_bounds.m_from.m_y = (area.m_from.m_y + 0x40000000) >> 8;
        m_bounds.m_to.m_x = (area.m_to.m_x + 0x80000000) >> 8;
        m_bounds.m_to.m_y = (area.m_to.m_y + 0x40000000) >> 8;
        m_minimum = getMortonCode(m_bounds.m_from.m_x, m_bounds.m_from.m_y) << 6 | PixelContainer;
        m_maximum = getMortonCode(m_bounds.m_to.m_x, m_bounds.m_to.m_y) << 6 | PixelContainer;
    } else {
        if (static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_version < 3
            || (static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_version == 3
                && static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_minorVersion <= 3)) {
            m_bounds.m_from.m_x = getTile(area.m_from.m_x);
            m_bounds.m_from.m_y = getTile(area.m_from.m_y);
            m_bounds.m_to.m_x = getTile(area.m_to.m_x);
            m_bounds.m_to.m_y = getTile(area.m_to.m_y);
        } else {
            m_bounds.m_from.m_x = ((area.m_from.m_x + 0x80000000) & ~(TileSize - 1)) >> 14;
            m_bounds.m_from.m_y = ((area.m_from.m_y + 0x80000000) & ~(TileSize - 1)) >> 14;
            m_bounds.m_to.m_x = ((area.m_to.m_x + 0x80000000) & ~(TileSize - 1)) >> 14;
            m_bounds.m_to.m_y = ((area.m_to.m_y + 0x80000000) & ~(TileSize - 1)) >> 14;
        }
        m_minimum = getMortonCode(m_bounds.m_from.m_x, m_bounds.m_from.m_y) | TileContainer;
        m_maximum = getMortonCode(m_bounds.m_to.m_x, m_bounds.m_to.m_y) | TileContainer;
    }
    static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->getContainersInRange(m_minimum, this, m_maximum);
    m_result = 1;
    return true;
}

struct SGPixelPoint {
    unsigned m_x;
    unsigned m_y;
};

struct SGPixelArea {
    SGPixelPoint m_from;
    SGPixelPoint m_to;
};

void CGAtlasGetContainersInAreaTask::deliver(unsigned long long container)
{
    static const char name[] = "CGAtlasGetContainersInAreaTask::deliver";
    CGnTraceNull trace;
    if (static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_version == 4
        && static_cast<COrionDatabaseModule *>(m_database->m_database.m_object)->m_minorVersion > 1) {
        int level = container & 63;
        SGPixelArea pixels;
        getMortonCoordinates((container & 0x001fffffffffffc0ULL) >> 6, pixels.m_from.m_x, pixels.m_from.m_y);
        pixels.m_to.m_x = pixels.m_from.m_x + (1 << (level + 1) / 2);
        pixels.m_to.m_y = pixels.m_from.m_y + (1 << level / 2);
        if (pixels.m_to.m_x >= m_bounds.m_from.m_x && pixels.m_to.m_y >= m_bounds.m_from.m_y
            && pixels.m_from.m_x <= m_bounds.m_to.m_x && pixels.m_from.m_y <= m_bounds.m_to.m_y) {
            SGContainerElement element;
            element.m_layer = m_layer;
            element.m_container = container;
            element.m_area.m_from.m_x = pixels.m_from.m_x * 256 + 0x80000000;
            element.m_area.m_from.m_y = pixels.m_from.m_y * 256 + 0xc0000000;
            element.m_area.m_to.m_x = pixels.m_to.m_x * 256 + 0x80000000;
            element.m_area.m_to.m_y = pixels.m_to.m_y * 256 + 0xc0000000;
            element.m_28 = 0;
            element.m_32 = 0;
            m_containers.insert(m_containers.count(), 1, &element);
        }
    } else {
        unsigned x;
        unsigned y;
        getMortonCoordinates(container & 0x0000000fffffffffULL, x, y);
        if (x >= m_bounds.m_from.m_x && y >= m_bounds.m_from.m_y && x <= m_bounds.m_to.m_x && y <= m_bounds.m_to.m_y) {
            SGContainerElement element;
            element.m_layer = m_layer;
            element.m_container = container;
            element.m_area.m_from.m_x = (x << 14) + 0x80000000;
            element.m_area.m_from.m_y = (y << 14) + 0x80000000;
            element.m_area.m_to.m_x = element.m_area.m_from.m_x + 0x8000;
            element.m_area.m_to.m_y = element.m_area.m_from.m_y + 0x8000;
            element.m_28 = 0;
            element.m_32 = 0;
            m_containers.insert(m_containers.count(), 1, &element);
        }
    }
}
