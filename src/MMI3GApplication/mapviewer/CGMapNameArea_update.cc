/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00dc4"
#include "CGMapNameArea.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAreaUpdate __asm__("d_09d85ea0");
extern const char textAreaUpdate[] __asm__("s_09a00de8");

enum { TraceDebug = 8 };

struct SGMapNameShapePoint {
    int m_0[4];
};

struct SGMapNameShapeLimits {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CGMapNameGeometry {
public:
    virtual void geometry0();
    virtual void geometry1();
    virtual void geometry2();
    virtual void geometry3();
    virtual void geometry4();
    virtual void geometry5();
    virtual void geometry6();
    virtual void geometry7();
    virtual void geometry8();
    virtual void geometry9();
    virtual void geometry10();
    virtual void geometry11();
    virtual void geometry12();
    virtual void geometry13();
    virtual void geometry14();
    virtual void geometry15();
    virtual void geometry16();
    virtual void geometry17();
    virtual void geometry18();
    virtual void geometry19();
    virtual void geometry20();
    virtual void geometry21();
    virtual void geometry22();
    virtual void geometry23();
    virtual void geometry24();
    virtual void geometry25();
    virtual void geometry26();
    virtual void geometry27();
    virtual void geometry28();
    virtual void geometry29();
    virtual void limits(int shape, SGMapNameShapeLimits &limits) const;
    virtual int pointCount(int shape) const;
};

int readPoints(const CGMapNameGeometry *geometry, int shape, int first, int isReversed, unsigned short count, SGMapNameShapePoint *points) __asm__("FUN_09246dc0");

struct SGNamingTileData {
    const CGMapNameGeometry *m_geometry;
};

extern SGNamingTileData emptyNamingTileData __asm__("d_09d838a0");

class CGNamingTileDataPtr {
public:
    ~CGNamingTileDataPtr();
    const CGMapNameGeometry *geometry() const { return m_data->m_geometry; }
    bool isNull() const { return m_data == 0; }
    int isValid() const
    {
        if (isNull()) {
            hbAssertFailed(527, mapNameFile);
            return false;
        }
        return m_data != &emptyNamingTileData;
    }

private:
    SGNamingTileData *m_data;
};

class CGMapNameShape {
public:
    unsigned m_element;
    unsigned long long m_tile;
    int m_12[4];
    CGMapNameShape *m_next;
};

class CGMapNameTileSource {
public:
    virtual void source0();
    virtual void source1();
    virtual int indexOf(unsigned long long tile, unsigned short element, int kind);
    virtual void source3();
    virtual void source4();
    virtual void source5();
    virtual CGNamingTileDataPtr tile(unsigned long long tile);
};

extern const CHBTraceInfo traceAreaElements __asm__("d_09d85eac");
extern const char textAreaName[] __asm__("s_09a00dd8");
extern const char textNoName[] __asm__("s_09a00de0");
extern unsigned lineBufferSize __asm__("d_09a5f2f4");
extern SGMapNameShapePoint *lineGeoPoints __asm__("d_09a5f2fc");
extern int lineBufferMutex __asm__("d_09d88f08");

extern "C" int pthread_mutex_lock(int *mutex);
extern "C" int pthread_mutex_unlock(int *mutex);
void allocateLineBuffers(unsigned count) __asm__("FUN_092a2024");

const char *areaNameText(const unsigned *name) __asm__("FUN_0929e9b0");

static inline bool isClear(unsigned flags, int bit)
{
    return !((flags >> bit) & 1);
}

static inline int isOverlapping(const CGMapNameRect &area, int left, int top, int right, int bottom)
{
    return left < area.m_origin.x() + area.m_size.width() && right > area.m_origin.x() && top < area.m_origin.y() + area.m_size.height()
           && bottom > area.m_origin.y();
}

static inline SGMapNamePoint offsetPoint(const SGMapNamePoint &point, const SGMapNamePoint &offset)
{
    return SGMapNamePoint(point.m_x + offset.m_x, point.m_y + offset.m_y);
}

int CGMapNameArea::update(CGMapNameContext *view, CGMapNameDrawContext *context, unsigned flags, int mode)
{
    CHBTrace trace(&traceAreaUpdate);
    if (trace.isEnabled(TraceDebug) && m_text)
        trace.info(textAreaUpdate, areaNameText(m_text->name()));
    if (mode)
        hbAssertFailed(201, mapNameFile);
    if (isClear(flags, 2) && isClear(flags, 1)) {
        for (SGMapNameAreaElement *element = m_elements; element; element = element->m_next) {
            element->m_position = element->m_tile.position();
            view->toDisplay(element->m_position);
            CGMapNameRect rect(offsetPoint(element->m_position, m_bounds.m_origin), m_bounds.m_size);
            if (view->m_collision->check(rect.x(), rect.y(), rect.right(), rect.bottom(), (short)m_type, -1, -1, 0, 0, 0)
                == CGMapCollision::ResultOccupied)
                element->m_tile.clear();
        }
        releaseWithoutTile(context);
    } else {
        while (m_elements) {
            SGMapNameAreaElement *element = m_elements;
            SGMapNameAreaElement *next = element->m_next;
            delete element;
            m_elements = next;
        }
        m_elements = 0;
    }
    return m_elements != 0;
}

int CGMapNameArea::addElements(CGMapNameContext *view, CGMapNameTileSource *source, int mode)
{
    CHBTrace trace(&traceAreaElements);
    if (mode)
        hbAssertFailed(132, mapNameFile);
    CGMapNameShape *shape = m_shape;
    if (trace.isEnabled(TraceDebug))
        trace.info(textAreaName, m_text ? areaNameText(m_text->name()) : textNoName);
    while (shape) {
        SGMapNameShapeLimits limits;
        CGNamingTileDataPtr tile = source->tile(shape->m_tile);
        if (tile.isValid()) {
            int index = source->indexOf(shape->m_tile, shape->m_element, 0);
            tile.geometry()->limits(index, limits);
            const CGMapNameRect &area = view->bufferRect();
            if (isOverlapping(area, limits.m_left, limits.m_top, limits.m_right, limits.m_bottom)) {
                pthread_mutex_lock(&lineBufferMutex);
                allocateLineBuffers((unsigned short)tile.geometry()->pointCount(index));
                if (lineGeoPoints) {
                    unsigned short size = lineBufferSize;
                    addPoints(view, lineGeoPoints, readPoints(tile.geometry(), index, 0, 0, size, lineGeoPoints));
                }
                pthread_mutex_unlock(&lineBufferMutex);
            }
        }
        shape = shape->m_next;
    }
    return m_elements != 0;
}
