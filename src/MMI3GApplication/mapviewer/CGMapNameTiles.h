#ifndef CGMAPNAMETILES_H
#define CGMAPNAMETILES_H

struct SGMapNameShapePoint {
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
    int m_8[2];
};

struct SGMapNameShapeLimits {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct SGMapNameShapeInfo {
    enum { KindRamp = 2, KindTunnel = 3 };
    enum { FirstCity = 67, LastCity = 84 };

    unsigned short m_type;
    unsigned short m_class;
    int m_4[2];
    unsigned m_rank;
    int m_16[2];
    unsigned char m_24;
    unsigned char m_25;
    unsigned char m_kind;
    unsigned char m_27;
    int m_28;
};

struct SGMapNamingItem {
    unsigned short m_element;
    unsigned short m_signType;
    unsigned m_id;
    int m_8[3];
    unsigned short m_nameCount;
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
    virtual unsigned firstElement(int kind) const;
    virtual unsigned lastElement(int kind) const;
    virtual int elementKind(int element) const;
    virtual void geometry19();
    virtual void geometry20();
    virtual unsigned nameCount() const;
    virtual int name(unsigned index, int language, int size, char *text, SGMapNamingItem *item) const;
    virtual void geometry23();
    virtual void geometry24();
    virtual void geometry25();
    virtual int classify(int element, int, int, int, int, unsigned short *subClass, int) const;
    virtual void geometry27();
    virtual void describe(int shape, SGMapNameShapeInfo &info) const;
    virtual int property(int element, int kind) const;
    virtual void limits(int shape, SGMapNameShapeLimits &limits) const;
    virtual int pointCount(int shape) const;
};

int readPoints(const CGMapNameGeometry *geometry, int shape, int first, int isReversed, unsigned short count, SGMapNameShapePoint *points)
    __asm__("FUN_09246dc0");

struct SGNamingTileData {
    const CGMapNameGeometry *m_geometry;
};

extern SGNamingTileData emptyNamingTileData __asm__("d_09d838a0");

class CGNamingTileDataPtr {
public:
    CGNamingTileDataPtr();
    CGNamingTileDataPtr(const CGNamingTileDataPtr &other);
    ~CGNamingTileDataPtr();
    CGNamingTileDataPtr &operator=(const CGNamingTileDataPtr &other) __asm__("FUN_0925a66c");
    const CGMapNameGeometry *geometry() const { return m_data->m_geometry; }
    const CGMapNameGeometry *operator->() const { return m_data->m_geometry; }
    int name(unsigned index, int language, int size, char *text, SGMapNamingItem *item) const { return geometry()->name(index, language, size, text, item); }
    void describe(unsigned short element, SGMapNameShapeInfo &info) const { geometry()->describe(element, info); }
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

struct SGMapNameSource;

class CGMapNameTileSource {
public:
    CGMapNameTileSource() {}
    virtual ~CGMapNameTileSource();
    virtual unsigned short indexOf(unsigned long long tile, unsigned short first, unsigned short index);
    virtual void mark(unsigned long long tile, unsigned short element, int type, int isMarked);
    virtual void markPoi(const SGMapNameSource &poi, int isMarked);
    virtual int isMarked(unsigned long long tile, unsigned short element, int type);
    virtual CGNamingTileDataPtr tile(unsigned long long tile);
    virtual int isAvailable(unsigned long long tile);
    virtual void globalId(unsigned long long tile, unsigned short element, int &low, int &high);
};

extern unsigned lineBufferSize __asm__("d_09a5f2f4");
extern SGMapNamePoint *linePositions __asm__("d_09a5f2f8");
extern SGMapNameShapePoint *lineGeoPoints __asm__("d_09a5f2fc");
extern int lineBufferMutex __asm__("d_09d88f08");

extern "C" int pthread_mutex_lock(int *mutex);
extern "C" int pthread_mutex_unlock(int *mutex);
void allocateLineBuffers(unsigned count) __asm__("FUN_092a2024");
int isShapeShown(CGMapNameStyle *style, const SGMapNameShapeInfo &info) __asm__("FUN_0926e09c");

static inline int isOverlapping(const CGMapNameRect &area, int left, int top, int right, int bottom)
{
    return left < area.m_origin.x() + area.m_size.width() && right > area.m_origin.x() && top < area.m_origin.y() + area.m_size.height()
           && bottom > area.m_origin.y();
}

#endif
