#ifndef CGDRAWJOB_H
#define CGDRAWJOB_H

#pragma interface

class CGDrawObject;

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

class CGDrawObjectPool {
public:
    virtual ~CGDrawObjectPool();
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
    virtual void release(CGDrawObject *object);
};

struct CGDrawTileInfo {
    int m_id;
    char m_4[100];
    int m_routeType;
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
    char m_4[22];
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
    virtual void getElement(unsigned short index, CGDrawElement &element) const;
};

struct CGDrawTileContent {
    int isOutdated() const __asm__("FUN_09262d88");
    int id() const { return m_source->info().m_id; }

    CGDrawTileData *m_data;
    unsigned long long m_segment __attribute__((packed, aligned(4)));
    CGDrawTileSource *m_source;
};

class CGDrawTilePointer {
public:
    CGDrawTilePointer();
    CGDrawTilePointer(const CGDrawTilePointer &other);
    ~CGDrawTilePointer();
    CGDrawTileContent *operator->() const { return m_content; }
    int operator==(const CGDrawTilePointer &other) const
    {
        return m_content->m_segment == other.m_content->m_segment && m_content->id() == other.m_content->id();
    }

private:
    CGDrawTileContent *m_content;
};

struct CGDrawTileArea {
    CGDrawTileArea(const CGDrawTileArea &other);

    int m_values[4];
};

struct CGDrawTile {
    CGDrawTile();
    CGDrawTile(const CGDrawTile &other);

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
    CGDrawTileObjects(const CGDrawTile &tile, CGDrawObject *objects);

    CGDrawTile m_tile;
    CGDrawObject *m_objects;
};

struct CGDrawTileObjectsList {
    void insert(int index, int n, const CGDrawTileObjects *tiles) __asm__("FUN_0933aee8");
    void append(const CGDrawTileObjects &tile) { insert(m_count, 1, &tile); }

    int m_count;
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
    CGDrawTile &tile(int index) const { return m_tiles[index]; }

    CGDrawObjectList m_objects;
    CGDrawUsageList m_used;
    CGDrawTile *m_tiles;
    unsigned short m_capacity;
    unsigned short m_count;
    CGDrawObjectPool *m_pool;
};

struct CGDrawRoute {
    int typeStyle(int type) const __asm__("FUN_0933fb48");

    char m_0[768];
    int m_backwardStyle;
};

class CGDrawRouteStyle;

struct CGDrawStyles {
    CGDrawRouteStyle *find(const CGDrawElement &element) const __asm__("FUN_0926da38");
};

class CGDrawJobOwner {
public:
    CGDrawObjectQueue &queue() const { return *m_queue; }

    char m_0[304];
    CGDrawRoute *m_route;
    char m_308[104];
    CGDrawObjectPool *m_pool;
    char m_416[4];
    CGDrawStyles *m_styles;
    CGDrawObjectQueue *m_queue;
    char m_428[100];
    int m_isViewChanged;
    char m_532[56];
    CGDrawObjectList m_objects;
};

struct CGDrawVector {
    CGDrawVector() {}
    CGDrawVector(double x, double y) : m_x(x), m_y(y) {}
    CGDrawVector &operator=(const CGDrawVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

struct CGDrawPoint {
    int m_x;
    int m_y;
};

class CGDrawCamera {
public:
    void project(CGDrawVector &point) const __asm__("FUN_093359b4");
};

int roundToInt(double value) __asm__("FUN_09259a98");

class CGDrawJob {
public:
    void releaseObjects() __asm__("FUN_09338e54");
    int validateTileIndex(int index) const __asm__("FUN_09337074");
    int findTileIndex(const CGDrawTilePointer &content) const __asm__("FUN_09337154");
    CGDrawRouteStyle *getRouteStyle(const CGDrawTilePointer &content, CGDrawJobOwner *owner, int style,
                                    int element, int isBackward) const __asm__("FUN_0933728c");
    void collectTiles(CGDrawObjectQueue &queue, CGDrawTileObjectsList &tiles, int context) const
        __asm__("FUN_0933b844");
    CGDrawTilePointer findContent(unsigned long long segment, int id, CGDrawTileRequest *const *requests, int count) const
        __asm__("FUN_093386ec");

private:
    int m_0[9];
    CGDrawJobOwner *m_owner;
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
