/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-optimize-sibling-calls -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CGMapRedrawerC1EP9CGMapViewP17CGMapRenderDevicei=0x092a03e0 _ZN25CGMapNamingTileCollectionC1Ev=0x092a2820 _ZN12CGMapPainterC1EP11CGMapStylesR25CGMapNamingTileCollectionP9CGMapViewRiS6_=0x09281c9c _ZN16CGMapNamePainterC1EP11CGMapStylesR12CGMapPainterR25CGMapNamingTileCollectionP9CGMapViewP17CGMapRenderDeviceRiSA_=0x0928b3e4 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN17CGMapRenderTargetC1Ev=0x08d0678c pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
extern int isRedrawEnabled __asm__("d_09a5f2e4");

extern "C" int pthread_mutex_lock(int *mutex);
extern "C" int pthread_mutex_unlock(int *mutex);

struct SGMapExtent {
    SGMapExtent &operator=(const SGMapExtent &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

struct SGMapOffset {
    SGMapOffset() : m_x(0), m_y(0) {}
    SGMapOffset &operator=(const SGMapOffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGMapRenderTarget {
    CGMapRenderTarget();

    SGMapExtent m_size;
    int m_8[4];
    SGMapExtent m_visibleSize;
    int m_32[30];
};

struct SGMapViewport {
    int m_x;
    int m_y;
    SGMapExtent m_extent;
};

class CGMapProjection {
public:
    const SGMapViewport &viewport() const { return m_viewport; }

private:
    int m_0[40];
    SGMapViewport m_viewport;
};

class CGMapRenderDevice {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void reserved51();
    virtual void reserved52();
    virtual void reserved53();
    virtual void reserved54();
    virtual void reserved55();
    virtual void reserved56();
    virtual void reserved57();
    virtual void reserved58();
    virtual void reserved59();
    virtual void reserved60();
    virtual void reserved61();
    virtual void reserved62();
    virtual void reserved63();
    virtual void reserved64();
    virtual void reserved65();
    virtual void reserved66();
    virtual void reserved67();
    virtual void reserved68();
    virtual void reserved69();
    virtual float pixelRatio() const;
};

class CGMapDrawContext {
public:
    void begin(const CGMapProjection &projection, const CGMapRenderTarget &target, int isExact, float pixelRatio) __asm__("FUN_092af280");

private:
    int m_0[7];
};

class CGMapStyles;

class CGMapView {
public:
    CGMapStyles *styles() { return (CGMapStyles *)m_styles; }
    void setScale(int scale) __asm__("FUN_092a220c");

    int m_0[10];
    CGMapDrawContext m_context;
    int m_styles[1];
};

class CGMapNamingTileCollection {
public:
    CGMapNamingTileCollection();

private:
    int m_0[4651];
};

class CGMapPainter {
public:
    CGMapPainter(CGMapStyles *styles, CGMapNamingTileCollection &tiles, CGMapView *view, int &pending, int &finished);
    int isDrawn(CGMapView *view, int layers) __asm__("FUN_09284f78");
    int collect(CGMapView *view, int layers, int tiles, short *icons, short *names) __asm__("FUN_09280c18");
    int step(CGMapView *view, short *icons, short *names) __asm__("FUN_092809e8");

private:
    int m_0[3944];
};

class CGMapNamePainter {
public:
    CGMapNamePainter(CGMapStyles *styles, CGMapPainter &painter, CGMapNamingTileCollection &tiles, CGMapView *view,
                     CGMapRenderDevice *device, int &pending, int &finished);
    int collect(CGMapView *view, unsigned flags, const SGMapOffset &offset, int mode, int hasIcons, int hasNames, int limit, int isLast)
        __asm__("FUN_0928ff1c");
    int step(CGMapView *view) __asm__("FUN_0928e954");

private:
    int m_0[398];
};

class CHBMutexPair {
public:
    CHBMutexPair(int isRecursive, int isLocked);

    int m_mutex[2];
};

class CGMapRedrawer {
public:
    enum State { StateTiles, StateNext, StateNames, StatePaint, StateDone };

    enum { IsDrawn = 32 };

    CGMapRedrawer(CGMapView *view, CGMapRenderDevice *device, int request);
    void begin(CGMapView *view, const CGMapProjection &projection, int layers, int tiles, int isCollecting, int drawnLayers, int isPartial, int flags, int style,
               const SGMapOffset &offset, int limit, int scale) __asm__("FUN_092a0534");
    int step() __asm__("FUN_092a06a0");

private:
    CGMapStyles *m_styles;
    CGMapNamingTileCollection m_tiles;
    CGMapPainter m_painter;
    CGMapNamePainter m_names;
    short m_iconCount;
    short m_nameCount;
    int m_pending;
    int m_finished;
    int m_active;
    int m_state;
    int m_flags;
    CGMapView *m_view;
    int m_mode;
    SGMapOffset m_offset;
    int m_limit;
    int m_request;
    CGMapRenderDevice *m_device;
    CHBMutexPair m_mutex;
};

CGMapRedrawer::CGMapRedrawer(CGMapView *view, CGMapRenderDevice *const device, int request)
    : m_styles(view->styles()), m_painter(m_styles, m_tiles, view, m_pending, m_finished),
      m_names(m_styles, m_painter, m_tiles, view, device, m_pending, m_finished), m_iconCount(0), m_nameCount(0), m_pending(0), m_finished(0),
      m_active(0), m_state(StateDone), m_flags(0), m_view(0), m_mode(0), m_limit(-1), m_request(request), m_device(device), m_mutex(1, 0)
{
}

void CGMapRedrawer::begin(CGMapView *view, const CGMapProjection &projection, int layers, int tiles, int isCollecting, int drawnLayers, int isPartial, int flags,
                          int mode, const SGMapOffset &offset, int limit, int scale)
{
    if (!isRedrawEnabled)
        return;
    pthread_mutex_lock(m_mutex.m_mutex);
    view->setScale(scale);
    CGMapRenderTarget target;
    target.m_visibleSize = target.m_size = projection.viewport().m_extent;
    view->m_context.begin(projection, target, 0, m_device->pixelRatio());
    m_state = StateTiles;
    m_flags = flags;
    m_view = view;
    m_mode = mode;
    m_offset = offset;
    m_limit = limit;
    if (isPartial && m_painter.isDrawn(view, drawnLayers))
        m_flags |= IsDrawn;
    if (isCollecting) {
        pthread_mutex_lock(m_mutex.m_mutex);
        short icons = 0;
        short names = 0;
        m_painter.collect(view, layers, tiles, &icons, &names);
        m_iconCount += icons;
        m_nameCount += names;
        pthread_mutex_unlock(m_mutex.m_mutex);
    }
}

int CGMapRedrawer::step()
{
    if (!isRedrawEnabled)
        return 0;
    int isActive = 1;
    if (m_view) {
        switch (m_state) {
        case StateTiles: {
            short icons = 0;
            short names = 0;
            if (!m_painter.step(m_view, &icons, &names))
                m_state++;
            m_iconCount += icons;
            m_nameCount += names;
            break;
        }
        case StateNext:
            m_state++;
            break;
        case StateNames:
            if (m_names.collect(m_view, m_flags, m_offset, m_mode, m_iconCount != 0, m_nameCount != 0, m_limit, 1))
                m_state = StatePaint;
            else
                m_state = StateDone;
            m_iconCount = m_nameCount = 0;
            break;
        case StatePaint:
            if (!m_names.step(m_view))
                m_state = StateDone;
            break;
        default:
            isActive = 0;
        }
    } else
        isActive = 0;
    if (m_state == StateDone)
        isActive = 0;
    return isActive;
}
