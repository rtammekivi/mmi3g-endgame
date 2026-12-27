#ifndef CG3DBRUNNELMGR_H
#define CG3DBRUNNELMGR_H

#pragma interface

#include "CHBList.h"
#include "CGColor.h"

class CGGRLineStyle;
class CGVertexBufferManager;
class CGBrunnelRouteSegment;
class CG3DBrunnelMgr;

struct SGBrunnelNamingHint {
    SGBrunnelNamingHint();

    CGBrunnelRouteSegment *m_segment;
    int m_kind;
};

struct SGBrunnelVertex {
    SGBrunnelVertex() : m_x(0), m_y(0), m_z(0) {}
    SGBrunnelVertex(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}

    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }
    int equals(const SGBrunnelVertex &other) const __asm__("FUN_093c7450");
    SGBrunnelVertex operator+(const SGBrunnelVertex &other) const __asm__("FUN_093c746c");
    SGBrunnelVertex operator-(const SGBrunnelVertex &other) const __asm__("FUN_093c7390");
    SGBrunnelVertex &operator*=(float factor) __asm__("FUN_093c76ac");
    SGBrunnelVertex cross(const SGBrunnelVertex &other) const __asm__("FUN_093c74b0");
    float length() const __asm__("FUN_093c75c0");

    float m_x;
    float m_y;
    float m_z;
};

template <> SGBrunnelVertex &CHBList<SGBrunnelVertex>::operator[](int index) __asm__("FUN_092a007c");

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
    virtual int points(unsigned short element, int from, int step, CG3DBrunnelMgr *target);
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
    void insert(int index, int count, const int *values) __asm__("FUN_0806dee8");
    int &operator[](int index) __asm__("FUN_08073230");
    int indexOf(const int &value) const __asm__("FUN_08080b28");
    void remove(int first, int last) __asm__("FUN_08080b58");
    int count() const { return m_count; }
    void append(const int &value) { insert(m_count, 1, &value); }
    int &at(int index) { return (*this)[index]; }
    void resize(int count, const int &fill) __asm__("FUN_0806de7c");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CGBrunnelHeightList {
public:
    CGBrunnelHeightList();
    ~CGBrunnelHeightList();
    CGBrunnelHeightList &operator=(const CGBrunnelHeightList &other) __asm__("FUN_081152c8");
    float &operator[](int index) __asm__("FUN_081139e0");
    void insert(int index, int count, const float *values) __asm__("FUN_08120f3c");
    void append(const float &value) { insert(m_count, 1, &value); }

private:
    int m_count;
    int m_4[3];
};

struct SGBrunnelPlace {
    SGBrunnelPlace(float x, float y) : m_x(x), m_y(y) {}

    float m_x;
    float m_y;
};

class CGBrunnelHeightSource {
public:
    virtual ~CGBrunnelHeightSource();
    virtual int heightAt(const SGBrunnelPlace &position, float &height, SGBrunnelNamingHint &hint) const;
};

struct SGBrunnelRoute {
    SGBrunnelVertex m_position;
    SGBrunnelNamingHint m_hint;
    CGBrunnelIndexList m_edges;
    int m_isUpToDate;
    CGBrunnelHeightList m_heights;
    CGBrunnelIndexList m_last;
};

class CGBrunnelVertexList : public CHBList<SGBrunnelVertex> {
public:
    CGBrunnelVertexList();
    ~CGBrunnelVertexList();
    CGBrunnelVertexList &operator=(const CGBrunnelVertexList &other) __asm__("FUN_092a6e60");
    SGBrunnelVertex &last() { return (*this)[m_count - 1]; }
};

struct SGBrunnelStripInfo {
    int m_0[8];
};

struct SGBrunnelStrip {
    CGBrunnelVertexList m_left;
    CGBrunnelVertexList m_right;
    SGBrunnelStripInfo m_info;
};

class CGBrunnelColor : public CGColor {
public:
    CGBrunnelColor &operator=(const CGBrunnelColor &other)
    {
        m_value = other.m_value;
        return *this;
    }
};

struct SGBrunnelCorner {
    SGBrunnelCorner() : m_u(0), m_v(0) {}

    SGBrunnelVertex m_position;
    CGBrunnelColor m_color;
    float m_u;
    float m_v;
};

struct SGBrunnelKey {
    int m_level;
    unsigned long long m_tile;
    int m_element;
};

struct SGBrunnelPosition {
    SGBrunnelPosition(double x, double y) : m_x(x), m_y(y) {}

    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct SGBrunnelPoint2 {
    SGBrunnelPoint2(float x, float y) : m_x(x), m_y(y) {}

    float m_x;
    float m_y;
};

struct SGBrunnelBounds {
    SGBrunnelBounds();
    SGBrunnelBounds(const SGBrunnelBounds &other) : m_left(other.m_left), m_bottom(other.m_bottom), m_right(other.m_right), m_top(other.m_top) {}
    void include(const SGBrunnelBounds &other) __asm__("FUN_092dc714");
    void extend(const SGBrunnelPoint2 &point) __asm__("FUN_080cd5ec");
    int contains(const SGBrunnelPosition &position) const __asm__("FUN_092a6510");

    float m_left;
    float m_bottom;
    float m_right;
    float m_top;
};

struct SGBrunnelOffset {
    int m_0[4];
};

class CGBrunnelBuffer {
public:
    ~CGBrunnelBuffer();

    void *m_textures;
    int m_buffer;
    CGVertexBufferManager *m_manager;
    int m_isChanged;
};

class CGBrunnelRouteSegment {
public:
    CGBrunnelRouteSegment(int level, unsigned long long tile, int element, int options, SGBrunnelOffset offset, unsigned char width, SGBrunnelStrip strip,
        const CGGRLineStyle *style);
    ~CGBrunnelRouteSegment();
    const CHBList<SGBrunnelVertex> &points() const { return m_strip.m_left; }
    CHBList<SGBrunnelVertex> strip() const { return m_strip.m_left; }
    CGBrunnelVertexList line() const { return m_strip.m_left; }
    SGBrunnelStrip wholeStrip() const { return m_strip; }
    SGBrunnelVertex start() const { return m_start; }
    SGBrunnelVertex end() const { return m_end; }
    int options() const { return m_options; }
    SGBrunnelOffset offset() const { return m_offset; }
    unsigned char width() const { return m_412; }
    void draw(CGVertexBufferManager *manager) __asm__("FUN_092daa48");
    void setStyle(const CGGRLineStyle *style) __asm__("FUN_092dbb58");
    void setRouteStyle(const CGGRLineStyle *style)
    {
        m_routeStyle = style;
        m_isChanged = 1;
    }
    int isOnRoad(float x, float y, float angle, float &height, SGBrunnelNamingHint *hint) __asm__("FUN_092da51c");
    int addStrip(CHBList<SGBrunnelVertex> points, const CGGRLineStyle *style) __asm__("FUN_092da174");
    SGBrunnelKey key() const { return m_key; }
    int isRoute() const { return m_isRoute; }
    const SGBrunnelBounds &bounds() const { return m_bounds; }
    SGBrunnelBounds area() const { return m_bounds; }
    void invalidate() { m_isChanged = 1; }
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
    void prepare(SGBrunnelVertex first, SGBrunnelVertex last, float scale, int height, int isCarmine) __asm__("FUN_092db6cc");
    void createCorners() __asm__("FUN_092dbed0");
    void updateHeights() __asm__("FUN_092dacf0");
    void createLayers(int isRoute, float scale, int isCarmine) __asm__("FUN_092db0cc");
    void setTextureCoords(int layer, int width) __asm__("FUN_092daf20");
    void copyCorners(int step, int index) __asm__("FUN_092db568");
    void release(int isAll)
    {
        if (m_useCount)
            m_useCount--;
        if (isAll)
            m_useCount = 0;
    }

    enum { LayerCount = 6 };

    SGBrunnelKey m_key;
    int m_useCount;
    SGBrunnelStrip m_strip;
    int m_options;
    SGBrunnelBounds m_bounds;
    CHBList<SGBrunnelCorner> m_layers[LayerCount];
    CHBList<SGBrunnelCorner> m_corners;
    SGBrunnelVertex m_start;
    SGBrunnelVertex m_end;
    SGBrunnelOffset m_offset;
    signed char m_412;
    int m_isRoute;
    int m_hasBeenPassed;
    int m_isChanged;
    const CGGRLineStyle *m_routeStyle;
    const CGGRLineStyle *m_style;
    float m_436;
    int m_isNew;
    CGBrunnelBuffer m_buffer;
};

class CGBrunnelRoadList {
public:
    CGBrunnelRoadList();
    ~CGBrunnelRoadList();
    int count() const { return m_count; }
    CGBrunnelRouteSegment *&operator[](int index) __asm__("FUN_092a6764");
    void insert(int index, int count, CGBrunnelRouteSegment *const *values) __asm__("FUN_092df5ec");
    void append(CGBrunnelRouteSegment *const &segment) { insert(m_count, 1, &segment); }

private:
    int m_count;
    int m_capacity;
    CGBrunnelRouteSegment **m_data;
    CGBrunnelRouteSegment *m_default;
};

struct SGBrunnelEdge {
    CGBrunnelRouteSegment *m_segment;
    int m_first;
    int m_last;
};

template <> SGBrunnelEdge &CHBList<SGBrunnelEdge>::operator[](int index) __asm__("FUN_092a6564");
template <> const SGBrunnelEdge &CHBList<SGBrunnelEdge>::operator[](int index) const __asm__("FUN_092dcb28");
template <> void CHBList<SGBrunnelEdge>::insert(int index, int count, const SGBrunnelEdge *values) __asm__("FUN_092de6e0");
template <> void CHBList<SGBrunnelEdge>::resize(int count, const SGBrunnelEdge &fill) __asm__("FUN_092a7718");

template <> SGBrunnelRoute &CHBList<SGBrunnelRoute>::operator[](int index) __asm__("FUN_092dc770");

class CG3DBrunnel {
public:
    CG3DBrunnel(int layer, int level, unsigned long long tile, int element, int options, SGBrunnelOffset offset, unsigned char width,
        SGBrunnelStrip strip, const CGGRLineStyle *style);
    ~CG3DBrunnel();
    int layer() const __asm__("FUN_092dcb60");
    void addSegment(CGBrunnelRouteSegment *segment) __asm__("FUN_092de9f8");
    void addStrips(CHBList<SGBrunnelStrip> &strips) __asm__("FUN_092df94c");
    void prepare(float scale, float height, int layer, int isLayerUnchanged, int isCarmine) __asm__("FUN_092de61c");
    void draw(CGVertexBufferManager *manager, CGBrunnelRoadList &roads) __asm__("FUN_092df8b0");
    void removeRoads(int layerHandle, unsigned long long containerHandle, CGBrunnelRoadList &roads, int isAll)
        __asm__("FUN_092df6ec");
    CGBrunnelRouteSegment *addRoute(CHBList<SGBrunnelVertex> points, const CGGRLineStyle *style) const __asm__("FUN_092dcba8");
    const SGBrunnelBounds &bounds() const { return m_bounds; }
    int segmentCount() const { return m_segments.count(); }
    CGBrunnelRouteSegment *segmentAt(int index) { return m_segments[index].m_segment; }
    inline void clear();
    int isConnected(SGBrunnelStrip strip, int options) __asm__("FUN_092dd05c");
    inline void invalidate();
    void collectKeys(CHBList<SGBrunnelKey> &keys) __asm__("FUN_092df50c");
    int findSegment(float x, float y, float angle, float &height) const __asm__("FUN_092dce4c");
    int checkSegment(unsigned long long tile, int element, float &height, SGBrunnelNamingHint *hint, float x, float y)
        const __asm__("FUN_092dcd08");

private:
    void collectKnots(int from, CGBrunnelIndexList &knots, SGBrunnelEdge edge) __asm__("FUN_092dd3f8");
    SGBrunnelRoute &route(CGBrunnelIndexList &knots, int index) { return m_routes[knots[index]]; }
    SGBrunnelEdge &edgeOf(int knot, int index) { return m_segments[m_routes[knot].m_edges[index]]; }
    void interpolateHeights(CGBrunnelIndexList &knots) __asm__("FUN_092dc7a8");
    void updateHeight(int knot, int zoom, int unused, float scale, CGBrunnelIndexList &found, CGBrunnelIndexList &missing) __asm__("FUN_092dd678");
    void updateHeights(float scale, int zoom, int unused) __asm__("FUN_092dda30");
    int containsEnds(CHBList<SGBrunnelVertex> &points) const
    {
        int isInside = 0;
        SGBrunnelPosition first(points[0].m_x, points[0].m_y);
        if (m_bounds.contains(first)) {
            SGBrunnelPosition last(points[points.count() - 1].m_x, points[points.count() - 1].m_y);
            if (m_bounds.contains(last))
                isInside = 1;
        }
        return isInside;
    }
    CGBrunnelRouteSegment *&segment(int index) { return m_segments[index].m_segment; }
    CGBrunnelRouteSegment *const &segment(int index) const { return m_segments[index].m_segment; }

    SGBrunnelBounds m_bounds;
    CHBList<SGBrunnelRoute> m_routes;
    CHBList<SGBrunnelEdge> m_segments;
    const CGBrunnelHeightSource *m_heightSource;
    int m_isHeightMissing;
};

class CGBrunnelPointers {
public:
    CGBrunnelPointers();
    ~CGBrunnelPointers();
    int count() const { return m_count; }
    CG3DBrunnel *&operator[](int index) __asm__("FUN_0805f3e4");
    CG3DBrunnel *const &operator[](int index) const __asm__("FUN_0807193c");
    void insert(int index, int count, CG3DBrunnel *const *values) __asm__("FUN_0805f480");
    void append(CG3DBrunnel *const &brunnel) { insert(m_count, 1, &brunnel); }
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
    int addStrip(const CGGRLineStyle *style, const CGBrunnelTile &tile, int element, float scale) __asm__("FUN_092a7c84");
    int addRoutePart(float scale, const CGBrunnelTile &tile, const int element, const int type, const SGBrunnelRoutePoint *points, const int count,
                     const CGGRLineStyle *style) __asm__("FUN_092a89f8");
    void setStyle(int level, unsigned long long tile, int element, const CGGRLineStyle *style) __asm__("FUN_092a6998");
    void setHasBeenPassed(int level, unsigned long long tile, int element, int index, const SGBrunnelPoint &position)
        __asm__("FUN_092a6a50");
    void drawAll(float scale, int layer, int mode, CGVertexBufferManager *manager, CGBrunnelTextures *textures, int isCarmine) __asm__("FUN_092a6798");
    void removeBrunnels(float scale, const CGBrunnelTile &tile, int layerHandle, int isTileOnly,
                        unsigned long long containerHandle) __asm__("FUN_092a9084");
    void removeSegments(const CGBrunnelTile &tile, int level, unsigned long long id) __asm__("FUN_092a71a0");
    inline void invalidate();
    void setScale(float scale) { m_scale = scale; }
    int checkSegment(unsigned long long tile, int element, float &height, SGBrunnelNamingHint *hint, float x,
                     float y) const __asm__("FUN_092a6bfc");

private:
    CG3DBrunnel *&brunnel(int index) { return m_brunnels[index]; }
    CG3DBrunnel *brunnel(int index) const { return m_brunnels[index]; }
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
