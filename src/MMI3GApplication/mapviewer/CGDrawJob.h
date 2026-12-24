#ifndef CGDRAWJOB_H
#define CGDRAWJOB_H

#pragma interface

class CGDrawObject {
public:
    void setVisible(int isVisible) __asm__("FUN_092d063c");
};

struct CGDrawVector;
struct CGDrawBox;
struct CGDrawPolyline;
struct SGMapLineStyles;
struct SGMapManeuverCircle;
template <class T> class CHBList;
struct CGDrawTileContent;
struct CGDrawTile;
struct CGDrawStyles;
class CGDrawTilePointer;

extern "C" void *memset(void *, int, unsigned);
extern "C" void *memcpy(void *, const void *, unsigned);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char drawJobFile[] __asm__("s_09a0fb4c");
extern CGDrawTileContent emptyTileContent __asm__("d_09d838a0");

struct CGDrawObjectList {
    CGDrawObjectList();
    ~CGDrawObjectList();
    CGDrawObject *&at(int index) __asm__("FUN_092d4900");
    void insert(int index, int n, CGDrawObject *const *objects) __asm__("FUN_092d51e0");
    void remove(int first, int last) __asm__("FUN_092d5d98");
    void resize(int n, CGDrawObject *const &fill) __asm__("FUN_09317cd0");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGDrawObject **m_data;
    CGDrawObject *m_default;
};

struct CGDrawKeyList {
    int find(const int &key) const __asm__("FUN_09336d44");
    void insert(int index, int n, const int *keys) __asm__("FUN_0933a76c");
    void remove(int first, int last) __asm__("FUN_093391b4");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CGDrawObjectMap {
    CGDrawObject *take(int key) __asm__("FUN_09339214");
    CGDrawObject *put(int key, CGDrawObject *object) __asm__("FUN_0933a86c");

    CGDrawObjectList m_objects;
    CGDrawKeyList m_keys;
};

struct CGDrawPoint;

class CGDrawRequest;
struct CGDrawRequestList;
class CGDrawJobOwner;
class CGNameColor;
struct CGDrawSurfaceStyles;

class CGDrawTileCache {
public:
    void setMode(int isActive) __asm__("FUN_092a6230");
    void remove(const CGDrawTilePointer &content, int id, int isRoute, unsigned long long segment, float scale)
        __asm__("FUN_092a9084");
};

class CGDrawObjectPool {
public:
    virtual ~CGDrawObjectPool();
    virtual int allocateLine(const SGMapLineStyles &styles);
    virtual void setLine(int line, const SGMapLineStyles &styles);
    virtual void v4();
    virtual const SGMapLineStyles *line(int line) const;
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual CGDrawObject *begin(float scale, float angle, const CGDrawVector &position, const CGDrawBox &box,
                                int isVisible, const CGDrawTile *tile, int last);
    virtual void draw(const CGDrawPolyline &line, int style, int limit);
    virtual void v12();
    virtual void drawTile(const CGDrawTilePointer &content, const CGDrawStyles *styles);
    virtual void end();
    virtual void release(CGDrawObject *object);
    virtual void select(CGDrawObject *object);
    virtual void resume(CGDrawObject *object, float scale, float angle, const CGDrawVector &position, const CGDrawBox &box,
                        int last);
    virtual void drawRing(const CGDrawPolyline &line, int style, int limit);
    virtual void finish();
    virtual void v20();
    virtual void setLine(CGDrawObject *object, int index, int line);
    virtual void movePoint(CGDrawObject *object, int index, const CGDrawPoint &position, int point);
    virtual void v23();
    virtual void render(CGDrawRequest *const *requests, int count, CGDrawJobOwner *owner, int isReady, int frame,
                        CGDrawJobOwner *target);
    virtual int updateFrequency(int &frame) const;
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void clear(const CGNameColor &color);
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void setStyles(const CGDrawSurfaceStyles *styles);
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual int renderMode() const;
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual CGDrawTileCache *tileCache() const;
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void filterVisible(CGDrawRequestList &visible, CGDrawJobOwner *owner, int isReady);
    virtual int canPreload() const;
    virtual void v73();
    virtual CGDrawRequest **prepare(CGDrawRequest *const *requests, int &count);
};

struct CGDrawPoint {
    CGDrawPoint() {}
    int x() const { return m_x; }
    int y() const { return m_y; }
    CGDrawPoint(int x, int y) : m_x(x), m_y(y) {}
    CGDrawPoint(const CGDrawPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    void subtract(const CGDrawPoint &other)
    {
        m_x -= other.m_x;
        m_y -= other.m_y;
    }

    int m_x;
    int m_y;
};

struct CGDrawShapePoint {
    int x() const { return m_position.m_x; }
    int y() const { return m_position.m_y; }

    CGDrawPoint m_position;
    int m_8[2];
};

struct CGDrawStreetPoint {
    int m_x;
    int m_y;
    int m_8[2];
};

struct CGDrawOrigin;

struct CGDrawRouteId {
    CGDrawRouteId()
    {
        m_kind = 0xee;
        m_words[0] = 0;
        m_words[1] = 0;
        m_words[2] = 0;
        m_words[3] = 0;
    }
    CGDrawRouteId(const CGDrawRouteId &other)
    {
        m_kind = other.m_kind;
        m_words[0] = other.m_words[0];
        m_words[1] = other.m_words[1];
        m_words[2] = other.m_words[2];
        m_words[3] = other.m_words[3];
    }
    int operator==(const CGDrawRouteId &other) const
    {
        return m_kind == other.m_kind && m_words[0] == other.m_words[0]
            && m_words[1] == other.m_words[1] && m_words[2] == other.m_words[2] && m_words[3] == other.m_words[3];
    }
    const char *toString(char *text) const __asm__("FUN_08ca8c50");

    int m_words[4];
    unsigned char m_kind;
};

struct CGDrawTileInfo {
    int m_id;
    int m_lastLayer;
    char m_8[16];
    int m_firstLevel;
    int m_lastLevel;
    unsigned m_flags;
    char m_36[64];
    int m_isPending;
    int m_routeType;
    CGDrawRouteId m_routeId;
    int m_routeUpdates;
};

class CGDrawLocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual int locate(int index, const CGDrawShapePoint &position, unsigned short &element, unsigned short &first,
                       unsigned short &second, int *distance) const;
};

class CGDrawTileSource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual const CGDrawTileInfo &info() const;
};

struct CGDrawElement {
    short m_kind;
    unsigned short m_style;
    char m_4[14];
    unsigned char m_shape;
    char m_19[7];
    unsigned char m_type;
    char m_27[5];
};

class CGDrawTileData {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual CGDrawLocator *locator() const;
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int hasRoute() const;
    virtual void v15();
    virtual int firstElement(int kind) const;
    virtual int lastElement(int kind) const;
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void getElement(unsigned short index, CGDrawElement &element) const;
    virtual void v29();
    virtual void v30();
    virtual int pointCount(unsigned short element) const;
    virtual void v32();
    virtual void getOrigin(CGDrawShapePoint &origin, unsigned char &shift) const;
};

int readPoints(const CGDrawTileData *data, unsigned short element, unsigned short first, int isReversed,
               unsigned short count, CGDrawShapePoint *points) __asm__("FUN_09246dc0");
int readPoints(const CGDrawTileData *data, unsigned short element, unsigned short first, int isReversed,
               unsigned short count, CGDrawStreetPoint *points) __asm__("FUN_09246dc0");
int readPoints(const CGDrawTileData *data, unsigned short element, unsigned short first, int isReversed,
               unsigned short count, CGDrawOrigin *points) __asm__("FUN_09246dc0");

struct CGDrawArea {
    CGDrawArea(const CGDrawPoint &corner, const CGDrawPoint &size);
    CGDrawArea(const CGDrawArea &other);
    int left() const { return m_x; }
    int top() const { return m_y; }
    int right() const { return m_x + m_width; }
    int bottom() const { return m_y + m_height; }
    const CGDrawPoint &corner() const { return *reinterpret_cast<const CGDrawPoint *>(&m_x); }
    const CGDrawPoint &size() const { return *reinterpret_cast<const CGDrawPoint *>(&m_width); }
    int contains(const CGDrawPoint &point) const
    {
        return corner().m_x <= point.m_x && corner().m_x + size().m_x >= point.m_x && corner().m_y <= point.m_y &&
               corner().m_y + size().m_y >= point.m_y;
    }
    CGDrawArea intersected(const CGDrawArea &other) const __asm__("FUN_08cfd3e4");
    int isIntersecting(const CGDrawArea &other) const
    {
        CGDrawArea common(intersected(other));
        return common.m_width && common.m_height;
    }

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGDrawTileContent {
    int isOutdated() const __asm__("FUN_09262d88");
    int left() const { return m_area.m_x; }
    int top() const { return m_area.m_y; }
    int right() const { return m_area.m_x + m_area.m_width; }
    int bottom() const { return m_area.m_y + m_area.m_height; }
    unsigned long long segment() const { return m_segment; }
    int isPending() const { return m_source->info().m_isPending; }
    int firstLevel() const { return m_source->info().m_firstLevel; }
    int lastLevel() const { return m_source->info().m_lastLevel; }
    int id() const { return m_source->info().m_id; }
    int updates() const { return m_updates; }
    int lastLayer() const { return m_source->info().m_lastLayer; }
    int isDetailed() const { return m_source->info().m_flags >> 18 & 1; }
    int routeType() const { return m_source->info().m_routeType; }
    int routeUpdates() const { return m_source->info().m_routeUpdates; }
    CGDrawRouteId routeId() const { return m_source->info().m_routeId; }
    unsigned short readPoint(unsigned short element, unsigned short index, CGDrawShapePoint &point) const
    {
        const CGDrawTileData *data = m_data;
        return readPoints(data, element, index, 0, 1, &point);
    }
    unsigned short readPoint(unsigned short element, unsigned short index, CGDrawOrigin &point) const
    {
        const CGDrawTileData *data = m_data;
        return readPoints(data, element, index, 0, 1, &point);
    }
    CGDrawLocator *locator() const
    {
        CGDrawLocator *locator = m_data->locator();
        if (!locator)
            hbAssertFailed(78, drawJobFile);
        return locator;
    }
    int locate(int index, const CGDrawShapePoint &position, unsigned short &element, unsigned short &first,
               unsigned short &second) const
    {
        return locator()->locate(index, position, element, first, second, 0);
    }

    CGDrawTileData *m_data;
    unsigned long long m_segment __attribute__((packed, aligned(4)));
    CGDrawTileSource *m_source;
    int m_16[2];
    CGDrawArea m_area;
    int m_updates;
};

class CGDrawTilePointer {
public:
    CGDrawTilePointer();
    CGDrawTilePointer(const CGDrawTilePointer &other);
    CGDrawTilePointer &operator=(const CGDrawTilePointer &other) __asm__("FUN_0925a66c");
    ~CGDrawTilePointer();
    CGDrawTileContent *operator->() const { return m_content; }
    int isValid() const
    {
        if (!m_content) {
            hbAssertFailed(527, drawJobFile);
            return 0;
        }
        return m_content != &emptyTileContent;
    }
    int operator==(const CGDrawTilePointer &other) const
    {
        return m_content->m_segment == other.m_content->m_segment && m_content->id() == other.m_content->id();
    }

private:
    CGDrawTileContent *m_content;
};

struct CGDrawTileArea {
    CGDrawTileArea(const CGDrawTileArea &other);
    CGDrawTileArea &operator=(const CGDrawTileArea &other) __asm__("FUN_080bbd40");

    int m_values[4];
};

struct CGDrawTile {
    CGDrawTile();
    CGDrawTile(const CGDrawTile &other);
    CGDrawTile &operator=(const CGDrawTile &other)
    {
        m_isValid = other.m_isValid;
        m_key = other.m_key;
        m_context = other.m_context;
        m_content = other.m_content;
        m_area = other.m_area;
        m_36[0] = other.m_36[0];
        m_36[1] = other.m_36[1];
        m_36[2] = other.m_36[2];
        m_isCollected = other.m_isCollected;
        m_52[0] = other.m_52[0];
        m_52[1] = other.m_52[1];
        m_52[2] = other.m_52[2];
        m_52[3] = other.m_52[3];
        return *this;
    }

    int m_isValid;
    unsigned long long m_key __attribute__((packed, aligned(4)));
    int m_context;
    CGDrawTilePointer m_content;
    CGDrawTileArea m_area;
    int m_36[3];
    int m_isCollected;
    int m_52[4];
};

struct CGDrawTileObjects {
    CGDrawTileObjects();
    CGDrawTileObjects(const CGDrawTile &tile, CGDrawObject *objects);

    CGDrawTile m_tile;
    CGDrawObject *m_objects;
};

struct CGDrawTileObjectsList {
    CGDrawTileObjectsList(int capacity);
    ~CGDrawTileObjectsList();
    void insert(int index, int n, const CGDrawTileObjects *tiles) __asm__("FUN_0933aee8");
    void append(const CGDrawTileObjects &tile) { insert(m_count, 1, &tile); }
    void append(const CGDrawTile &tile, CGDrawObject *objects) { append(CGDrawTileObjects(tile, objects)); }
    CGDrawTileObjects &at(int index) __asm__("FUN_09338bf0");
    CGDrawTileObjects &last() { return at(m_count - 1); }

    int m_count;
    int m_capacity;
    CGDrawTileObjects *m_data;
    CGDrawTileObjects m_default;
};

struct CGDrawTileRequest {
    char m_0[120];
    CGDrawTilePointer m_content;
};

struct CGDrawEntry {
    CGDrawEntry() : m_first(0), m_last(0), m_width(0), m_height(0), m_12(0), m_16(0) {}

    int m_first;
    int m_last;
    short m_width;
    short m_height;
    int m_12;
    int m_16;
};

struct CGDrawEntryList {
    void resize(int n, const CGDrawEntry &fill) __asm__("FUN_0933ad08");
    void insert(int index, int n, const CGDrawEntry *entries) __asm__("FUN_0933ab18");
    void append(const CGDrawEntry &entry) { insert(m_count, 1, &entry); }

    int m_count;
    int m_capacity;
    CGDrawEntry *m_data;
    CGDrawEntry m_default;
};

struct CGDrawUsageList {
    CGDrawUsageList();
    ~CGDrawUsageList();

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CGDrawObjectQueue {
public:
    CGDrawObjectQueue(CGDrawObjectPool *pool);
    ~CGDrawObjectQueue();
    void releaseAll() __asm__("FUN_093389ec");
    void storeTile(const CGDrawTile &tile, unsigned index) __asm__("FUN_09336b70");
    void storeObject(CGDrawObject *object, unsigned index) __asm__("FUN_09338ec4");
    CGDrawTile &tile(int index) const { return m_tiles[index]; }

    CGDrawObjectList m_objects;
    CGDrawUsageList m_used;
    CGDrawTile *m_tiles;
    unsigned short m_capacity;
    unsigned short m_count;
    CGDrawObjectPool *m_pool;
};

struct CGDrawRoutePosition {
    int m_x;
    int m_y;
};

struct CGDrawRoutePart {
    int m_isUsed;
    int m_aheadLine;
    int m_behindLine;
    int m_12;
    int m_first;
    int m_last;
};

struct CGDrawRoutePartList {
    const CGDrawRoutePart &at(int index) const __asm__("FUN_09338a84");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGDrawRoutePart *m_data;
    CGDrawRoutePart m_default;
};

extern const CGDrawRoutePart emptyRoutePart __asm__("d_09d8aa3c");

struct CGDrawRouteSettingData {
    int m_isActive;
    int m_aheadLine;
    int m_behindLine;
    int m_12[2];
    int m_firstPoint;
    CGDrawRoutePartList m_parts;
    int m_60[2];
    int m_isStyleChanged;
};

class CGDrawRouteSetting {
public:
    CGDrawRouteSetting(const CGDrawRouteSetting &other);
    ~CGDrawRouteSetting();
    CGDrawRouteSettingData *operator->() const
    {
        if (!m_data)
            hbAssertFailed(324, drawJobFile);
        return m_data;
    }
    int firstPoint() const
    {
        if (!m_data)
            hbAssertFailed(369, drawJobFile);
        return m_data->m_firstPoint;
    }
    int partCount() const
    {
        if (!m_data)
            hbAssertFailed(378, drawJobFile);
        return m_data->m_parts.count();
    }
    const CGDrawRoutePart &part(int index) const
    {
        if (!m_data)
            hbAssertFailed(288, drawJobFile);
        if (index >= 0 && partCount() > index)
            return m_data->m_parts.at(index);
        return emptyRoutePart;
    }
    int aheadLine() const
    {
        if (!m_data)
            hbAssertFailed(333, drawJobFile);
        return m_data->m_aheadLine;
    }
    int behindLine() const
    {
        if (!m_data)
            hbAssertFailed(342, drawJobFile);
        return m_data->m_behindLine;
    }
    int isStyleChanged() const { return m_data->m_isStyleChanged; }

private:
    CGDrawRouteSettingData *m_data;
};

class CGGdbTileAccessor;
class CGPoiTileAccessor;
class CGTrailTileAccessor;
class CGRouteTileAccessor;

struct CGDrawCollector {
    int getGdbTiles(CHBList<CGGdbTileAccessor> &tiles) __asm__("FUN_0925f810");
    int getPoiTiles(CHBList<CGPoiTileAccessor> &tiles) __asm__("FUN_0925ffe4");
    int getTrailTiles(CHBList<CGTrailTileAccessor> &tiles) __asm__("FUN_09261214");
    int getRouteTiles(CHBList<CGRouteTileAccessor> &tiles) __asm__("FUN_09260a40");
};

struct CGDrawRoute {
    void setPosition(const CGDrawRouteId &id, int updates, int index, const CGDrawPoint &position)
        __asm__("FUN_0933e7fc");
    void updateSettings() __asm__("FUN_0933eb6c");
    CGDrawRouteSetting setting(const CGDrawRouteId &id) const __asm__("FUN_0933ea74");
    int isHidden() const __asm__("FUN_0933ee94");
    int typeStyle(int type) const __asm__("FUN_0933fb48");
    int carPosition(CGDrawRouteId &id, int &updates, int &index, CGDrawShapePoint &position) const
        __asm__("FUN_0933e93c");
    int previousPosition(CGDrawRouteId &id, int &updates, int &index, CGDrawShapePoint &position) const
        __asm__("FUN_0933e9cc");
    CGDrawRoutePosition point(const CGDrawRouteId &id, int index) const __asm__("FUN_0933ecbc");

    char m_0[668];
    int m_isSplit;
    char m_672[96];
    int m_backwardStyle;
    char m_772[216];
    CGDrawCollector m_collector;
};

struct CGDrawRouteRange;
struct CGDrawBase;
class CGDrawJobOwner;

struct CGDrawOrigin;

class CGDrawRouteStyle {
public:
    void draw(const CGDrawTilePointer &content, CGDrawJobOwner *owner, const int &target, int symbol,
              const CGDrawRouteRange &range, const CGDrawBase &base) __asm__("FUN_0927c624");
    void draw(unsigned short element, int firstPoint, const CGDrawOrigin &origin, CGDrawJobOwner *owner,
              const CGDrawTilePointer &content, const CGDrawBase &base) __asm__("FUN_0927be88");
    int line() __asm__("FUN_0927ba30");
};

struct CGDrawStreetStyle {
    int m_0[3];
    int m_line;
};

class CGDrawManeuverStyle {
public:
    int isValid() const { return m_entryCount != 0; }
    void draw(const CHBList<SGMapManeuverCircle> &maneuvers, const CGDrawPoint &origin, float scale) const
        __asm__("FUN_09273ca4");

private:
    int m_0[6];
    unsigned m_entryCount;
};

struct CGDrawOrigin;
class CGDrawTilePointer;

struct CGDrawTrailStyle {
    virtual ~CGDrawTrailStyle();
    virtual void v2();
    virtual void v3();
    virtual int isShown() const;
    void draw(unsigned short element, const CGDrawOrigin &position, CGDrawJobOwner *owner, const CGDrawTilePointer &tile,
              const CGDrawBase &base) __asm__("FUN_09271780");
};

struct CGDrawStreetStyles {
    CGDrawTrailStyle *trail(int index) const __asm__("FUN_09268ed0");
    CGDrawStreetStyle *find(const CGDrawElement &element) const __asm__("FUN_09268db4");

    char m_0[132];
};

struct CGDrawSurfaceStyles {
    char m_0[364];
};

struct CGDrawStyles {
    CGDrawRouteStyle *find(const CGDrawElement &element) const __asm__("FUN_0926da38");

    char m_0[984];
    CGDrawSurfaceStyles m_surfaces;
    CGDrawStreetStyles m_streets;
    CGDrawManeuverStyle m_maneuvers;
};

struct CGDrawVector {
    CGDrawVector() {}
    CGDrawVector(double x, double y) : m_x(x), m_y(y) {}
    CGDrawVector(const CGDrawVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGDrawVector &operator=(const CGDrawVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

struct CGDrawCorner {
    CGDrawPoint m_position;
    int m_8;
};

struct CGDrawCornerList {
    const CGDrawCorner &at(int index) const __asm__("FUN_08d356b0");
    int count() const { return m_count; }

    int m_count;
};

struct CGDrawBox {
    CGDrawBox();
    CGDrawBox(int left, int top, int right, int bottom);
    void extend(const CGDrawPoint &point) __asm__("FUN_08d0ba20");
    CGDrawPoint corner() const { return CGDrawPoint(m_values[0], m_values[1]); }
    int isEmpty() const { return m_values[0] >= m_values[2] || m_values[1] >= m_values[3]; }

    int m_values[4];
};

struct CGDrawPolyline {
    CGDrawPolyline();
    CGDrawPolyline(int capacity);
    ~CGDrawPolyline();
    void insert(int index, int n, const CGDrawPoint *points) __asm__("FUN_09256f60");
    void append(const CGDrawPoint &point) { insert(m_count, 1, &point); }

    int m_count;
    int m_capacity;
    CGDrawPoint *m_data;
    CGDrawPoint m_default;
};

struct CGDrawPolylineList {
    CGDrawPolylineList();
    ~CGDrawPolylineList();
    const CGDrawPolyline &at(int index) const __asm__("FUN_09338c80");
    void insert(int index, int n, const CGDrawPolyline *lines) __asm__("FUN_0933d1c0");
    void append(const CGDrawPolyline &line) { insert(m_count, 1, &line); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGDrawPolyline *m_data;
    CGDrawPolyline m_default;
};

struct CGDrawStreet {
    unsigned long long m_segment __attribute__((packed, aligned(4)));
    int m_id;
    int m_element;
};

struct CGDrawStreetList {
    const CGDrawStreet &at(int index) const __asm__("FUN_09285e2c");
    int count() const { return m_count; }

    int m_count;
};

struct CGDrawView {
    const float &scale() const { return m_scale; }

    CGDrawVector m_position;
    char m_16[12];
    float m_scale;
};

struct CGDrawManeuverList {
    const SGMapManeuverCircle &operator[](int index) const __asm__("FUN_09281efc");
    int count() const { return m_count; }

    int m_count;
    int m_4[7];
};

struct CGDrawSize {
    CGDrawSize &operator=(const CGDrawSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

struct CGDrawScreen {
    const CGDrawSize &size() const { return m_size; }

    int m_0[2];
    CGDrawSize m_size;
};

struct CGDrawNameOwner;
class CGDrawProjection;

class CGDrawJobOwner {
public:
    void setPois(int pois) __asm__("FUN_09336daa");
    CGDrawObjectQueue &queue() const { return *m_queue; }
    CGDrawObjectMap *objectMap() const { return reinterpret_cast<CGDrawObjectMap *>(m_queue); }
    double scale() const __asm__("FUN_0933575c");

    char m_0[112];
    CGDrawView m_view;
    char m_144[16];
    CGDrawScreen m_screen;
    char m_176[100];
    CGDrawCornerList m_corners;
    char m_280[20];
    int m_loadScale;
    CGDrawRoute *m_route;
    class CGTmcSource *m_tmcSource;
    CGDrawVector m_carPosition;
    char m_328[20];
    int m_routeIndex;
    int m_352;
    CGDrawPoint m_routePosition;
    CGDrawRouteId m_routeId;
    int m_routeUpdates;
    char m_388[20];
    int m_isCarShown;
    CGDrawObjectPool *m_pool;
    CGDrawProjection *m_projection;
    CGDrawStyles *m_styles;
    CGDrawObjectQueue *m_queue;
    CGDrawNameOwner *m_nameOwner;
    int m_frame;
    char m_436[48];
    CGDrawManeuverList m_maneuvers;
    int m_hasNewTiles;
    int m_isProjected;
    int m_524;
    int m_isViewChanged;
    unsigned m_changes;
    char m_536[44];
    int m_hasStreets;
    CGDrawStreetList *m_streets;
    CGDrawObjectList m_objects;
    int m_streetLayers[5];
    int m_hasTargets;
    int m_targets[20];
    int m_isForced;
};

class CGDrawCamera {
public:
    void project(CGDrawVector &point) const __asm__("FUN_093359b4");
};

int roundToInt(double value) __asm__("FUN_09259a98");

struct CGDrawOrigin : CGDrawPoint {
    CGDrawOrigin() { memset(this, 0, sizeof(*this)); }
    CGDrawOrigin(int x, int y)
    {
        memset(this, 0, sizeof(*this));
        m_x = x;
        m_y = y;
    }
    void clear()
    {
        m_8 = 0;
        m_12 = 0;
        m_x = 0;
        m_y = 0;
        m_14 = 0;
    }

    CGDrawOrigin &operator=(const CGDrawOrigin &other)
    {
        memcpy(this, &other, sizeof(*this));
        return *this;
    }

    int m_8;
    short m_12;
    short m_14;
};

struct CGDrawBase {
    CGDrawBase();
    CGDrawBase(const CGDrawOrigin &origin, unsigned shift) __asm__("FUN_09336a88");
    CGDrawBase &operator=(const CGDrawBase &other)
    {
        memcpy(this, &other, sizeof(*this));
        return *this;
    }

    int m_x;
    int m_y;
    int m_8[2];
    int m_shift;
};

struct CGDrawRoutePoint {
    int operator<(const CGDrawRoutePoint &other) const
    {
        return m_element < other.m_element || (m_element == other.m_element && m_point < other.m_point);
    }
    int operator>(const CGDrawRoutePoint &other) const
    {
        return m_element > other.m_element || (m_element == other.m_element && m_point > other.m_point);
    }

    int m_element;
    int m_point;
};

struct CGDrawRouteEnd {
    CGDrawRouteEnd &operator=(const CGDrawRouteEnd &other)
    {
        memcpy(this, &other, sizeof(*this));
        return *this;
    }
    CGDrawRouteEnd &operator=(const CGDrawOrigin &origin)
    {
        memcpy(this, &origin, sizeof(*this));
        return *this;
    }
    void clear()
    {
        m_0 = 0;
        m_4 = 0;
        m_8 = 0;
        m_12 = 0;
        m_14 = 0;
    }

    int m_0;
    int m_4;
    int m_8;
    short m_12;
    short m_14;
};

struct CGDrawRouteRange {
    int m_isActive;
    int m_line;
    int m_firstPoint;
    int m_isAhead;
    CGDrawRoutePoint m_first;
    CGDrawRoutePoint m_last;
    CGDrawRouteEnd m_begin;
    CGDrawRouteEnd m_end;
};

struct CGDrawRouteRangeList {
    CGDrawRouteRangeList(int capacity);
    ~CGDrawRouteRangeList();
    CGDrawRouteRange &at(int index) __asm__("FUN_09338c28");
    int count() const { return m_count; }
    CGDrawRouteRange &last() { return at(m_count - 1); }
    void insert(int index, int n, const CGDrawRouteRange *ranges) __asm__("FUN_0933b95c");
    void append(const CGDrawRouteRange &range) { insert(m_count, 1, &range); }

    int m_count;
    int m_capacity;
    CGDrawRouteRange *m_data;
    CGDrawRouteRange m_default;
};

class CGDrawRequest {
public:
    int isFixed() const __asm__("FUN_092d0650");
    int isReady(float scale) const __asm__("FUN_092cfcf0");

    char m_0[120];
    CGDrawTilePointer m_content;
};

struct CGDrawRequestList {
    CGDrawRequestList();
    ~CGDrawRequestList();
    CGDrawRequest *&at(int index) __asm__("FUN_092d4900");
    void insert(int index, int n, CGDrawRequest *const *requests) __asm__("FUN_092d51e0");
    void append(CGDrawRequest *const &request) { insert(m_count, 1, &request); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGDrawRequest **m_data;
    CGDrawRequest *m_default;
};

struct CGDrawQuad {
    CGDrawPoint corner(int index) const __asm__("FUN_092cfd8c");
};

struct CGDrawFrameRequest {
    char m_0[72];
    CGDrawQuad m_quad;
};

class CGDrawJob {
public:
    int calcBaseShift(const CGDrawTilePointer &tile, const CGDrawPoint &point, unsigned shift, CGDrawBase *base) const
        __asm__("FUN_09337e78");
    int findCarPoint(const CGDrawTilePointer &tile, unsigned short &element, unsigned short &first,
                     unsigned short &second, CGDrawShapePoint &position) const __asm__("FUN_093373b4");
    int findCarPoint(const CGDrawTilePointer &tile, unsigned short &element, unsigned short &first,
                     unsigned short &second, CGDrawOrigin &position) const __asm__("FUN_093373b4");
    int determineCarPos(const CGDrawTilePointer &tile, int &element, int &point, CGDrawShapePoint &position) const
        __asm__("FUN_09337568");
    int calcRouteRangeToUpdate(const CGDrawTilePointer &tile, int &firstElement, int &firstPoint, CGDrawShapePoint &first,
                               int &lastElement, int &lastPoint, CGDrawShapePoint &last) const __asm__("FUN_093379fc");
    int findSplitPoint(const CGDrawTilePointer &tile, int index, int &element, int &point) const
        __asm__("FUN_09337758");
    int splitRoute(const CGDrawTilePointer &tile, int index, const CGDrawRouteRange &range, CGDrawRouteRange &current,
                   CGDrawRouteRangeList &ranges) const __asm__("FUN_0933ba74");
    int checkTilesReadyToRender(CGDrawRequestList &ready, CGDrawRequestList &pending, CGDrawRequest *const *requests,
                                int count) const __asm__("FUN_09338fe4");
    CGDrawArea calcRotationSquare() const __asm__("FUN_09338cb8");
    void releaseObjects() __asm__("FUN_09338e54");
    int validateTileIndex(int index) const __asm__("FUN_09337074");
    int findTileIndex(const CGDrawTilePointer &content) const __asm__("FUN_09337154");
    CGDrawRouteStyle *getRouteStyle(const CGDrawTilePointer &content, CGDrawJobOwner *owner, int style,
                                    int element, int isBackward) const __asm__("FUN_0933728c");
    void collectSegments(const CGDrawTilePointer &content, const CGDrawRouteSetting &setting, const CGDrawRouteRange &range,
                         CGDrawRouteRangeList &fragments) const __asm__("FUN_0933bb84");
    void drawSegments(const CGDrawTilePointer &content, const int &target, const CGDrawRouteSetting &setting,
                      const CGDrawRouteRange &range, const CGDrawBase &base) const __asm__("FUN_0933c1a8");
    void collectTiles(CGDrawObjectQueue &queue, CGDrawTileObjectsList &tiles, int context) const
        __asm__("FUN_0933b844");
    CGDrawTilePointer findContent(unsigned long long segment, int id, CGDrawTileRequest *const *requests, int count) const
        __asm__("FUN_093386ec");
    void appendStreet(CGDrawPolylineList &lines, int index, CGDrawTilePointer content, int &style) const
        __asm__("FUN_0933d32c");
    void drawStreets(CGDrawTileRequest *const *requests, int count) __asm__("FUN_0933d438");
    void createStreetLayers(int style) __asm__("FUN_0933878c");
    void drawTileFrame(const CGDrawFrameRequest *request, int isReady, int isSelected) __asm__("FUN_09339b00");
    void drawTileFrame(const CGDrawObject *object, int isReady, int isSelected) __asm__("FUN_09339b00");
    void generateManeuverTile(const CHBList<SGMapManeuverCircle> &maneuvers) __asm__("FUN_0933a8ec");
    void clearManeuverTile() __asm__("FUN_09339280");
    int generateTrailTile(CGDrawTileObjectsList &tiles, const CGDrawTilePointer &content) __asm__("FUN_0933b7b0");
    CGDrawRequest **requests(int &count) const __asm__("FUN_09338a50");
    int execute() __asm__("FUN_0933d650");
    int collectDrawTiles() __asm__("FUN_0933caa4");
    void updateTileList(CGDrawTileObjectsList &tiles) __asm__("FUN_0933b0b0");
    int processTileInfo(CGDrawTileObjectsList &tiles, const CGDrawTilePointer &content, int index)
        __asm__("FUN_0933b5a4");
    inline void generatePart(const CGDrawTilePointer &content, CGDrawObject *objects, const CGDrawRouteSetting &setting,
                             int relation);
    int generateRouteTile(CGDrawTileObjectsList &tiles, const CGDrawTilePointer &content) __asm__("FUN_0933c790");
    void generateRoute(const CGDrawTilePointer &content, CGDrawObject *objects, const CGDrawRouteSetting &setting,
                       int relation) __asm__("FUN_0933c28c");
    void generateSelectedRoute(const CGDrawTilePointer &content, CGDrawObject *objects,
                               const CGDrawRouteSetting &setting) __asm__("FUN_09339d18");
    void generateSplitRoute(const CGDrawTilePointer &content, CGDrawObject *objects) __asm__("FUN_093381c8");
    void startTile(CGDrawTileObjects &tile, const CGDrawTilePointer &content) __asm__("FUN_0933a2f0");
    void generateTempTile(const CGDrawTilePointer &tile, CGDrawObject *object) __asm__("FUN_09337fc0");

private:
    int m_0[9];
    CGDrawJobOwner *m_owner;
    CGDrawSize m_size;
    int m_pendingLine;
    int m_readyLine;
    int m_selectedLine;
};

class CGDrawEntries {
public:
    void set(const CGDrawEntry *entries, unsigned count) __asm__("FUN_0933ad8c");

private:
    int m_0[121];
    CGDrawEntryList m_entries;
};

class CGDrawContext {
public:
    void project(int x, int y, CGDrawVector &point) const __asm__("FUN_09336f50");
    void project(int x, int y, CGDrawPoint &point) const __asm__("FUN_09336fbc");

private:
    int m_0[9];
    CGDrawCamera *m_camera;
};

class CGDrawPen {
public:
    void setAlpha(int alpha) __asm__("FUN_09336888");

private:
    int m_color;
    float m_width;
};

void setLineAlpha(int alpha) __asm__("FUN_092b38c4");

#endif
