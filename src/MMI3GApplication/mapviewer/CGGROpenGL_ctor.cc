/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGGROpenGLC1EiijfPviii14CGGRSurfaceIdsiiiiii=0x092d7514 _ZTV10CGGROpenGL=0x09a06f64 _Znwj=0x0807e738 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 __fpscr_values=0x09a61230 _ZN18CGGRGraphicsDeviceC2Ev=0x093368c4 _ZN17CGGRSurfaceTargetC1Ev=0x08d0678c _ZNK17CGGRSurfaceTarget7isReadyEv=0x08d067f0 _ZN13CHBSortedListIP13CGGRLineStyle14CHBCompareKeysIS1_EEC1Ei=0x092d498c _ZN13CHBSortedListIP13CGGRFillStyle14CHBCompareKeysIS1_EEC1Ei=0x092d4a08 _ZN13CHBSortedListIP9CGGRImage14CHBCompareKeysIS1_EEC1Ei=0x092d4ac0 _ZN8CGGRJobsC1EPKci=0x08c77d14 _ZN11CGGRSurfaceC1EPv=0x08d0753c _ZN13CGGRTransformC1Ev=0x08d59844 _ZN13CGGRSemaphoreC1Eii=0x08084800 _ZN13CGGRMutexDataC1Eii=0x080847d8 _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN17CGGRSurfaceStylesC1Eiii=0x093c4088 _ZN12CGGRTileListC1Ev=0x092d2da8 _ZN14CGGRSurfaceIdsC1ERKS_=0x080bbb08 _ZN15CGGRVertexStoreC1Ei=0x092ad128 _ZN11CGGRFast25DC1EP10CGGROpenGLP11CGGRSurfaceP13CGGRMapStylesP10CGGRImagesP17CGGRSurfaceTargetP17CGGRFrameListenerP14CGGRFrameQueueP14CGGRSurfaceIdsP17CGGRSurfaceStylesi=0x0930b470 _ZN12CGGRBrunnelsC1EP18CGGRBrunnelContext=0x092a6684 _ZN12CGGRTexturesC1Ev=0x092afffc _ZN13CG3DRectangleC2Ev=0x08d0b728 _ZN14CGGRFrameQueueC1Ev=0x092ecf28 _ZN13CGGRMapStylesC1Ev=0x092d2d68 _ZN13CGGRTileCacheC1EPKc=0x0931e228 _ZN14CGGRClearColorC1Effff=0x08cf9324 _ZN15CGGRCaptureListC1Ev=0x092a4910 _ZN16CGGRFixedBackendC1Ev=0x0932e36c _ZN16CGGRFloatBackendC1Ev=0x0932cfd8 _ZN16CGGRPlainBackendC1Ev=0x092efd00 _ZN16CGGRRendererListC1Ev=0x092d2d26 _ZN17CGGRBufferBackendC1EP17CGGRSurfaceStyles=0x092ee93c _ZN17CGGRGraphicsStateC1Ev=0x093c5e20 _ZN18CGGRSortedTileListC1Ei=0x092d4a44 _ZN19CGGRTexturedBackendC1Ev=0x0932a318 _ZN6CGGR2DC1EP10CGGROpenGLP13CGGRTileCacheP11CGGRSurfaceP13CGGRMapStylesiiiP10CGGRImagesP17CGGRSurfaceTargetP17CGGRFrameListenerP14CGGRFrameQueueP14CGGRSurfaceIdsP17CGGRSurfaceStylesPvf=0x093179dc _ZN6CGGR3DC1EP10CGGROpenGLP13CGGRTileCacheP11CGGRSurfaceP13CGGRMapStylesP15CGGRVertexStoreP10CGGRImagesP17CGGRSurfaceTargetSD_P17CGGRFrameListenerP14CGGRFrameQueueP14CGGRSurfaceIdsP17CGGRSurfaceStylesiii=0x092fb27c _ZN7CGGR25DC1EP10CGGROpenGLP13CGGRTileCacheP11CGGRSurfaceP13CGGRMapStylesP15CGGRVertexStoreP10CGGRImagesP17CGGRSurfaceTargetSD_P17CGGRFrameListenerP14CGGRFrameQueueP14CGGRSurfaceIdsP17CGGRSurfaceStyles=0x093124fc _ZN9CGGRGlobeC1EP10CGGROpenGLP11CGGRSurfaceP13CGGRMapStylesP10CGGRImagesP17CGGRSurfaceTargetP17CGGRFrameListenerP14CGGRFrameQueueP14CGGRSurfaceIdsP17CGGRSurfaceStyles=0x092e54f8 _ZN11CGGRPainterC1Ev=0x093c52f0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGROpenGL.h"
#include "CHBString.h"

class CGGRTextures {
public:
    CGGRTextures();
    void load() __asm__("FUN_092b1fc4");

private:
    int m_0[20];
};

class CGGRMemoryTracker {
public:
    void begin(const CHBString &owner) __asm__("FUN_08cf74ac");
    void end() __asm__("FUN_08cf67f4");
};

extern CGGRMemoryTracker memoryTracker __asm__("d_09d0b444");

class CGGRMemoryScope {
public:
    CGGRMemoryScope(const char *owner) { memoryTracker.begin(CHBString(owner)); }
    ~CGGRMemoryScope() { memoryTracker.end(); }
};

class CGGRConfiguration {
public:
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

CGGRConfiguration *openGLConfiguration() __asm__("FUN_08d0d4dc");

class CGGRImages;
class CGGRIcons;
class CGGRBrunnelContext;

extern CGGRImages images __asm__("d_09d0cb28");
extern CGGRIcons icons __asm__("d_09d0cb10");
extern CGGRIcons fonts __asm__("d_09d0cacc");
extern const char fileCGGROpenGL[] __asm__("d_09a070a0");
extern const char textRenderTask[] __asm__("d_09a076fc");
extern const char textVSyncTask[] __asm__("d_09a0770c");
extern const char textOpenGL[] __asm__("d_09a074bc");
extern const char textColorDepth[] __asm__("d_09a0771c");
extern const char text3DBuffer[] __asm__("d_09a07730");
extern const char text25DBuffer[] __asm__("d_09a07748");
extern const char text3DNaming[] __asm__("d_09a07764");

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
void prepareFrames(CGGRFrameQueue *frames, int configuration, CGGRSurface *surface) __asm__("FUN_092ee568");
void setIconConfiguration(CGGRIcons *icons, int configuration) __asm__("FUN_08d113b8");
void setFontConfiguration(CGGRIcons *fonts, int configuration) __asm__("FUN_08d0b5dc");
void setTextures(CGGRRenderer *renderer, CGGRTextures *textures) __asm__("FUN_0931b504");
void setBuffers(CGGRRenderer *renderer, CGGRCaptureList *captures) __asm__("FUN_0931bb78");

class CGGRPlainBackend : public CGGRFrameListener {
public:
    CGGRPlainBackend();
    virtual ~CGGRPlainBackend();

private:
    int m_4[4];
};

class CGGRFloatBackend : public CGGRFrameListener {
public:
    CGGRFloatBackend();
    virtual ~CGGRFloatBackend();

private:
    int m_4[36];
};

class CGGRFixedBackend : public CGGRFrameListener {
public:
    CGGRFixedBackend();
    virtual ~CGGRFixedBackend();

private:
    int m_4[36];
};

class CGGRTexturedBackend : public CGGRFrameListener {
public:
    CGGRTexturedBackend();
    virtual ~CGGRTexturedBackend();

private:
    int m_4[246];
};

class CGGRBufferBackend : public CGGRFrameListener {
public:
    CGGRBufferBackend(CGGRSurfaceStyles *buffers);
    virtual ~CGGRBufferBackend();

private:
    int m_4[22];
};

class CGGRGlobe : public CGGRRenderer {
public:
    CGGRGlobe(CGGROpenGL *factory, CGGRSurface *surface, CGGRMapStyles *styles, CGGRImages *images, CGGRSurfaceTarget *target, CGGRFrameListener *shader, CGGRFrameQueue *frames, CGGRSurfaceIds *configurations, CGGRSurfaceStyles *buffers);
    virtual ~CGGRGlobe();

private:
    int m_4[2095];
};

class CGGR3D : public CGGRRenderer {
public:
    CGGR3D(CGGROpenGL *factory, CGGRTileCache *cache, CGGRSurface *surface, CGGRMapStyles *styles, CGGRVertexStore *store, CGGRImages *images, CGGRSurfaceTarget *target, CGGRSurfaceTarget *window, CGGRFrameListener *shader, CGGRFrameQueue *frames, CGGRSurfaceIds *configurations, CGGRSurfaceStyles *buffers, int textureLength, int stripes, int isDrawingUnloaded);
    virtual ~CGGR3D();

private:
    int m_4[1283];
};

class CGGR25D : public CGGRRenderer {
public:
    CGGR25D(CGGROpenGL *factory, CGGRTileCache *cache, CGGRSurface *surface, CGGRMapStyles *styles, CGGRVertexStore *store, CGGRImages *images, CGGRSurfaceTarget *target, CGGRSurfaceTarget *window, CGGRFrameListener *shader, CGGRFrameQueue *frames, CGGRSurfaceIds *configurations, CGGRSurfaceStyles *buffers);
    virtual ~CGGR25D();

private:
    int m_4[1186];
};

class CGGRFast25D : public CGGRRenderer {
public:
    CGGRFast25D(CGGROpenGL *factory, CGGRSurface *surface, CGGRMapStyles *styles, CGGRImages *images, CGGRSurfaceTarget *target, CGGRFrameListener *shader, CGGRFrameQueue *frames, CGGRSurfaceIds *configurations, CGGRSurfaceStyles *buffers, int kind);
    virtual ~CGGRFast25D();

private:
    int m_4[1007];
};

class CGGR2D : public CGGRRenderer {
public:
    CGGR2D(CGGROpenGL *factory, CGGRTileCache *cache, CGGRSurface *surface, CGGRMapStyles *styles, int bufferWidth, int margin, int bufferKind, CGGRImages *images, CGGRSurfaceTarget *target, CGGRFrameListener *shader, CGGRFrameQueue *frames, CGGRSurfaceIds *configurations, CGGRSurfaceStyles *buffers, void *buffer, float quality);
    virtual ~CGGR2D();

private:
    int m_4[1023];
};

class CGGRBrunnels : public CGGRFrameListener {
public:
    CGGRBrunnels(CGGRBrunnelContext *context);
    virtual ~CGGRBrunnels();

private:
    int m_4[29];
};

void setBrunnels(CGGRRenderer *renderer, CGGRFrameListener *brunnels) __asm__("FUN_0931b518");

static inline int hasFlag(unsigned flags, int flag)
{
    return (flags >> flag) & 1;
}

static inline int failCheck(int line, const char *text)
{
    hbCheckFailed(line, fileCGGROpenGL, text);
    return 0;
}

CGGROpenGL::CGGROpenGL(int bufferWidth, int, unsigned mode, float quality, void *buffer, int hasBrunnel, int stripeSize, int stripeCount,
    CGGRSurfaceIds configurations, int margin, int bufferKind, int textureLength, int stripes, int isDrawingUnloaded, int isFloat)
    : m_lineStyles(0), m_areaStyles(0), m_tileCount(0), m_isDrawing(0), m_releasedTiles(0), m_tileCache(textRenderTask), m_jobs(textVSyncTask, 1),
      m_tiles(0), m_images(0), m_388(0), m_392(-1), m_surface(buffer), m_flatRenderer(0), m_perspectiveRenderer(0), m_detailRenderer(0),
      m_globeRenderer(0), m_renderer(0), m_lastRenderer(0), m_vertexStore(0), m_frameOwner(0), m_frameListener(0), m_signSource(0), m_940(0),
      m_960(1), m_semaphore(1, 0), m_surfaceCount(0), m_1004(1), m_mutex(1, 0), m_1016(0), m_1116(0), m_isStarted(0), m_plainShader(0),
      m_texturedShader(0), m_smoothShader(0), m_1136(0), m_dirtyMargin(0), m_1160(0), m_1164(0), m_1168(1), m_hasBounds(0),
      m_surfaceStyles(stripeSize, stripeCount, 0), m_captureSurfaces(configurations), m_1352(-1), m_captureMutex(1, 0), m_capture(0), m_1368(0),
      m_tileRenderer(0), m_vertexBuffers(0), m_backend(0), m_1392(0)
{
    if (!m_captureSurfaces.count()) {
        m_captureSurfaces.append(0);
        m_captureSurfaces.append(0);
        m_captureSurfaces.append(0);
        m_captureSurfaces.append(0);
    }
    if (m_captureSurfaces.count() != 4)
        hbAssertFailed(187, fileCGGROpenGL);
    prepareFrames(&m_frames, m_captureSurfaces[0], &m_surface);
    setIconConfiguration(&icons, m_captureSurfaces[0]);
    setFontConfiguration(&fonts, m_captureSurfaces[0]);
    m_tile = 0;
    m_28 = isFloat;
    m_surface.setClearColor(CGGRClearColor(0.5f, 0.5f, 0.5f, 1.0f));
    if (mode & 390)
        m_textures = new CGGRTextures();
    CGGRMemoryScope scope(textOpenGL);
    m_surface.init();
    switch (m_surface.kind()) {
    case 3:
        m_smoothShader = m_texturedShader = m_plainShader = new CGGRBufferBackend(&m_surfaceStyles);
        m_1136 = 1;
        break;
    case 4:
        if (m_28)
            m_smoothShader = m_texturedShader = m_plainShader = new CGGRFloatBackend();
        else
            m_smoothShader = m_texturedShader = m_plainShader = new CGGRPlainBackend();
        break;
    case 5:
        m_plainShader = new CGGRFixedBackend();
        m_texturedShader = new CGGRTexturedBackend();
        m_smoothShader = m_plainShader;
        break;
    default:
        m_smoothShader = m_texturedShader = m_plainShader = new CGGRPlainBackend();
        break;
    }
    m_frame.m_size = SGGRPosition(1, 1);
    m_frame.m_hasDepthBuffer = (mode & 134) != 0;
    m_surface.create(&m_frame);
    if (mode & 6) {
        m_window.setSize(512, 512);
        m_window.m_colorDepth = openGLConfiguration()->value(CHBString(textColorDepth));
        m_surface.beginCapture(m_captureSurfaces[0]);
        m_surface.create(&m_window);
        m_surface.endCapture();
    }
    m_texture.m_size = SGGRPosition(1, 1);
    m_surface.create(&m_texture);
    int isBuffered = m_surface.kind() == 3;
    m_vertexStore = new CGGRVertexStore(isBuffered);
    if (hasFlag(mode, 3)) {
        m_globeRenderer = new CGGRGlobe(this, &m_surface, &m_mapStyles, &images, &m_frame, m_smoothShader, &m_frames, &m_captureSurfaces, &m_surfaceStyles);
        m_globeRenderer->unused17();
        setTextures(m_globeRenderer, m_textures);
        m_type = 4;
        m_renderers.append((CGGRRenderer *)m_globeRenderer);
    }
    if (hasFlag(mode, 2) && (m_window.isReady() || failCheck(315, text3DBuffer))) {
        m_detailRenderer = new CGGR3D(this, &m_tileCache, &m_surface, &m_mapStyles, m_vertexStore, &images, &m_frame, &m_window, m_smoothShader, &m_frames,
            &m_captureSurfaces, &m_surfaceStyles, textureLength, stripes, isDrawingUnloaded);
        m_detailRenderer->unused17();
        setTextures(m_detailRenderer, m_textures);
        setBuffers(m_detailRenderer, &m_captures);
        m_type = 3;
        m_renderers.append((CGGRRenderer *)m_detailRenderer);
    }
    if (hasFlag(mode, 1) && (m_window.isReady() || failCheck(344, text25DBuffer))) {
        m_perspectiveRenderer = new CGGR25D(this, &m_tileCache, &m_surface, &m_mapStyles, m_vertexStore, &images, &m_frame, &m_window, m_texturedShader,
            &m_frames, &m_captureSurfaces, &m_surfaceStyles);
        m_perspectiveRenderer->unused17();
        setTextures(m_perspectiveRenderer, m_textures);
        setBuffers(m_perspectiveRenderer, &m_captures);
        m_type = 2;
        m_renderers.append(m_perspectiveRenderer);
    } else if (mode & 480) {
        int kind;
        switch (mode & 480) {
        case 64:
            kind = 1;
            break;
        case 256:
            kind = 2;
            break;
        default:
            kind = 0;
            break;
        }
        m_perspectiveRenderer = new CGGRFast25D(this, &m_surface, &m_mapStyles, &images, &m_frame, m_texturedShader, &m_frames, &m_captureSurfaces,
            &m_surfaceStyles, kind);
        m_perspectiveRenderer->unused17();
        setTextures(m_perspectiveRenderer, m_textures);
        setBuffers(m_perspectiveRenderer, &m_captures);
        m_type = 2;
        m_renderers.append(m_perspectiveRenderer);
    }
    if (hasFlag(mode, 0)) {
        m_flatRenderer = new CGGR2D(this, &m_tileCache, &m_surface, &m_mapStyles, bufferWidth, margin, bufferKind, &images, &m_frame, m_plainShader, &m_frames,
            &m_captureSurfaces, &m_surfaceStyles, buffer, quality);
        m_flatRenderer->unused17();
        setBuffers(m_flatRenderer, &m_captures);
        m_type = 1;
        m_renderers.append(m_flatRenderer);
    } else if (hasFlag(mode, 9)) {
        if (!m_detailRenderer)
            hbAssertFailed(423, fileCGGROpenGL);
        m_flatRenderer = m_detailRenderer;
        m_type = 1;
        m_flatRenderer->setMode(0);
    }
    if (m_detailRenderer) {
        if (hasBrunnel) {
            m_frameOwner = new CGGRBrunnels((CGGRBrunnelContext *)(m_detailRenderer ? (char *)m_detailRenderer + 824 : 0));
            setBrunnels(m_detailRenderer, m_frameOwner);
        }
    }
    setMapType((const unsigned &)m_type);
    m_frame.m_mutex.lock();
    m_surface.makeCurrent(&m_frame);
    if (m_textures) {
        CGGRMemoryScope namingScope(text3DNaming);
        m_surface.beginCapture(m_captureSurfaces[0]);
        m_textures->load();
        m_surface.endCapture();
        m_vertexStore->prepare(m_textures);
    }
    m_surface.deactivate();
    m_frame.m_mutex.unlock();
}
