/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN23COrionContainerReceiverC2Ev=0x08cdf788 _ZN23COrionContainerReceiverD2Ev=0x08cdf794 _ZN37CGAtlasGetSurfaceContainersInAreaTaskC1EP17CGAtlasControllerP15SGAtlasDatabaseRK7CHBListI7SGPointE=0x08c8f0a8 _ZN37CGAtlasGetSurfaceContainersInAreaTaskD1Ev=0x08c8f380 _ZN37CGAtlasGetSurfaceContainersInAreaTaskD0Ev=0x08c8f2c4 _ZTV37CGAtlasGetSurfaceContainersInAreaTask=0x0980c18c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN7CHBListI7SGPointEC1ERKS1_=0x08c89c74 _ZN7CHBListI7SGPointED1Ev=0x08c89970 _ZN7CHBListI7SGPointE6removeEii=0x08c8f1e4 _ZNK7CHBListI7SGPointEixEi=0x08c84ebc _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c _ZN7CHBListI18SGContainerElementE6removeEii=0x08c8f248 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"

extern const CGnTraceContext traceCreate __asm__("d_0980c790");
extern const char textTaskNotNull[] __asm__("s_0980c568");
extern const char textCanNotInstantiate[] __asm__("s_0980c58c");

template <> CHBList<SGPoint>::CHBList(const CHBList<SGPoint> &other);
template <> CHBList<SGPoint>::~CHBList();
template <> void CHBList<SGPoint>::remove(int first, int last);
template <> const SGPoint &CHBList<SGPoint>::operator[](int i) const;
template <> CHBList<SGContainerElement>::~CHBList();
template <> void CHBList<SGContainerElement>::remove(int first, int last);

bool getSurfaceContainers(CHeapObject *surface, unsigned long long from, unsigned long long to,
                          COrionContainerReceiver *receiver) __asm__("FUN_08ca6b48");

const int MinimumCoordinate = -1800000000;
const int MaximumCoordinate = 1800000000;
enum { MaximumContainerLevel = 31 };

struct SGPixelPoint {
    unsigned m_x;
    unsigned m_y;
};

struct SGPixelArea {
    SGPixelPoint m_from;
    SGPixelPoint m_to;
};

struct CGSurfaceModule : public CHeapObject {
    CGSurfaceModule();

    int m_28[3];
    unsigned char m_minimumLevel;
    unsigned m_containerSize;
};

void CGAtlasGetSurfaceContainersInAreaTask::getPixelCoordinates(int longitude, int latitude, unsigned char level,
                                                                unsigned &x, unsigned &y) const
{
    CGnTraceNull trace;
    double size = (unsigned)(1 << (31 - level));
    double pixelX = ((double)longitude + 1800000000.0) / 3600000000.0 * size;
    double pixelY = ((double)latitude + 1800000000.0) / 3600000000.0 * size;
    x = (unsigned)(pixelX + 0.5);
    y = (unsigned)(pixelY + 0.5);
}

CGAtlasGetSurfaceContainersInAreaTask::CGAtlasGetSurfaceContainersInAreaTask(CGAtlasController *controller,
    SGAtlasDatabase *database, const CHBList<SGPoint> &area)
    : m_controller(controller), m_database(database), m_token(0), m_client(0), m_layer(0), m_area(area), m_result(0)
{
    CGnTraceNull trace;
    m_bounds.clear();
}

bool CGAtlasGetSurfaceContainersInAreaTask::create(CGAtlasController *controller, SGAtlasDatabase *database, int token,
    int client, unsigned layer, const CHBList<SGPoint> &area, CGAtlasGetSurfaceContainersInAreaTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGAtlasGetSurfaceContainersInAreaTask(controller, database, area);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 104, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    return true;
}

CGAtlasGetSurfaceContainersInAreaTask::~CGAtlasGetSurfaceContainersInAreaTask()
{
    CGnTraceNull trace;
    m_token = 0;
    m_client = 0;
    m_layer = 0;
    removeAll(m_area);
    m_bounds.clear();
    removeAll(m_containers);
    m_result = 0;
}

inline int minimum(int a, int b)
{
    if (a >= b)
        a = b;
    return a;
}

inline int limit(int a, int b)
{
    int result;
    if (a < b)
        result = a;
    else
        result = b;
    return result;
}

inline int maximum(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

SGArea CGAtlasGetSurfaceContainersInAreaTask::getBoundingRectangle() const
{
    CGnTraceNull trace;
    SGArea bounds;
    bounds.m_from.m_x = m_area[0].m_x;
    bounds.m_from.m_y = m_area[0].m_y;
    bounds.m_to.m_x = m_area[0].m_x;
    bounds.m_to.m_y = m_area[0].m_y;
    for (int i = 1; i < m_area.count(); i++) {
        const SGPoint &point = m_area[i];
        bounds.m_from.m_x = minimum(bounds.m_from.m_x, point.m_x);
        bounds.m_from.m_y = minimum(bounds.m_from.m_y, point.m_y);
        bounds.m_to.m_x = maximum(bounds.m_to.m_x, point.m_x);
        bounds.m_to.m_y = maximum(bounds.m_to.m_y, point.m_y);
    }
    bounds.m_from.m_x = maximum(bounds.m_from.m_x, MinimumCoordinate);
    bounds.m_from.m_y = maximum(bounds.m_from.m_y, MinimumCoordinate);
    bounds.m_to.m_x = limit(bounds.m_to.m_x, MaximumCoordinate);
    bounds.m_to.m_y = limit(bounds.m_to.m_y, MaximumCoordinate);
    return bounds;
}

bool CGAtlasGetSurfaceContainersInAreaTask::execute()
{
    CGnTraceNull trace;
    bool result = false;
    m_bounds = getBoundingRectangle();
    unsigned level = (unsigned short)m_layer;
    if (level >= static_cast<CGSurfaceModule *>(m_database->m_surface.m_object)->m_minimumLevel) {
        if (level <= MaximumContainerLevel) {
            result = true;
            SGPixelArea pixels;
            getPixelCoordinates(m_bounds.m_from.m_x, m_bounds.m_from.m_y, level, pixels.m_from.m_x,
                                pixels.m_from.m_y);
            getPixelCoordinates(m_bounds.m_to.m_x, m_bounds.m_to.m_y, level, pixels.m_to.m_x, pixels.m_to.m_y);
            unsigned long long from = getContainerId(pixels.m_from.m_x, pixels.m_from.m_y, level);
            unsigned long long to = getContainerId(pixels.m_to.m_x, pixels.m_to.m_y, level);
            getSurfaceContainers(m_database->m_surface.m_object, from, to, this);
        }
    }
    m_result = result;
    return result;
}
