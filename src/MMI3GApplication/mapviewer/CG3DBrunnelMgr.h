#ifndef CG3DBRUNNELMGR_H
#define CG3DBRUNNELMGR_H

#pragma interface

#include "CHBList.h"

struct SGBrunnelVertex {
    SGBrunnelVertex() : m_x(0), m_y(0), m_z(0) {}
    SGBrunnelVertex(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}

    int equals(const SGBrunnelVertex &other) const __asm__("FUN_093c7450");

    float m_x;
    float m_y;
    float m_z;
};

struct SGBrunnelPoint {
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct SGBrunnelRoutePoint {
    int m_x;
    int m_y;
    int m_8[2];
};

class CGBrunnelTileSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual const int *level();
};

struct SGBrunnelOrigin {
    int m_x;
    int m_y;
    int m_8[2];
};

struct SGBrunnelAttributes {
    unsigned short m_class;
    unsigned short m_2;
    unsigned short m_4;
    unsigned short m_6;
    int m_8[4];
    unsigned short m_24;
    unsigned char m_form;
    int m_28;
};

class CGBrunnelTileContent {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void attributes(unsigned short element, SGBrunnelAttributes *attributes);
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void origin(SGBrunnelOrigin *origin, unsigned char *shift);
};

struct SGBrunnelTileData {
    CGBrunnelTileContent *m_content;
    unsigned long long m_id;
    CGBrunnelTileSource *m_source;
    int m_16[6];
    int m_timestamp;

    int isOutdated() const __asm__("FUN_09262d88");
};

class CGBrunnelTile {
public:
    int level() const { return *m_data->m_source->level(); }
    unsigned long long id() const { return m_data->m_id; }
    int isOlderThan(const CGBrunnelTile &other) const { return m_data->m_timestamp - other.m_data->m_timestamp < 0; }
    int isOutdated() const { return m_data->isOutdated(); }
    CGBrunnelTileContent *content() const { return m_data->m_content; }
    CGBrunnelTile();
    ~CGBrunnelTile();
    CGBrunnelTile &operator=(const CGBrunnelTile &other) __asm__("FUN_0925a66c");

private:
    const SGBrunnelTileData *m_data;
};

class CGBrunnelRouteSegment {
public:
    const CHBList<SGBrunnelVertex> &points() const { return m_points; }
    void draw(int flags) __asm__("FUN_092daa48");
    void setRoute(int route) __asm__("FUN_092dbb58");
    void setStyle(void *style)
    {
        m_style = style;
        m_isChanged = 1;
    }
    void setIsRoute(int isRoute)
    {
        if (m_isRoute != isRoute) {
            m_isRoute = isRoute;
            m_isChanged = 1;
        }
    }
    void setHasBeenPassed(int hasBeenPassed)
    {
        if (m_hasBeenPassed != hasBeenPassed) {
            m_hasBeenPassed = hasBeenPassed;
            m_isChanged = 1;
        }
    }

private:
    int m_0[5];
    CHBList<SGBrunnelVertex> m_points;
    int m_44[93];
    int m_isRoute;
    int m_hasBeenPassed;
    int m_isChanged;
    void *m_style;
};

struct SGBrunnelSegment {
    int partCount() const { return m_partCount; }

    CGBrunnelTile m_tile;
    int m_element;
    CGBrunnelRouteSegment *m_route;
    int m_partCount;
    SGBrunnelVertex m_start;
    SGBrunnelVertex m_end;
};

template <> SGBrunnelSegment &CHBList<SGBrunnelSegment>::operator[](int index) __asm__("FUN_092a6960");

class CGBrunnelIndexList {
public:
    CGBrunnelIndexList();
    ~CGBrunnelIndexList();
    CGBrunnelIndexList &operator=(const CGBrunnelIndexList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CGBrunnelHeightList {
public:
    CGBrunnelHeightList();
    ~CGBrunnelHeightList();
    CGBrunnelHeightList &operator=(const CGBrunnelHeightList &other) __asm__("FUN_081152c8");

private:
    int m_0[4];
};

class CGBrunnelInterval {
public:
    CGBrunnelInterval();

private:
    int m_from;
    int m_to;
};

struct SGBrunnelRoute {
    SGBrunnelVertex m_position;
    CGBrunnelInterval m_interval;
    CGBrunnelIndexList m_first;
    int m_36;
    CGBrunnelHeightList m_heights;
    CGBrunnelIndexList m_last;
};

class CGBrunnelVertexList : public CHBList<SGBrunnelVertex> {
public:
    CGBrunnelVertexList();
    ~CGBrunnelVertexList();
    CGBrunnelVertexList &operator=(const CGBrunnelVertexList &other) __asm__("FUN_092a6e60");
};

struct SGBrunnelStripInfo {
    int m_0[8];
};

struct SGBrunnelStrip {
    CGBrunnelVertexList m_left;
    CGBrunnelVertexList m_right;
    SGBrunnelStripInfo m_info;
};

class CGBrunnelRoadList {
public:
    CGBrunnelRoadList();
    ~CGBrunnelRoadList();
    int count() const { return m_count; }
    CGBrunnelRouteSegment *&operator[](int index) __asm__("FUN_092a6764");

private:
    int m_count;
    int m_capacity;
    CGBrunnelRouteSegment **m_data;
    CGBrunnelRouteSegment *m_default;
};

class CG3DBrunnel {
public:
    ~CG3DBrunnel();
    int layer() const __asm__("FUN_092dcb60");
    void addStrips(CHBList<SGBrunnelStrip> &strips) __asm__("FUN_092df94c");
    void prepare(float scale, float height, int layer, int isLayerUnchanged, void *view) __asm__("FUN_092de61c");
    void draw(int flags, CGBrunnelRoadList &roads) __asm__("FUN_092df8b0");
    void removeRoads(int layerHandle, unsigned long long containerHandle, CGBrunnelRoadList &roads, int isAll)
        __asm__("FUN_092df6ec");
    CGBrunnelRouteSegment *addRoute(CHBList<SGBrunnelVertex> points, void *style) __asm__("FUN_092dcba8");
    int segmentCount() const { return m_segments.count(); }

private:
    char m_0[100];
    CHBList<SGBrunnelSegment> m_segments;
};

class CGBrunnelPointers {
public:
    CGBrunnelPointers();
    ~CGBrunnelPointers();
    int count() const { return m_count; }
    CG3DBrunnel *&operator[](int index) __asm__("FUN_0805f3e4");
    void resize(int count, CG3DBrunnel *const &fill) __asm__("FUN_080774b0");
    void remove(int first, int last) __asm__("FUN_080772e0");

private:
    int m_count;
    int m_capacity;
    CG3DBrunnel **m_data;
};

class CGBrunnelList : public CGBrunnelPointers {
public:
    CGBrunnelList() : m_default(0) {}

private:
    CG3DBrunnel *m_default;
};

class CGBrunnelTexture {
public:
    void bind() __asm__("FUN_092cf10c");
};

class CGBrunnelTextures {
public:
    CGBrunnelTexture *shadow() __asm__("FUN_092b2174");
};

class CG3DBrunnelMgr {
public:
    CG3DBrunnelMgr(void *context);
    virtual int addPoint(int type, int x, int y) __asm__("FUN_092a75e4");
    virtual void slot1();
    virtual void slot2();
    virtual ~CG3DBrunnelMgr();

    void draw(CHBList<SGBrunnelStrip> &strips, int layer) __asm__("FUN_092a659c");
    int addRoutePart(float scale, const CGBrunnelTile &tile, const int element, const int type, const SGBrunnelRoutePoint *points, const int count, void *style)
        __asm__("FUN_092a89f8");
    void setRoute(int level, unsigned long long tile, int element, int route) __asm__("FUN_092a6998");
    void setHasBeenPassed(int level, unsigned long long tile, int element, int index, const SGBrunnelPoint &position)
        __asm__("FUN_092a6a50");
    void drawAll(float scale, int layer, int mode, int flags, CGBrunnelTextures *textures, void *view) __asm__("FUN_092a6798");
    void removeBrunnels(float scale, const CGBrunnelTile &tile, int layerHandle, int isTileOnly,
                        unsigned long long containerHandle) __asm__("FUN_092a9084");
    void removeSegments(const CGBrunnelTile &tile, int level, unsigned long long id) __asm__("FUN_092a71a0");

private:
    CG3DBrunnel *&brunnel(int index) { return m_brunnels[index]; }
    SGBrunnelSegment &segment(int index) { return m_segments[index]; }

    void *m_context;
    CGBrunnelList m_brunnels;
    int m_is3D;
    CHBList<SGBrunnelVertex> m_points;
    CHBList<SGBrunnelSegment> m_segments;
    float m_maximumScale;
    float m_scale;
    int m_previousLayer;
    int m_layer;
};

#endif
