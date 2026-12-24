#ifndef CGGROPENGL_H
#define CGGROPENGL_H

#pragma interface

#include "CG3DRectangleSet.h"
#include "CGGRTile.h"
#include "CGMapLineStyles.h"
#include "CHBSortedList.h"
#include "CHBTrace.h"

class CHBMutex;
extern "C" int pthread_mutex_lock(CHBMutex *mutex);
extern "C" int pthread_mutex_unlock(CHBMutex *mutex);

class CGGRLock {
public:
    CGGRLock(int *mutex) : m_mutex((CHBMutex *)mutex) { pthread_mutex_lock(m_mutex); }
    ~CGGRLock() { pthread_mutex_unlock(m_mutex); }

private:
    CHBMutex *m_mutex;
};

class CGGRImage;
class CGGRPixelBuffer;
class CGGRSignSource;
class CGGlobeCamera;
struct CScreenRect;
struct SGGlobeStyles;

struct SGGRDirtyArea : CG3DRectangle {
    int isEmpty() const { return left() >= right() && top() >= bottom(); }
    void clear() __asm__("FUN_092d3674");
    void grow(int margin) __asm__("FUN_092d5320");
};

struct SGGRFillStyle {
    SGGRFillStyle();

    int m_0;
    CGGRImage *m_image;
    int m_8[11];
};

class CGGRFillStyle {
public:
    CGGRFillStyle(const SGGRFillStyle &fill);
    const SGGRFillStyle &fill() const __asm__("FUN_09320fac");

private:
    int m_0[15];
};

class CGGRRenderer {
public:
    void setMode(int mode) __asm__("FUN_092f68b8");
    virtual ~CGGRRenderer();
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
    virtual void releaseData();
    virtual void unused17();
    virtual int render(CGGRTile **tiles, int count, const CGGlobeCamera *camera, int mode, int isForced, SGGlobeStyles *styles);
    virtual void unused19();
    virtual void unused20();
    virtual void unused21();
    virtual void drawImage(int, int, int, int image);
    virtual void unused23();
    virtual void unused24();
    virtual void unused25();
    virtual void unused26();
    virtual void unused27();
    virtual void unused28();
    virtual int finish();
    virtual void unused30();
    virtual void unused31();
    virtual void drawText(int, int, int, int, int, int, int, int, int, int);
    virtual void drawIcon(int, int, int, int, int);
    virtual void unused34();
    virtual void unused35();
    virtual void unused36();
    virtual void unused37();
    virtual void unused38();
    virtual void unused39();
    virtual int scale() const;
    virtual void unused41();
    virtual void unused42();
    virtual CGGRTileContext *view() const;
    virtual void start();
    virtual void stop();
    virtual void unused46();
    virtual void unused47();
    virtual void setLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles);
    virtual void removeLineStyle(CGGRLineStyle *style);
    virtual void setAreaStyle(CGGRFillStyle *style, const SGGRFillStyle *fill);
    virtual void removeAreaStyle(CGGRFillStyle *style);
    virtual void add(CGGRTile *tile);
    virtual void unused53();
    virtual void removeImage(CGGRImage *image);
    virtual void unused55();
    virtual void unused56();
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void drawShape(int, int, int, int, int, int, int, int, int);
    virtual void unused61();
    virtual void unused62();
    virtual void unused63(const CScreenRect &area);
    virtual void setHighlighted(int isHighlighted);
    virtual void unused65();
    virtual void unused66();
    virtual int isVisible(int level, int tile) const;
    virtual void invalidate();
    virtual void touch(int tile, int index, const SGGRPosition &position, int mode);
};

class CGGRJobBase;
class CGGRTileRenderer;
class CGVertexBufferManager;
class CGGRVBOBackend;

class CGGRTileCache {
public:
    CGGRTileCache(const char *name);
    ~CGGRTileCache();
    void release() __asm__("FUN_0931dea0");
    void append(CGGRJobBase *job) __asm__("FUN_0931ddb4");

private:
    int m_0[8];
};

class CGGRTileList {
public:
    CGGRTileList();
    ~CGGRTileList();
    int count() const { return m_count; }
    CGGRTile *&operator[](int index) __asm__("FUN_092d4d88");
    void insert(int index, int count, CGGRTile *const *tiles) __asm__("FUN_092d51e0");
    void append(CGGRTile *const &tile) { insert(m_count, 1, &tile); }

private:
    int m_count;
    int m_capacity;
    CGGRTile **m_data;
    CGGRTile *m_default;
};

class CGGRSortedTileList : public CGGRTileList {
public:
    CGGRSortedTileList(int allowsDuplicates);
    ~CGGRSortedTileList();
    int find(CGGRTile *const &tile) const __asm__("FUN_092d59cc");
    int insertSorted(CGGRTile *const &tile) __asm__("FUN_092d5bc8");

private:
    int m_allowsDuplicates;
    int m_compare;
};

class CGGRSurfaceIds {
public:
    CGGRSurfaceIds(const CGGRSurfaceIds &other);
    ~CGGRSurfaceIds();
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");
    void insert(int index, int count, const int *values) __asm__("FUN_0806bdc8");
    void append(const int &value) { insert(m_count, 1, &value); }

private:
    int m_count;
    int m_4[3];
};

class CHBJob;
class CHBJobId;

class CGGRJobs {
public:
    CGGRJobs(const char *name, int priority);
    ~CGGRJobs();
    CHBJobId add(CHBJob *job, unsigned priority) __asm__("FUN_08c77c64");

private:
    int m_0[10];
};

class CGGRTextureImage;

class CGGRNameContext {
public:
    void releaseNames(int context) __asm__("FUN_09286728");

    int m_0[333];
    int m_context;
    int m_1336[77];
    int m_mutex[1];
};

struct CGGRNameView {
    int m_0[8596];
    CGGRNameContext m_names;
};

class CGGRCapture {
public:
    const SGGRPosition &size() const __asm__("FUN_080d2ca4");
};

struct CGGRCaptureTarget {
    int m_0[130];
    int m_isEnabled;
    int m_524[34];
    CGGRCapture m_capture;
};

class SGGRRect {
public:
    SGGRRect(const SGGRPosition &position, const SGGRPosition &size);

private:
    int m_0[4];
};

class CGGRSurfaceTarget;

struct CGGRClearColor {
    CGGRClearColor(float red, float green, float blue, float alpha);

    unsigned m_value;
};

class CGGRSurface {
public:
    CGGRSurface(void *buffer);
    ~CGGRSurface();
    void drawImage(const SGGRPosition &size, const CGGRImage *image, const SGGRRect &target, const SGGRPosition &origin, const SGGRColor &color, int isBlended) __asm__("FUN_08d09450");
    void setSize(const SGGRPosition &size) __asm__("FUN_08d07f44");
    void prepare(const SGGRPosition &size) __asm__("FUN_08d08be4");
    void deactivate() __asm__("FUN_08d07e38");
    void beginCapture(int surface) __asm__("FUN_08d075c4");
    void capture(const SGGRPosition &size, const CGGRCapture &capture) __asm__("FUN_08d07ef4");
    void endCapture() __asm__("FUN_08d075d2");
    int draw(int, int, int, int) __asm__("FUN_08d07f90");
    void finish() __asm__("FUN_08d09418");
    int kind() const __asm__("FUN_08d0e108");
    void init() __asm__("FUN_08d0a914");
    void setClearColor(CGGRClearColor color) __asm__("FUN_08d0dde4");
    void create(CGGRSurfaceTarget *target) __asm__("FUN_08d08cd4");
    void makeCurrent(CGGRSurfaceTarget *target) __asm__("FUN_08d08be4");
    void swap(const SGGRPosition &size) __asm__("FUN_08d07f60");
    void releaseWindow(const SGGRPosition &size) __asm__("FUN_08d078dc");

private:
    int m_0[28];
};

class CGGRSemaphore {
public:
    CGGRSemaphore(int isShared, int count);
    ~CGGRSemaphore();
    int signal() __asm__("FUN_08080678");
    int wait(int timeout) __asm__("FUN_080804bc");
    int isSignaled()
    {
        if (wait(0))
            return 1;
        return 0;
    }

private:
    int m_0[8];
};

class CGGRReleasedTile {
public:
    void release() __asm__("FUN_092cf360");
};

class CGGRRendererList {
public:
    CGGRRendererList();
    ~CGGRRendererList();
    int count() const { return m_count; }
    CGGRRenderer *&operator[](int index) __asm__("FUN_092d53dc");
    void insert(int index, int count, CGGRRenderer *const *renderers) __asm__("FUN_092d7414");
    void append(CGGRRenderer *const &renderer) { insert(m_count, 1, &renderer); }

private:
    int m_count;
    int m_4[3];
};

class CGGRGraphicsDevice {
public:
    CGGRGraphicsDevice();
    ~CGGRGraphicsDevice();
};

class CGGRMutexData {
public:
    CGGRMutexData(int isRecursive, int isShared);
    ~CGGRMutexData();
    operator int *() { return m_0; }

private:
    int m_0[2];
};

class CGGRGraphicsState {
public:
    CGGRGraphicsState();
    ~CGGRGraphicsState();

private:
    int m_0[8];
};

class CGGRMapStyles {
public:
    CGGRMapStyles();
    ~CGGRMapStyles();

private:
    int m_0[4];
};

class CGGRFrameQueue {
public:
    CGGRFrameQueue();
    ~CGGRFrameQueue();

private:
    int m_0[4];
};

class CGGRSurfaceStyles {
public:
    CGGRSurfaceStyles(int maximum, int size, int alignment);
    ~CGGRSurfaceStyles();

private:
    int m_0[32];
};

class CGGRCaptureList {
public:
    CGGRCaptureList();
    ~CGGRCaptureList();

private:
    int m_0;
};

class CGGRGraphics;

class CGGRFrameListener {
public:
    virtual ~CGGRFrameListener();
    virtual void unused2();
    virtual void unused3();
    virtual void release();
};

class CGGRTextures;

class CGGRVertexStore {
public:
    CGGRVertexStore(int isBuffered);
    void prepare(CGGRTextures *textures) __asm__("FUN_092ad238");
    ~CGGRVertexStore();
    void detach(CGGRTextures *textures) __asm__("FUN_092ad3b0");

private:
    int m_0[85];
};

class CGGRMapView;

class CGGRSurfaceTarget {
public:
    CGGRSurfaceTarget();
    int isReady() const;
    void setSize(int width, int height)
    {
        m_size.m_x = width;
        m_size.m_y = height;
    }

    SGGRPosition m_size;
    CGGRMutex m_mutex;
    int m_12[2];
    int m_colorDepth;
    int m_24[31];
    int m_hasDepthBuffer;
};

struct SGGROffset {
    SGGROffset() : m_x(0), m_y(0) {}

    float m_x;
    float m_y;
};

class CGGROpenGL : public CGGRGraphicsDevice {
public:
    CGGROpenGL(int bufferWidth, int, unsigned mode, float quality, void *buffer, int hasBrunnel, int stripeSize, int stripeCount,
        CGGRSurfaceIds configurations, int margin, int bufferKind, int textureLength, int stripes, int isDrawingUnloaded, int isFloat);
    int isVisible(int level, int tile) __asm__("FUN_092d3880");
    void beginTile(CGGRTile *tile) __asm__("FUN_092d38e8");
    void addArea(const CHBList<TGeometryPoint> &points, const CGGRAreaStyle *style, unsigned priority) __asm__("FUN_092d39a8");
    void addPolyline(const CHBList<TGeometryPoint> &points, const CGGRLineStyle *style) __asm__("FUN_092d32bc");
    void addPrimitive(int type, const CGGRPolygon &polygon, unsigned color) __asm__("FUN_092d338c");
    void endTile() __asm__("FUN_092d3a50");
    void endNewTile() __asm__("FUN_092d3458");
    void switchRenderer() __asm__("FUN_092d3590");
    void unhighlight(CGGRTile *tile, int index, int color) __asm__("FUN_092d3b44");
    void highlight(CGGRTile *tile, int index, int color) __asm__("FUN_092d3c10");
    void touch(int tile, int index, const SGGRPosition &position, int mode) __asm__("FUN_092d3cdc");
    void setData(const CGGRTileData &data, SGGRMapStyles *styles) __asm__("FUN_092d3e18");
    int draw(int, int, int, int) __asm__("FUN_092d3f88");
    void drawText(int, int, int, int, int, int, int, int, int, int) __asm__("FUN_092d405c");
    void drawIcon(int, int, int, int, int) __asm__("FUN_092d409e");
    void drawImage(int, int, int, int image) __asm__("FUN_092d41a8");
    int readPixels(int width, int height, int format, void *pixels) __asm__("FUN_092d3e90");
    void start() __asm__("FUN_092d41d4");
    void drawBitmap(const CGGRImage *image, const SGGRPosition &position, int x, int y, int width, int height) __asm__("FUN_092d47ec");
    void setTransform(int, const SGGRPoint &center, const SGGRLimits &limits, float scale, float angle, int coordinateSystem) __asm__("FUN_092d4ae4");
    void setTransform(CGGRTransform &transform, float scale, const SGGRPoint &center, float angle, int coordinateSystem) __asm__("FUN_092d3038");
    void setHighlighted(int isHighlighted) __asm__("FUN_092d5410");
    void render(CGGRTile **tiles, int count, const CGGlobeCamera *camera, int mode, int isForced, SGGlobeStyles *styles)
        __asm__("FUN_092d6a64");
    unsigned tileCount() const __asm__("FUN_092d36a0");
    void capture() __asm__("FUN_092d4b74");
    int finish(int *result) __asm__("FUN_092d36bc");
    CGGRTile *tile(int index) __asm__("FUN_092d5154");
    CGGRTile *createTile(const SGGRPoint &center, const SGGRLimits &limits, float scale, float angle, int isNew, const SGGRTileInfo *info, int coordinateSystem)
        __asm__("FUN_092d5c4c");
    void buildTiles(CGGRTileList &tiles, const CGGRMapView *view, int isSynchronous) __asm__("FUN_092d4dbc");
    void setMapType(const unsigned &type) __asm__("FUN_092d2dc0");
    CGGRTextureImage *createTexture(int width, int height, int hasAlpha, const void *pixels) __asm__("FUN_092d8740");
    CGGRTile **knownTiles(CGGRTile **tiles, unsigned &count) __asm__("FUN_092d5a30");
    void drawShape(int, int, int, int, int, int, int, int, int) __asm__("FUN_092d460a");
    CGGRRenderer *renderer(int type) const __asm__("FUN_092d4300");
    void finishSurfaces() __asm__("FUN_092d4598");
    void ignore(int, const SGGRPosition &position, int value) __asm__("FUN_092d4730");
    const SGMapLineStyles &lineStyle(CGGRLineStyle *style) __asm__("FUN_092d551c");
    void setLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles) __asm__("FUN_092d5610");
    const SGGRFillStyle &areaStyle(CGGRFillStyle *style) __asm__("FUN_092d580c");
    void setAreaStyle(CGGRFillStyle *style, const SGGRFillStyle *fill) __asm__("FUN_092d58f0");
    void removeAreaStyle(CGGRFillStyle *style) __asm__("FUN_092d60e8");
    void removeLineStyle(CGGRLineStyle *style) __asm__("FUN_092d622c");
    void removeImage(CGGRImage *image) __asm__("FUN_092d72fc");
    CGGRLineStyle *createLineStyle(const SGMapLineStyles *styles) __asm__("FUN_092d8240");
    CGGRFillStyle *createAreaStyle(const SGGRFillStyle &fill) __asm__("FUN_092d8494");
    virtual ~CGGROpenGL();
    virtual void unused2();
    virtual void loadLineStyle(CGGRLineStyle *style, const SGMapLineStyles *styles);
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
    virtual void beginTransform();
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
    virtual int readPixels(int width, int height, int offset, CGGRPixelBuffer *pixels);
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
    virtual void unused51();
    virtual void unused52();
    virtual void unused53();
    virtual void unused54();
    virtual void unused55();
    virtual void unused56();
    virtual void unused57();
    virtual void unused58();
    virtual void unused59();
    virtual void unused60();
    virtual void unused61();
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
    virtual void unused72();
    virtual void unused73();
    virtual void unused74();
    virtual void drawFrame(int *result);

private:
    typedef CHBSortedList<CGGRLineStyle *, CHBCompareKeys<CGGRLineStyle *> > CLineStyles;
    typedef CHBSortedList<CGGRFillStyle *, CHBCompareKeys<CGGRFillStyle *> > CAreaStyles;
    typedef CHBSortedList<CGGRImage *, CHBCompareKeys<CGGRImage *> > CImages;

    int m_4[4];
    CGGRTextures *m_textures;
    int m_notifiesListener;
    int m_28;
    CGGRPainter m_painter;
    CGGRSurfaceTarget m_texture;
    CLineStyles m_lineStyles;
    CAreaStyles m_areaStyles;
    CGGRTile *m_tile;
    int m_tileCount;
    SGGROffset m_244;
    SGGROffset m_252;
    int m_isDrawing;
    CGGRReleasedTile *m_releasedTiles;
    CGGRTileCache m_tileCache;
    CGGRJobs m_jobs;
    CGGRSortedTileList m_tiles;
    CImages m_images;
    int m_388;
    int m_392;
    CGGRSurface m_surface;
    CGGRRendererList m_renderers;
    CGGRRenderer *m_flatRenderer;
    CGGRRenderer *m_perspectiveRenderer;
    CGGRRenderer *m_detailRenderer;
    CGGRRenderer *m_globeRenderer;
    CGGRRenderer *m_renderer;
    CGGRRenderer *m_lastRenderer;
    CGGRSurfaceTarget m_frame;
    CGGRSurfaceTarget m_window;
    CGGRTransform m_view;
    int m_type;
    CGGRMapStyles m_mapStyles;
    CGGRVertexStore *m_vertexStore;
    int m_924;
    CGGRFrameListener *m_frameOwner;
    CGGRFrameListener *m_frameListener;
    CGGRSignSource *m_signSource;
    int m_940;
    CGGRFrameQueue m_frames;
    int m_960;
    int m_964;
    CGGRSemaphore m_semaphore;
    int m_surfaceCount;
    int m_1004;
    CGGRMutexData m_mutex;
    int m_1016;
    CGGRGraphicsState m_plainState;
    CGGRGraphicsState m_texturedState;
    CGGRGraphicsState m_smoothState;
    int m_1116;
    int m_isStarted;
    CGGRFrameListener *m_plainShader;
    CGGRFrameListener *m_texturedShader;
    CGGRFrameListener *m_smoothShader;
    int m_1136;
    SGGRDirtyArea m_dirtyArea;
    int m_dirtyMargin;
    int m_1160;
    int m_1164;
    int m_1168;
    int m_hasBounds;
    CGGRSurfaceStyles m_surfaceStyles;
    int m_1304[2];
    CGGRTile **m_oldTiles;
    int m_1316;
    CGGRTileList m_newTiles;
    CGGRSurfaceIds m_captureSurfaces;
    int m_1352;
    CGGRMutexData m_captureMutex;
    CGGRCaptureTarget *m_capture;
    int m_1368;
    int m_listener;
    int m_1376;
    CGGRTileRenderer *m_tileRenderer;
    CGVertexBufferManager *m_vertexBuffers;
    CGGRVBOBackend *m_backend;
    float m_1392;
    CGGRCaptureList m_captures;
};

#endif
