#ifndef CGGRTILE_H
#define CGGRTILE_H

#pragma interface

#include "CGGRDrawContext.h"
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGRTile[] __asm__("s_09a06b78");

struct TGeometryPoint {
    TGeometryPoint() : m_x(0), m_y(0) {}
    TGeometryPoint(const TGeometryPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~TGeometryPoint() {}
    TGeometryPoint &operator=(const TGeometryPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    TGeometryPoint(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

class CGGRTile;
class CGGRTileData;

class CGGRArea;
class CGGRLineStyle;
class CGGROpenGL;
class CGGRRenderer;

class CGGRTileJob {
public:
    CGGRTileJob *next() const __asm__("FUN_092f306c");
    void setNext(CGGRTileJob *job) __asm__("FUN_092f305c");
    unsigned priority() const __asm__("FUN_092f30e8");
    void setData(const CGGRTileData &data) __asm__("FUN_092f3044");
    void highlight(int color, const CGGRTransform &transform, CGGROpenGL *renderer) __asm__("FUN_092f2100");
    void add(CGGRArea *area) __asm__("FUN_092f307c");
    void touch(const SGGRPosition &position, int vector, const CGGRTransform &transform, int mode) __asm__("FUN_092f1f18");
    virtual ~CGGRTileJob();
    virtual void unused2();
    virtual void unused3();
    virtual int pass() const;
    virtual void draw(SGGRDrawContext *context);
    virtual void setPlainOffset(unsigned offset);
    virtual void unused7();
    virtual void setTexturedOffset(unsigned offset);

private:
    int m_4[10];
};

class CGGRAreaStyle {
public:
    int hasPattern() const __asm__("FUN_092d23b8");
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual unsigned priority() const;
};

class CGGRLineStyle;

class CGGRAreaJob : public CGGRTileJob {
public:
    CGGRAreaJob(unsigned priority, CGGRTile *tile, const CGGRAreaStyle *style);
    const CGGRAreaStyle *style() const __asm__("FUN_09320bb8");
};

class CGGRSmoothAreaJob : public CGGRAreaJob {
public:
    CGGRSmoothAreaJob(unsigned priority, CGGRTile *tile, const CGGRAreaStyle *style);

private:
    int m_44[3];
};

class CGGRPatternAreaJob : public CGGRAreaJob {
public:
    CGGRPatternAreaJob(unsigned priority, CGGRTile *tile, const CGGRAreaStyle *style);

private:
    int m_44[12];
};

class CGGRColorJob : public CGGRTileJob {
public:
    CGGRColorJob(unsigned priority, CGGRTile *tile, unsigned color);
    unsigned color() const __asm__("FUN_092f2408");
};

class CGGRSmoothColorJob : public CGGRColorJob {
public:
    CGGRSmoothColorJob(unsigned priority, CGGRTile *tile, unsigned color);

private:
    int m_44[4];
};

class CGGRVertexBuffer {
public:
    void bind(int index) __asm__("FUN_093c43fc");
    const char *vertices() const { return m_data->m_vertices; }

private:
    struct SData {
        int m_0;
        const char *m_vertices;
    };

    int m_0[7];
    SData *m_data;
};

struct SGGRTileSize {
    SGGRTileSize();

    int m_width;
    int m_height;
};

class CGGRDrawView {
public:
    const float &scale() const { return m_scale; }

private:
    int m_0[7];
    float m_scale;
};

class SGGRDrawInfo {
public:
    const CGGRDrawView &view() const { return m_view; }

private:
    int m_0[28];
    CGGRDrawView m_view;
};

class CGGRTileData;
struct SGGRMapStyles;

class CGGRRouteMarker {
public:
    int addElement(const SGGRMapStyles *styles, const CGGRTileData *data, int element, float scale) __asm__("FUN_092a7c84");
    void setRoute(int level, unsigned long long tile, int element, int color) __asm__("FUN_092a6998");
    void touch(int level, unsigned long long tile, int element, int vector, const TGeometryPoint &position, const CGGRTransform &transform) __asm__("FUN_092a6a50");
};

class CGGRTileContext {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual void unused16();
    virtual void unused17();
    virtual void unused18();
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void unused30();
    virtual void unused31();
    virtual void unused32();
    virtual void unused33();
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual void unused40();
    virtual void unused41();
    virtual void unused42();
    virtual void unused43();
    virtual void unused44();
    virtual void unused45();
    virtual void unused46();
    virtual void unused47();
    virtual void unused48();
    virtual void unused49();
    virtual void unused50();
    virtual CGGRRenderer *activeRenderer() const;
    virtual void unused52();
    virtual void unused53();
    virtual void unused54();
    virtual void unused55();
    virtual void unused56();
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void unused60();
    virtual CGGRRouteMarker *routeMarker();
    virtual void unused62();
    virtual void unused63();
    virtual void unused64();
    virtual void unused65();
    virtual void unused66();
    virtual void unused67();
    virtual void unused68();
    virtual void unused69();
    virtual void unused70();
    virtual void unused71();
    virtual int isSmooth() const;
    CGGRRenderer *renderer(int type) const __asm__("FUN_092d4300");

    int m_4[293];
    CGGRVertexBuffer m_buffer;
    int m_1208[39];
    const SGGRDrawInfo *m_drawInfo;
};

struct SGGRTileState {
    int m_level;
    int m_4[24];
    int m_kind;
};

class CGGRTileOwner {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual const SGGRTileState *state() const;
};

struct SGGRElementAttribute {
    enum { IsBuilding = 5, IsTunnel = 2, IsBridge = 3 };

    unsigned roadClass() const { return m_level >> 2; }

    unsigned short m_0;
    unsigned short m_level;
    int m_4[2];
    unsigned m_color;
    unsigned short m_pointCount;
    signed char m_class;
    unsigned char m_priority;
    int m_20;
    char m_24[2];
    unsigned char m_kind;
    char m_27[5];
};

struct SGGRTilePlacement {
    int m_x;
    int m_y;
    int m_8[2];
};

struct SGGRElementBounds {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CGGRTileGeometry {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual int firstElement(int type) const;
    virtual int lastElement(int type) const;
    virtual int elementType(unsigned short element) const;
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void unused22();
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void describe(unsigned short element, SGGRElementAttribute *attribute) const;
    virtual int property(unsigned short element, int property) const;
    virtual void readBounds(unsigned short element, SGGRElementBounds *bounds) const;
    virtual int pointCount(unsigned short element) const;
    virtual int points(unsigned short element, int from, int step, CGGRTile *tile) const;
    virtual void readPlacement(SGGRTilePlacement *placement, unsigned char *shift) const;
};

class CGGRPolygonStyle {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual unsigned color() const;
};

class CGGRPolygonStyles {
public:
    CGGRPolygonStyle &style(const SGGRElementAttribute *attribute, int height) __asm__("FUN_09272200");
};

class CGGRStreetStyles {
public:
    const CGGRLineStyle *style(const SGGRElementAttribute *attribute) __asm__("FUN_09268db4");
};

struct SGGRTunnelStyle {
    int m_0[9];
    unsigned m_largestClass;
};

struct SGGRMapStyles {
    int m_0[320];
    CGGRPolygonStyles m_polygons;
    int m_1284[16];
    CGGRStreetStyles m_streets;
    int m_1352[253];
    SGGRTunnelStyle m_tunnels;
};

struct SGGRTileData {
    const CGGRTileGeometry *m_geometry;
    unsigned long long m_id;
    CGGRTileOwner *m_owner;
};

extern SGGRTileData emptyTileData __asm__("d_09d838a0");

class CGGRTileData {
public:
    CGGRTileData();
    CGGRTileData(const CGGRTileData &other);
    ~CGGRTileData();
    CGGRTileData &operator=(const CGGRTileData &other) __asm__("FUN_0925a66c");
    const SGGRTileData *operator->() const { return m_data; }
    bool isNull() const { return m_data == 0; }
    const int &level() const { return m_data->m_owner->state()->m_level; }
    const unsigned long long &id() const { return m_data->m_id; }
    int isValid() const
    {
        if (isNull()) {
            hbAssertFailed(527, fileCGGRTile);
            return false;
        }
        return m_data != &emptyTileData;
    }

private:
    SGGRTileData *m_data;
};

struct SGGRVertex {
    enum { IsFan = 1, IsStrip = 2, IsRestart = 7 };

    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_flags;
};

class CGGRPolygon;

class CGGRStrip;

class CGGRStripList {
public:
    CGGRStripList();
    ~CGGRStripList();
    void add(CGGRStrip *strip) __asm__("FUN_092f319c");

private:
    int m_0[11];
};

struct SGGRColorComponents {
    unsigned char m_blue;
    unsigned char m_green;
    unsigned char m_red;
    unsigned char m_alpha;
};

struct SGGRColor {
    SGGRColor();
    SGGRColor(unsigned value);
    SGGRColor(float red, float green, float blue, float alpha);

    const SGGRColorComponents &components() const { return reinterpret_cast<const SGGRColorComponents &>(*this); }

    unsigned m_value;
};

class CGGRPainter {
public:
    CGGRPainter();
    void drawRectangle(const SGGRPosition &from, const SGGRPosition &to, SGGRColor color, int width) __asm__("FUN_093c5388");
    void drawRectangle(const SGGRPoint &from, const SGGRPoint &to, SGGRColor color, int width) __asm__("FUN_093c53c0");
    void finish() __asm__("FUN_093c5420");

private:
    template <class T> void traceCorners(const T &from, const T &to, SGGRColor color, int width) const;
    void traceRectangle(SGGRPosition from, SGGRPosition to, SGGRColor color, int width) const __asm__("FUN_093c5304");

    int m_frame;
};

struct SGGRLimits {
    SGGRLimits();
    SGGRLimits(const SGGRPosition &a, const SGGRPosition &b);
    void unite(const SGGRLimits &other) __asm__("FUN_08d0cfbc");
    SGGRPosition corner(unsigned corner) const __asm__("FUN_092cfd8c");

    SGGRPosition m_from;
    SGGRPosition m_to;
};

class CGGRStrip {
public:
    CGGRStrip(const CGGRPolygon *polygon, int type, CGGRColorJob *job, const SGGRColor &color);
    CGGRStrip(const SGGRVertex *vertices, unsigned count, int type, CGGRColorJob *job, const SGGRColor &color);

    int m_0[5];
    SGGRLimits m_limits;
    int m_36[4];
};

class CGGRPolygon {
public:
    unsigned m_pointCount;
    int m_4[4];
    SGGRLimits m_limits;
};

class CGGRArea {
public:
    CGGRArea(const CHBList<TGeometryPoint> *points, CGGRAreaJob *job, const SGGRColor &color);

private:
    int m_0[13];
};

class CGGRDisplayList {
public:
    CGGRDisplayList();
    ~CGGRDisplayList()
    {
        operator delete(m_indices);
        operator delete(m_vertices);
    }

    unsigned size() const { return m_size; }

private:
    void *m_vertices;
    unsigned m_size;
    void *m_indices;
    int m_12;
};

struct SGGRTileRect {
    SGGRTileRect();
    SGGRTileRect(const SGGRTileRect &other);
    const int &x() const { return m_left; }
    const int &y() const { return m_top; }
    const int &width() const { return m_width; }
    const int &height() const { return m_height; }
    SGGRTileRect &operator=(const SGGRTileRect &other) __asm__("FUN_080bbd40");

    int m_left;
    int m_top;
    int m_width;
    int m_height;
};

struct SGGRTilePixels {
    unsigned m_count;
};

struct SGGRTileInfo {
    SGGRTileInfo();
    ~SGGRTileInfo() {}

    int m_level;
    unsigned long long m_tile;
    int m_isEmpty;
    CGGRTileData m_data;
    SGGRTileRect m_area;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_isVisible;
    SGGRTilePixels m_pixels;
};

class CGGRTile {
public:
    CGGRTile();
    CGGRTile(CGGROpenGL *openGL, const CGGRTransform &transform, const SGGRLimits &limits, const SGGRTileInfo *info);
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual ~CGGRTile();
    void releaseJobs() __asm__("FUN_092cf440");
    int addVertex(int, unsigned short x, unsigned short y, unsigned short flags) __asm__("FUN_092cf9d2");
    void addJob(CGGRTileJob *job) __asm__("FUN_092cfa10");
    CGGRAreaJob *areaJob(const CGGRAreaStyle *style, unsigned priority) __asm__("FUN_092cfa44");
    CGGRAreaJob *polygonJob(const CGGRAreaStyle *style, unsigned priority) __asm__("FUN_092cfb38");
    CGGRColorJob *colorJob(unsigned color, unsigned priority) __asm__("FUN_092cfb9c");
    int isUpToDate(float scale) __asm__("FUN_092cfcf0");
    void bindTextured(SGGRDrawContext *context) __asm__("FUN_092d002c");
    void bindPlain(SGGRDrawContext *context) __asm__("FUN_092d00f0");
    void addStrip(int type, unsigned count, const SGGRVertex *vertices, CGGRColorJob *job, const SGGRColor &color) __asm__("FUN_092d0198");
    void addStrips(unsigned color, unsigned count, const SGGRVertex *vertices, const SGGRColor &fill, unsigned priority) __asm__("FUN_092d0214");
    void addLine(int element, CGGRRouteMarker *marker, const SGGRTilePlacement *placement, unsigned char shift) __asm__("FUN_092d06cc");
    void addBuilding(unsigned index) __asm__("FUN_092d02e4");
    void addLineStrip(const void *vertices, unsigned count, const CGGRLineStyle *style, const SGGRLimits *limits, const SGGRColor *color, unsigned priority) __asm__("FUN_092d03c4");
    void addPolygon(int type, const CGGRPolygon *polygon, unsigned color, unsigned priority) __asm__("FUN_092d0bb0");
    void addArea(const CHBList<TGeometryPoint> &points, const CGGRAreaStyle *style, unsigned priority) __asm__("FUN_092d1620");
    void loadElements() __asm__("FUN_092d08fc");
    void prepare() __asm__("FUN_092d0b0c");
    void setTransform(const CGGRTransform &transform, const SGGRLimits &limits) __asm__("FUN_092d0cec");
    void touch(int index, const SGGRPosition &position, int vector, int mode) __asm__("FUN_092d0dc8");
    void begin(SGGRDrawContext *context, int isMatrixLoaded) const __asm__("FUN_092cfe40");
    void end(SGGRDrawContext *context, int isMatrixLoaded) const __asm__("FUN_092cffe4");
    void draw(SGGRDrawContext *context) __asm__("FUN_092d0f7c");
    void drawTextured(SGGRDrawContext *context) __asm__("FUN_092d1108");
    void buildLists(SGGRDrawContext *context) __asm__("FUN_092d11ec");
    const CGGRTileData &data() const { return m_data; }
    const SGGRTileInfo &info() const { return m_info; }
    int loadState() const { return m_info.m_isEmpty; }
    void loadBuffers(SGGRDrawContext *context) __asm__("FUN_092cf858");
    void loadPlainData() __asm__("FUN_092cf490");
    void loadTexturedData() __asm__("FUN_092cf4c4");
    void releaseBuffers() __asm__("FUN_092cf4f8");
    void setData(const CGGRTileData &data, SGGRMapStyles *styles)
    {
        m_data = data;
        m_styles = styles;
    }
    int isReady() const __asm__("FUN_092d0450");
    int isFixed() const __asm__("FUN_092d0650");
    CGGRTileJob *job(unsigned index) const __asm__("FUN_092d04b8");
    void highlight(int index, int color, CGGROpenGL *renderer) __asm__("FUN_092d053c");
    void unhighlight(int index, int color, CGGROpenGL *renderer) __asm__("FUN_092d04f0");
    void addPolyline(const CHBList<TGeometryPoint> &points, const CGGRLineStyle *style, unsigned priority) __asm__("FUN_092d0c6c");
    void finishJobs() __asm__("FUN_092cfdc4");
    void sortJobs() __asm__("FUN_092cfe04");
    int hasJobs() const { return m_lastJob != 0; }
    void updateLevel(SGGRDrawContext &context) __asm__("FUN_092d0eb8");
    void drawBounds(CGGRPainter *painter, SGGRColor color, int width) const __asm__("FUN_092d0664");

    CGGRTileContext *m_context;
    unsigned short *m_indices;
    SGGRTileSize m_size;
    CGGRTransform m_transform;
    int m_68;
    SGGRLimits m_limits;
    CGGRTileJob *m_changedJobs;
    CGGRTileJob *m_lastChangedJob;
    CGGRAreaJob *m_areaJob;
    CGGRColorJob *m_colorJob;
    CGGRTileJob *m_jobs;
    CGGRTileJob *m_lastJob;
    int m_112;
    int m_isPrepared;
    CGGRTileData m_data;
    SGGRMapStyles *m_styles;
    void *m_lineVertices;
    void *m_nextLineVertex;
    SGGRVertex *m_firstVertex;
    SGGRVertex *m_vertices;
    CGGRStripList m_strips;
    CGGRStripList m_texturedStrips;
    unsigned m_largestStrip;
    int m_236;
    int m_240;
    int m_shownLevel;
    int m_248;
    SGGRTileInfo m_info;
    int m_320;
    int m_324;
    int m_isChanged;
    int m_plainBuffer;
    int m_texturedBuffer;
    float m_scale;
    CGGRDisplayList *m_texturedList;
    CGGRDisplayList *m_plainList;
    CGGRTransform m_modelView;
    CGGRScale m_scales[2];
    CGGRTransform m_viewTransform;
    CGGRTransform m_screenTransform;
    int m_504;
};

#endif
