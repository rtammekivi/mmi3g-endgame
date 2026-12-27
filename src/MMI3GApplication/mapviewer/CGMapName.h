#ifndef CGMAPNAME_H
#define CGMAPNAME_H

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char mapNameFile[] __asm__(MAPNAME_FILE);

struct SGMapNamePoint {
    SGMapNamePoint() : m_x(0), m_y(0) {}
    SGMapNamePoint(int x, int y) : m_x(x), m_y(y) {}
    explicit SGMapNamePoint(const SGMapNamePoint *other)
    {
        m_x = other->m_x;
        m_y = other->m_y;
    }
    SGMapNamePoint(const SGMapNamePoint &other) { set(other.m_x, other.m_y); }
    ~SGMapNamePoint() {}
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    int operator==(const SGMapNamePoint &other) const { return m_x == other.m_x && m_y == other.m_y; }
    int isSame(const SGMapNamePoint &other) const { return !((m_x - other.m_x) | (m_y - other.m_y)); }
    int isEmpty() const { return !m_x || !m_y; }
    int x() const { return m_x; }
    int y() const { return m_y; }
    int isWithin(const SGMapNamePoint &from, const SGMapNamePoint &to) const
    {
        return m_x >= from.m_x && m_x <= to.m_x && m_y >= from.m_y && m_y <= to.m_y;
    }
    SGMapNamePoint &operator=(const SGMapNamePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    SGMapNamePoint &operator-=(const SGMapNamePoint &other)
    {
        m_x -= other.m_x;
        m_y -= other.m_y;
        return *this;
    }
    SGMapNamePoint &operator+=(const SGMapNamePoint &other)
    {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

inline SGMapNamePoint operator-(const SGMapNamePoint &a, const SGMapNamePoint &b)
{
    return SGMapNamePoint(a.m_x - b.m_x, a.m_y - b.m_y);
}

inline SGMapNamePoint operator+(const SGMapNamePoint &a, SGMapNamePoint b)
{
    return SGMapNamePoint(a.m_x + b.m_x, a.m_y + b.m_y);
}

struct SGMapNameSize {
    SGMapNameSize() : m_width(0), m_height(0) {}
    SGMapNameSize(int width, int height) : m_width(width), m_height(height) {}
    ~SGMapNameSize() {}
    bool isEmpty() const { return !m_width || !m_height; }
    int isUnset() const { return !m_width || !m_height; }
    int width() const { return m_width; }
    int height() const { return m_height; }
    void setWidth(int width) { m_width = width; }
    void setHeight(int height) { m_height = height; }

    int m_width;
    int m_height;
};

class CGMapNameRect {
public:
    CGMapNameRect() __asm__("FUN_080bbd60");
    CGMapNameRect(const SGMapNamePoint &origin, const SGMapNameSize &size);
    CGMapNameRect(const CGMapNameRect &other);
    CGMapNameRect &unite(const CGMapNameRect &other) __asm__("FUN_08cf9dd0");
    CGMapNameRect &operator=(const CGMapNameRect &other) __asm__("FUN_080bbd40");
    CGMapNameRect &intersect(const CGMapNameRect &other) __asm__("FUN_08d51ac0");
    CGMapNameRect &normalize() __asm__("FUN_080bc260");
    CGMapNameRect intersected(const CGMapNameRect &other) const __asm__("FUN_08cfd3e4");
    int contains(const SGMapNamePoint &point) const
    {
        return point.x() <= m_origin.x() + m_size.width() && point.x() >= m_origin.x()
               && point.y() <= m_origin.y() + m_size.height() && point.y() >= m_origin.y();
    }
    int covers(const SGMapNamePoint &point) const
    {
        return m_origin.x() <= point.x() && m_origin.x() + m_size.width() >= point.x()
               && m_origin.y() <= point.y() && m_origin.y() + m_size.height() >= point.y();
    }
    int intersects(int left, int top, int right, int bottom) const
    {
        return !(left > m_origin.x() + m_size.width() || top > m_origin.y() + m_size.height() || right < m_origin.m_x
                 || bottom < m_origin.m_y);
    }
    int intersects(const SGMapNamePoint &from, const SGMapNamePoint &to) const
    {
        return !(from.m_x > m_origin.x() + m_size.width() || from.m_y > m_origin.y() + m_size.height()
                 || to.m_x < m_origin.x() || to.m_y < m_origin.y());
    }
    int overlaps(const CGMapNameRect &other) const
    {
        return other.m_origin.x() < m_origin.x() + m_size.width() && other.m_origin.x() + other.m_size.width() > m_origin.x()
               && other.m_origin.y() < m_origin.y() + m_size.height() && other.m_origin.y() + other.m_size.height() > m_origin.y();
    }
    int x() const { return m_origin.m_x; }
    int y() const { return m_origin.m_y; }
    int width() const { return m_size.m_width; }
    int height() const { return m_size.m_height; }
    int right() const { return m_origin.m_x + m_size.m_width; }
    int bottom() const { return m_origin.m_y + m_size.m_height; }
    void setPosition(const SGMapNamePoint &position) { m_origin = position; }
    void move(const SGMapNamePoint &offset) { m_origin = SGMapNamePoint(m_origin.m_x + offset.m_x, m_origin.m_y + offset.m_y); }
    void setSize(const SGMapNameSize &size)
    {
        m_size.m_width = size.m_width;
        m_size.m_height = size.m_height;
        normalize();
    }
    void setCorners(int left, int top, int right, int bottom)
    {
        m_origin.m_x = left;
        m_origin.m_y = top;
        int width = right - left + 1;
        int height = bottom - top + 1;
        setSize(SGMapNameSize(width, height));
    }
    void setWidth(int width)
    {
        m_size.setWidth(width);
        normalize();
    }
    void setHeight(int height)
    {
        m_size.setHeight(height);
        normalize();
    }

    SGMapNamePoint m_origin;
    SGMapNameSize m_size;
};

class CGMapNameStyle;
class CGMapName;

struct SGPriorityEntry;

class CGMapCollision {
public:
    enum { ResultOccupied = 2 };

    virtual ~CGMapCollision();
    virtual int check(int left, int top, int right, int bottom, int type, short priority, short element, int ignored,
                      int isExact, unsigned id);
    virtual void removeName(unsigned long long tile, unsigned short element, int type, void *names);
    void remove(const CGMapName *name) __asm__("FUN_092a13c4");
    void setEntries(const SGPriorityEntry *entries, int count) __asm__("FUN_092a147c");
    void removeType(int type) __asm__("FUN_092a1420");
    void removeGlobal(int low, int high, int type, void *names, const SGMapNamePoint *position) __asm__("FUN_09283408");
    void begin(int type, CGMapName *name, int isBlocking, short element, int layer) __asm__("FUN_092a0e3c");
    void addRect(int left, int top, int right, int bottom) __asm__("FUN_092a0ec0");
    void end() __asm__("FUN_092a0f94");
};

class CGMapNameContext {
public:
    virtual void context0();
    virtual void context1();
    virtual void toDisplay(SGMapNamePoint &position);
    virtual void context3(SGMapNamePoint &position);
    virtual void context4(SGMapNamePoint &position);
    virtual void context5(SGMapNamePoint &position);
    virtual void toGeo(SGMapNamePoint &position);
    virtual void context7(SGMapNamePoint &position);
    virtual void toBuffer(SGMapNamePoint &position);
    virtual void displaySize(SGMapNamePoint &size);
    virtual void bufferSize(SGMapNamePoint &size);
    virtual int isPerspective();
    virtual void context12();
    virtual const CGMapNameRect &bufferRect();
    virtual unsigned short rotation();
    virtual int isTimeLeft();

    float scale() const { return m_scale; }
    void toMap(const CGMapNameRect &from, CGMapNameRect *to) __asm__("FUN_092a22f8");
    void toScreen(const CGMapNameRect &from, CGMapNameRect *to) __asm__("FUN_092a237c");

    CGMapNameRect m_displayRect;
    CGMapNameStyle *m_style;
    CGMapCollision *m_collision;
    float m_scale;
    unsigned m_minimumPriority;
    unsigned m_zoom;
};

class CGMapStyleTexture {
public:
    CGMapStyleTexture(int texture) __asm__("FUN_092afae4");

    int m_texture;
    short m_rect[4];
};

class CGMapNameTextureManager {
public:
    void release(CGMapStyleTexture *texture) __asm__("FUN_092b1a48");
};

class CGTexturedFace {
public:
    enum { KindFlat = 1, KindRotated = 2 };

    CGTexturedFace(int texture, float scale, float x, float y, float width, float height, int mode, float priority, int layer);
    CGTexturedFace(int texture, float scale, float x, float y, float width, float height, int mode, float priority, float directionX, float directionY, int layer);
    ~CGTexturedFace();
    void setElement(const unsigned long long &tile, unsigned short element)
    {
        m_tile = tile;
        m_element = element;
    }

    int m_texture;
    int m_4;
    int m_kind;
    int m_12[12];
    int m_isShared;
    int m_64[6];
    unsigned long long m_tile;
    unsigned short m_element;
    int m_100;
};

struct SGMapNameFaceAnchor {
    SGMapNameFaceAnchor() {}
    SGMapNameFaceAnchor(float x, float y) : m_x(x), m_y(y) {}
    void setNegated(const SGMapNamePoint &point)
    {
        m_x = -point.m_x;
        m_y = -point.m_y;
    }

    float m_x;
    float m_y;
};

struct SGMapNameFace {
    SGMapNameFace() : m_face(0), m_offsetX(0), m_offsetY(0) {}

    CGTexturedFace *m_face;
    float m_offsetX;
    float m_offsetY;
};

class CGMapNameDrawContext {
public:
    virtual void draw0();
    virtual void draw1();
    virtual void draw2();
    virtual void draw3();
    virtual void draw4();
    virtual void draw5();
    virtual void draw6();
    virtual void draw7();
    virtual void draw8();
    virtual void draw9();
    virtual void draw10();
    virtual void draw11();
    virtual void draw12();
    virtual void draw13();
    virtual void draw14();
    virtual void draw15();
    virtual void draw16();
    virtual void draw17();
    virtual void draw18();
    virtual void draw19();
    virtual void draw20();
    virtual void draw21();
    virtual void draw22();
    virtual void draw23();
    virtual void draw24();
    virtual void draw25();
    virtual void draw26();
    virtual void draw27();
    virtual void draw28();
    virtual void draw29();
    virtual void draw30();
    virtual void draw31();
    virtual void draw32();
    virtual void draw33();
    virtual void draw34();
    virtual void draw35();
    virtual void draw36();
    virtual void draw37();
    virtual void draw38();
    virtual void draw39();
    virtual void releaseImage(void *image);
    virtual int isImageUnused(void *image);
    virtual void draw42();
    virtual void draw43();
    virtual void draw44();
    virtual void draw45();
    virtual void draw46();
    virtual void draw47();
    virtual void draw48();
    virtual void draw49();
    virtual void draw50(int category);
    virtual void draw51();
    virtual void draw52();
    virtual void draw53();
    virtual void draw54();
    virtual void draw55();
    virtual void toScreen(SGMapNamePoint *position);
    virtual void draw57();
    virtual void draw58();
    virtual void addFace(CGTexturedFace *face);
    virtual void removeFace(CGTexturedFace *face);
    virtual void draw61();
    virtual void draw62();
    virtual void draw63(int kind, int x, int y);

    int m_4[4];
    CGMapNameTextureManager *m_textures;
};

struct SGMapNameLocation;
struct CGMapObjectSelection;
class CGMapNameIds;

int isNearRect(int left, int top, int right, int bottom, const SGMapNamePoint &point, int radius) __asm__("FUN_0929fbfe");

struct SGMapNameGlobalId {
    int m_low;
    int m_high;
};

class CGMapNameTarget {
public:
    enum Kind { KindImage, KindFace, KindAnimation, KindNone };

    CGMapNameTarget() __asm__("FUN_09346d24");
    ~CGMapNameTarget()
    {
        if (image())
            hbAssertFailed(120, mapNameFile);
    }
    void release(CGMapNameDrawContext *context) __asm__("FUN_09346d40");
    void *image() const { return m_image; }
    int isImage() const { return m_kind == KindImage; }
    int isFace() const { return m_kind == KindFace; }
    void forgetImage()
    {
        if (m_kind == KindImage)
            m_image = 0;
    }
    void setImage(void *image, int line)
    {
        if (m_image)
            hbAssertFailed(line, mapNameFile);
        m_kind = image == 0;
        m_image = image;
    }
    void setFace(CGTexturedFace *face, int line)
    {
        if (m_image)
            hbAssertFailed(line, mapNameFile);
        m_kind = face ? KindFace : KindNone;
        m_image = face;
        if (face) {
            if (!m_isOwner)
                face->m_isShared = 1;
            if (m_layout)
                static_cast<CGTexturedFace *>(m_image)->m_kind = CGTexturedFace::KindFlat;
        }
    }
    void setLayout(int layout, int line)
    {
        if (layout != m_layout) {
            if (m_image)
                hbAssertFailed(line, mapNameFile);
            m_layout = layout;
        }
    }
    void setOwner(int isOwner, int line)
    {
        if (isOwner != m_isOwner) {
            if (m_image)
                hbAssertFailed(line, mapNameFile);
            m_isOwner = isOwner;
        }
    }

    void *m_image;
    int m_kind;
    int m_isOwner;
    int m_layout;
};

class CGMapName {
public:
    enum Type { TypeNone, TypeIcon, TypeStreetSign };

    enum { TypeLandmark = 4, TypeContained = 6, TypeText = 12, TypeUnknown = 13 };

    CGMapName();
    virtual ~CGMapName();
    virtual void addCollisions(CGMapCollision *collision) = 0;
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) = 0;
    virtual void move(const SGMapNamePoint &offset) = 0;
    virtual int name5();
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view) = 0;
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) = 0;
    virtual void release(CGMapNameDrawContext *context) = 0;
    virtual void resetImages(CGMapNameDrawContext *context) = 0;
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode) = 0;
    virtual int collectNames(CGMapObjectSelection *hits, const SGMapNamePoint &point, CGMapNameDrawContext *context, CGMapNameIds *ids);
    virtual void location(SGMapNameLocation &location);
    virtual unsigned id();
    virtual void removeFrom(CGMapCollision *collision, void *names);
    virtual void trace();
    virtual const SGMapNamePoint &position();
    virtual int name17();

    void projectScale(CGMapNameContext *view, float *scale, float *anchorX, float *anchorY, SGMapNamePoint *position) __asm__("FUN_0929fedc");
    double angle(const SGMapNamePoint &point) __asm__("FUN_0929fcec");
    int projectFace(CGMapNameContext *view, void *face, SGMapNamePoint *from, SGMapNamePoint *to) __asm__("FUN_092a00b4");

    int isShown() const { return m_flag1; }

    CGMapName *m_next;
    unsigned m_type;
    unsigned m_isRemoved : 1;
    unsigned m_flag1 : 1;
    unsigned m_flag2 : 1;
    unsigned m_flag3 : 1;
    unsigned m_flag4 : 1;
};

#endif
