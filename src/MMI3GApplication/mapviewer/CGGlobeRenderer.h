#ifndef CGGLOBERENDERER_H
#define CGGLOBERENDERER_H

#pragma interface

#include "CGGlobeGeometry.h"
#include "CHBList.h"
#include "CGTextureManager.h"
#include "CGSceneryTileLists.h"

class CHBMutex;
class CGGRTile;
class CGGlobeRendererBase;
class CGGlobeCamera;
class CGGRJobQueue;
class CGGRTransform;
struct SGGRPoint;
struct SGGRPosition;
struct SGRendererImage;
class CGSurfaceQnx;
class CGGlobeRendererBase;
struct SGPolygonTile;
struct SGPolygonVertex;
struct SGPolygonVector;
struct SGFacePosition;
struct SGFaceCenter;
class CGImageFactory;
class CGAGLQnx;
class CGGRImageInstanceGroup;
struct CScreenPoint;
struct CMapPerspective;
struct CScreenRect;

extern "C" int pthread_mutex_lock(CHBMutex *mutex);
extern "C" int pthread_mutex_unlock(CHBMutex *mutex);
extern "C" void *memset(void *data, int value, unsigned size);

class CGMapPainter {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void begin(CGSurfaceQnx *surface);
    virtual void setColor(float red, float green, float blue, float alpha);
    virtual void unused4();
    virtual void disable(unsigned capability);
    virtual void unused6();
    virtual void drawArrays(unsigned mode, int first, int count);
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void finish();
    virtual void loadIdentity();
    virtual void unused14();
    virtual void unused15();
    virtual void setMatrixMode(unsigned mode);
    virtual void unused17();
    virtual void loadMatrix(const float *matrix);
    virtual void multiplyMatrix(const float *matrix);
    virtual void popMatrix();
    virtual void pushMatrix();
    virtual void unused22();
    virtual void unused23();
    virtual void translate(float x, float y, float z);
    virtual void setVertexPointer(int size, unsigned type, int stride, const void *pointer);
    virtual void setViewport(int x, int y, int width, int height);
    virtual void unused27();
    virtual void unused28();
    virtual void setCamera(const CGGlobeCamera &camera);
    virtual void unused30();
    virtual void unused31();
    virtual void clear(unsigned from, unsigned to, int isGradient);
    int hasGradient() const
    {
        int flag = m_flags & 4;
        return flag != 0;
    }

    int m_4[2];
    unsigned m_flags;
    int m_hasTextures;
};

struct SGGlobePoint {
    SGGlobePoint(int x, int y) : m_x(x), m_y(y) {}
    int operator!=(const SGGlobePoint &other) const { return m_x != other.m_x || m_y != other.m_y; }
    SGGlobePoint &operator=(const SGGlobePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct SGGlobeWindow {
    SGGlobeWindow &operator=(const SGGlobeWindow &other) __asm__("FUN_080bbd40");
    const SGGlobePoint &size() const { return m_size; }

    int m_x;
    int m_y;
    SGGlobePoint m_size;
};

struct SGGlobeCorner {
    void set(long long id, int x, int y)
    {
        m_id = id;
        m_x = x;
        m_y = y;
    }

    long long m_id;
    int m_x;
    int m_y;
};

struct SGGlobeVector {
    float x() const { return m_x; }
    float y() const { return m_y; }
    SGGlobeVector() {}
    SGGlobeVector(float x, float y) : m_x(x), m_y(y) {}
    SGGlobeVector(const SGGlobeVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    SGGlobeVector &operator=(const SGGlobeVector &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    float m_x;
    float m_y;
};

struct SGGlobeExtent {
    SGGlobeExtent(float width, float height) : m_width(width), m_height(height) {}
    SGGlobeExtent(const SGGlobeExtent &other) : m_width(other.m_width), m_height(other.m_height) {}

    float m_width;
    float m_height;
};

struct SGGlobeHeightArea {
    float x() const { return m_x; }
    float y() const { return m_y; }
    float width() const { return m_width; }
    float height() const { return m_height; }
    SGGlobeVector size() const __asm__("FUN_092e3c3c");
    SGGlobeHeightArea();
    SGGlobeHeightArea(const SGGlobeVector &position, const SGGlobeExtent &size);
    SGGlobeHeightArea &operator=(const SGGlobeHeightArea &other) __asm__("FUN_092e27d0");

    float m_x;
    float m_y;
    float m_width;
    float m_height;
};

extern "C" int atomic_set(unsigned *flags, unsigned bits) __asm__("FUN_0804b36c");
extern "C" int atomic_clr(unsigned *flags, unsigned bits) __asm__("FUN_08049e6c");

struct SGGlobeTile {
    enum { Visible = 1, Pending = 2, Hidden = 4, Locked = 16, NeedsUpload = 32 };

    int isVisible() const { return m_flags & 1; }
    int isInvisible() const { return (m_flags ^ 1) & 1; }
    int isPending() const { return m_flags >> 1 & 1; }
    int isShown() const { return (m_flags >> 2 ^ 1) & 1; }
    int isLocked() const { return m_flags >> 4 & 1; }
    int needsUpload() const { return m_flags >> 5 & 1; }
    void setFlags(unsigned flags) { atomic_set(&m_flags, flags); }
    void clearFlags(unsigned flags) { atomic_clr(&m_flags, flags); }

    SGGlobePosition m_position;
    float m_16;
    unsigned m_flags;
    signed char m_state;
    signed char m_visibility;
    signed char m_26[2];
    int m_vertexCount;
    void *m_vertices;
    unsigned m_vertexOffset;
    CScreenPoint m_40;
    int m_level;
    int m_textureLevel;
    signed char m_isChanged;

    ~SGGlobeTile() {}
};

struct SGGlobePose {
    const SGGlobePoint &pixel() const __asm__("FUN_08d30c90");
    const short &heading() const { return m_heading; }
    const SGGlobePosition &center() const { return m_center; }
    const SGGlobePosition &position() const __asm__("FUN_08d30c80");
    const float &zoom() const { return m_zoom; }
    SGGlobePose &operator=(const SGGlobePose &other) __asm__("FUN_08d30b2a");

    SGGlobePosition m_center;
    int m_16[2];
    short m_heading;
    float m_zoom;
};

class CGGlobeStyleStore {
public:
    void restore() __asm__("FUN_092f12cc");

private:
    int m_0[12];
};

struct SGGlobeColorStop {
    unsigned m_color;
    float m_position;
};

struct SGGlobeGradient {
    int m_0[2];
    int m_count;
    int m_12;
    SGGlobeColorStop m_stops[1];
};

struct SGGlobeHint {
    SGGlobeHint();

    int m_tile;
    int m_index;
};

class CGGlobeListener {
public:
    virtual ~CGGlobeListener();
    virtual int heightAt(const SGGlobeVector &position, float &height, SGGlobeHint &hint) const;
};

struct SGGlobeStyle;

class CGGlobeLight {
public:
    float height() const { return m_height; }
    void place(const SGGlobeVector &position, float angle, double scale, const CGGlobeListener *listener) __asm__("FUN_092f0b24");
    void draw(float height, SGGlobeStyle *style, int frame) __asm__("FUN_092f011c");

private:
    int m_0;
    int m_count;
    float m_radius;
    int m_12;
    SGGlobeVector m_position;
    float m_height;
    float m_angle;
    double m_scale;
};

class CGMapStyleSky;
class CGMapProjection;
class CGMapPosition;

class CGSkyRenderer {
public:
    void draw(const void *style, float left, float right, float top, float scale, float heading, float angle) __asm__("FUN_092ed1c4");
    void draw(CGMapStyleSky *sky, const CGMapProjection *projection, int mode, float heightScale, float bottom, const CGMapPosition &position,
        double depthScale, float radius, float angle) __asm__("FUN_092ed864");
};

class CGGlobeProjection {
public:
    void toMap(SGGlobePosition &position) const __asm__("FUN_093359b4");
    void fromMap(SGGlobePosition &position) const __asm__("FUN_093359cc");
    float height() const __asm__("FUN_09335018");
};

class CGGlobeMutex {
public:
    void lock() __asm__("FUN_08d0f5f0");
    void unlock() __asm__("FUN_08d0f6b0");
};

struct SGGlobeDevice {
    SGGlobePoint m_size;
    CGGlobeMutex m_mutex;
};

class CGGlobeSurface {
public:
    void setBuffered(int isBuffered) { m_isBuffered = isBuffered; }
    void prepare(const SGGlobePoint &size) __asm__("FUN_08d08be4");
    void deactivate() __asm__("FUN_08d07e38");
    int createBuffer(const SGGlobePoint &size, const SGGlobePoint *share) __asm__("FUN_08d07798");
    int kind() const __asm__("FUN_08d0e108");
    void setConfiguration(int configuration) __asm__("FUN_08d075c4");
    void create(const SGGlobePoint &size) __asm__("FUN_08d08cd4");
    void resetConfiguration() __asm__("FUN_08d075d2");
    void bind(const struct SGGlobeTarget &target) __asm__("FUN_08d075e0");
    void unbind(const struct SGGlobeTarget &target) __asm__("FUN_08d0767c");
    void release(const SGGlobePoint &size) __asm__("FUN_08d078dc");

private:
    int m_0[2];
    int m_isBuffered;
};

struct SGGlobeNameState {
    void setDevice(SGGlobeDevice *device) { m_device = device; }

    int m_0[3];
    SGGlobeDevice *m_device;
};

class CGGlobeNames {
public:
    void releaseTextures(int context) __asm__("FUN_09286cb8");
    void setModes(const int *modes) __asm__("FUN_09286b90");
    void setDevice(SGGlobeDevice *device) { m_state.setDevice(device); }

    int m_0[383];
    SGGlobeNameState m_state;
    int m_1548[24];
};

struct SGGlobeLandmark {
    int m_0[4];
};

class CGGlobeLandmarks {
public:
    void place(CHBList<SGGlobeLandmark> &landmarks) __asm__("FUN_092a4390");
};

class CGGlobeNameCollection {
public:
    int setLandmarks(const CHBList<SGGlobeLandmark> &landmarks) __asm__("FUN_09284aac");

private:
    int m_0[3944];
};

class CGGlobeSigns;
struct SGGRTileInfo;

struct SGGlobeNameView {
    void startNaming(const CGGlobeRendererBase *renderer, const CGGlobeCamera &camera, SGGRTileInfo *tiles, int count, int state,
        const CGGlobeSigns &signs, int hasNewSigns, unsigned flags, unsigned zoom, const SGGlobePoint &offset, int isComplete, const double *matrix) __asm__("FUN_092a0534");
    int doNamingStep() __asm__("FUN_092a06a0");
    void finishNaming() { pthread_mutex_unlock((CHBMutex *)m_mutex); }
    void setLandmarks(const CHBList<SGGlobeLandmark> &landmarks)
    {
        pthread_mutex_lock((CHBMutex *)m_mutex);
        m_collection.setLandmarks(landmarks);
        pthread_mutex_unlock((CHBMutex *)m_mutex);
    }
    void setContext(int context)
    {
        pthread_mutex_lock((CHBMutex *)m_mutex);
        m_names.releaseTextures(context);
        pthread_mutex_unlock((CHBMutex *)m_mutex);
    }
    void setDevice(SGGlobeDevice *device)
    {
        pthread_mutex_lock((CHBMutex *)m_mutex);
        m_names.setDevice(device);
        pthread_mutex_unlock((CHBMutex *)m_mutex);
    }

    void setModes(const int *modes)
    {
        pthread_mutex_lock((CHBMutex *)m_mutex);
        m_names.setModes(modes);
        pthread_mutex_unlock((CHBMutex *)m_mutex);
    }

    int m_0[4652];
    CGGlobeNameCollection m_collection;
    CGGlobeNames m_names;
    int m_mutex[1];
};

struct SGGlobeContext {
    void releaseNames()
    {
        if (m_nameView) {
            m_nameView->setContext(0);
            m_nameView->setDevice(0);
        }
    }
    void loadNames()
    {
        if (m_nameView) {
            m_nameView->setContext(1);
            m_nameView->setDevice(m_device);
        }
    }

    CGAGLQnx *graphics() const { return (CGAGLQnx *)m_surface; }
    CGSurfaceQnx *surface() const { return (CGSurfaceQnx *)m_device; }

    CGImageFactory *m_factory;
    CGGlobeSurface *m_surface;
    CHBList<SGRendererImage *> *m_images;
    int m_12;
    int priority() const { return m_priority; }

    SGGlobeDevice *m_device;
    int m_20;
    int m_priority;
    SGGlobeNameView *m_nameView;
};

struct SGGlobeTarget {
    SGGlobeTarget();

    SGGlobePoint m_size;
    CGGlobeMutex m_mutex;
    int m_12[2];
    int m_colorDepth;
    int m_24;
    int m_bottom;
    int m_32[30];
};

class CGImage;
class CGGlobeRendererBase;

struct SGGlobeLighting {
    int m_0[12];
    int m_ambientColor;
    int m_diffuseColor;
};

typedef CHBSortedList<CGHydraTileId, CGCompareTileIds> CGSceneryTileIds;

class CGSceneryData {
public:
    int isEnabled() const __asm__("FUN_08d12a18");
    const CHBList<CScreenPoint> &layerArea(unsigned layer) const __asm__("FUN_08d187d8");
    int hasNewContainers() __asm__("FUN_08d12a28");
    int hasNewImages() __asm__("FUN_08d12a68");
    CGSceneryContainerPointer<CGSceneryContainer> takeContainer() __asm__("FUN_08d13b80");
    CGSceneryContainerPointer<CGSceneryImageContainer> takeImage() __asm__("FUN_08d13ff8");
    void collectTileIds(CGSceneryTileIds *tiles, CGSceneryTileIds *images) __asm__("FUN_08d15ef8");
    void discardSceneryTiles() __asm__("FUN_08d1ad0c");
    void discardImageTiles() __asm__("FUN_08d1a1ac");
};

struct SGGlobeScaleLevel {
    float m_scale;
    int m_level;
};

class CGGlobeScaleLevels {
public:
    CGGlobeScaleLevels(const CGGlobeScaleLevels &other);
    ~CGGlobeScaleLevels();
    int count() const { return m_count; }
    const SGGlobeScaleLevel &at(int index) const __asm__("FUN_08d37a70");

private:
    int m_count;
    int m_4[6];
};

class CG3DGLModel;
struct SGCarsorLight;

struct SGCarsorModel {
    int m_0[4];
    const SGCarsorLight *m_light;
    int m_20;
    CG3DGLModel *m_model;
};

struct SGGlobeStyle {
    CGImage *markerIcon(int marker, CScreenPoint &anchor, CGGlobeRendererBase *renderer) __asm__("FUN_0926e470");
    const SGGlobeGradient *background() __asm__("FUN_0926d8d8");
    int findPerspective(unsigned scale, CMapPerspective &perspective) const __asm__("FUN_0926e828");
    int carsorCount() __asm__("FUN_0926d930");
    CGImage *carsorIcon(unsigned index, CScreenPoint &anchor) __asm__("FUN_0926d990");
    const SGCarsorModel &carsorModel() const { return m_carsorModel; }

    int m_0[13];
    int m_kind;
    int m_56[233];
    float m_lightRatio;
    int m_992;
    int m_lightAngle;
    int m_1000;
    float m_terrainScales[2];
    int m_1012[53];
    int m_highlightSpeed;
    int m_1228[44];
    unsigned m_carsorCount;
    int m_1408[31];
    void *m_skyStyle;
    int m_1536[88];
    float m_horizonScale;
    int m_1892[38];
    SGGlobeLighting m_lighting;
    int m_2100[13];
    float m_highlightWidth;
    CGGlobeScaleLevels m_modelScales;
    int m_2184[7];
    SGCarsorModel m_carsorModel;
    int m_2240[9];
    int m_isCarsorVisible;
    int m_2280[13];
    unsigned m_smallestScale;
    unsigned m_largestScale;
    int m_2340[3];
    float m_meshScale;
    float m_heightScale;
    int m_2360[5];
    unsigned m_terrainLevels;
    int m_2384;
    float m_loadScale;
    int m_2392[3];
    unsigned m_fogAngle;
};

class CGGlobeOverlay {
public:
    void draw(CGGlobeRendererBase *renderer, CGAGLQnx *graphics, CGSurfaceQnx *surface, const CScreenRect &area) __asm__("FUN_09333208");
};

struct SGGlobeTransform {
    SGGlobeTransform &operator=(const SGGlobeTransform &other)
    {
        m_values[0][0] = other.m_values[0][0];
        m_values[0][1] = other.m_values[0][1];
        m_values[0][2] = other.m_values[0][2];
        m_values[1][0] = other.m_values[1][0];
        m_values[1][1] = other.m_values[1][1];
        m_values[1][2] = other.m_values[1][2];
        return *this;
    }
    SGGlobeTransform inverse() const __asm__("FUN_092b2498");
    SGGlobePosition operator*(const SGGlobePosition &position) const __asm__("FUN_092b2114");
    SGGlobeVector operator*(const SGGlobeVector &point) const __asm__("FUN_092e0da0");

    double m_values[2][3];
};

class CGGlobeCamera : public CGGlobeProjection {
public:
    CGGlobeCamera(const SGGlobePoint &size, float scale);
    ~CGGlobeCamera();
    const double *matrix() const __asm__("FUN_09334d38");
    const double *viewMatrix() const __asm__("FUN_09334d26");

    float angle() const __asm__("FUN_09334eea");
    double pixelSize() const __asm__("FUN_0933575c");
    using CGGlobeProjection::toMap;
    void toMap(SGGlobePosition &position, int isPerspective) const __asm__("FUN_093359e4");
    float distance() const __asm__("FUN_09334eda");
    float farPlane() const __asm__("FUN_09335018");
    float nearPlane() const __asm__("FUN_09334ec8");
    float range() const __asm__("FUN_09335c38");
    float horizontalAngle() const __asm__("FUN_093355ec");
    SGFacePosition eye() const __asm__("FUN_09335e7c");
    SGFacePosition direction() const __asm__("FUN_093358c0");
    void visibleCorners(SGPolygonVector *corners, int isFlat) const __asm__("FUN_09335f64");

    const SGGlobePose &pose() const { return m_pose; }
    const SGGlobePosition &offset() const { return m_offset; }
    const SGGlobeWindow &window() const { return m_window; }

private:
    float m_pitch;
    float m_heading;
    float m_fieldOfView;
    float m_nearPlane;
    SGGlobeTransform m_transform;
    SGGlobeTransform m_inverse;
    SGGlobePose m_pose;
    double m_pixelSize;
    SGGlobePoint m_size;
    SGGlobeWindow m_window;
    SGGlobePoint m_areaSize;
    SGGlobePoint m_areaOffset;
    SGGlobeTransform m_translation;
    float m_scale;
    SGGlobePosition m_offset;
    float m_farPlane;
    float m_distance;
    float m_height;
    float m_longitudeScale;
};

struct SGGlobeMarker {
    CScreenPoint m_position;
    int m_kind;
};

struct SGGlobeTargetMarker {
    CScreenPoint m_position;
    int m_kind;
};

template <> SGGlobeMarker &CHBList<SGGlobeMarker>::operator[](int index);
template <> SGGlobeTargetMarker &CHBList<SGGlobeTargetMarker>::operator[](int index);

struct SGGlobeViewState {
    int m_0[10049];
    int m_isRaised;
};

struct SGGlobeStyles {
    CScreenPoint carPosition() const { return CScreenPoint((int)m_position.x(), (int)m_position.y()); }
    void toView(SGGlobePosition &position) const __asm__("FUN_09335c20");
    int isStyleChanged() const __asm__("FUN_09312c6c");
    unsigned changes() const __asm__("FUN_09336de2");
    void setPois(int pois) __asm__("FUN_09336daa");
    int isZooming() const { return m_mode & 6 || m_mode >> 4 & 1; }
    int isSteady() const { return !(m_mode & 6) && !(m_mode >> 4 & 1); }

    CGGlobeCamera m_camera;
    int m_276[8];
    int m_mapStyle;
    SGGlobePosition m_position;
    int m_328[4];
    short m_direction;
    int m_348[11];
    CGSceneryData *m_scenery;
    int m_396;
    int m_viewKind;
    int m_hasCarsor;
    int m_408;
    CGGlobeRendererBase *m_renderer;
    CGGlobeOverlay *m_overlay;
    SGGlobeStyle *m_style;
    int m_424[3];
    CHBList<SGGlobeMarker> m_markers;
    CHBList<SGGlobeTargetMarker> m_targets;
    int m_484[9];
    int m_520;
    const SGGlobeViewState *m_viewState;
    int m_528;
    unsigned m_mode;
    int m_536[2];
    int m_isLightVisible;
    SGGlobePosition m_lightPosition;
    CScreenPoint m_carsorPosition;
    int m_isCarsorFixed;
};

struct SGVisibleCorner {
    SGVisibleCorner();
    SGVisibleCorner(const CScreenPoint &position, const float &scale);
    ~SGVisibleCorner();

    CScreenPoint m_position;
    float m_scale;
};

class CGGlobeTunnels {
public:
    int findHeight(float &height, float x, float y, float direction, float scale) const __asm__("FUN_092a6cf4");

    int m_0[26];
    float m_largestScale;
};

struct SGGlobeLayers;

struct SGLightVector {
    SGLightVector() { memset(m_values, 0, sizeof m_values); }
    explicit SGLightVector(float value)
    {
        for (int i = 0; i < 4; i++)
            m_values[i] = value;
    }
    SGLightVector &operator=(const SGLightVector &other)
    {
        (*this)[0] = other[0];
        (*this)[1] = other[1];
        (*this)[2] = other[2];
        (*this)[3] = other[3];
        return *this;
    }
    float &operator[](int index) { return m_values[index]; }
    const float &operator[](int index) const { return m_values[index]; }

    float m_values[4];
};

struct SGGlobeLight {
    SGGlobeLight(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct SGRendererTile;

class CGGlobeModels {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void setLighting(const SGGlobeLighting &lighting);
    virtual void update(const CHBList<CGSceneryContainerPointer<CGSceneryContainer> > &containers,
                        const CHBList<CGSceneryContainerPointer<CGSceneryImageContainer> > &images, const CGSceneryTileIds &tiles,
                        const CGSceneryTileIds &imageTiles);
    virtual void unused4();
    virtual int isUpdating();
    virtual void setTiles(const CHBList<SGRendererTile> &tiles);
    virtual void draw(const SGGlobeLayers &layers, const SGGlobeLight &light, const CScreenPoint &offset, float scale,
                      CGGlobeListener *listener);
    virtual void unused8();
    virtual void finish();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual int hasTiles();
    virtual int hasImageTiles();
};

class CGGlobeLoader {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual int hasPendingTiles();
    virtual int hasMissingTiles();
};

class CGTexturedFace;
struct SGTextureSize;

class CGGlobeRendererBase {
public:
    CGGlobeRendererBase(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device, CGSurfaceQnx *painter,
        CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner);
    virtual ~CGGlobeRendererBase();
    virtual void unused2();
    virtual void convertFromMap(CScreenPoint &point) const;
    virtual void unused4();
    virtual void unused5();
    virtual void convertFromScreen(CScreenPoint &point) const;
    virtual void unused7();
    virtual void convertToScreen(CScreenPoint &point) const;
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
    virtual void addGroup(CGGRImageInstanceGroup *group);
    virtual void unused27();
    virtual void unused28();
    virtual void unused29();
    virtual void drawImage(CGImage *image, const CScreenPoint &position, int color, int width, int height, int isBlended);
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
    virtual void renderTemporaryIcons(SGGlobeStyles *styles);
    virtual void draw3DCarsor(SGGlobeStyles *styles, int isOffscreen, float x, float y);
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
    virtual void begin3DCarsor(SGGlobeStyle *style);
    virtual void end3DCarsor();
    virtual int allocateTexture(const SGTextureSize &size, SGMapStyleTexture &texture);
    virtual CScreenRect viewArea() const;
    virtual void renderGroup(CGGRImageInstanceGroup *group, const CScreenRect &area);
    void clipPolygon(SGPolygonVertex *&polygon, const SGPolygonTile *tile) const __asm__("FUN_0931d0e8");
    int isCovered(const SGPolygonVertex *polygon, const SGPolygonTile *const *tiles, unsigned count) const __asm__("FUN_0931d274");
    void drawTile(CGGRTile *tile, int context) __asm__("FUN_0931b5a4");
    void touchTile(CGGRTile *tile, int index, const SGGRPosition &position, int vector, int mode) __asm__("FUN_0931ba9c");
    void addImage(SGRendererImage *image) __asm__("FUN_0931d34c");
    void updateScenery(CGGRJobQueue *queue) __asm__("FUN_0931d3c8");
    int takeSigns(CGGlobeSigns &signs) __asm__("FUN_0931b4b0");
    void checkTiles() __asm__("FUN_0931d384");
    void drawTemporaryIcons(SGGlobeStyles *styles) __asm__("FUN_0931c348");
    void drawCarsor(SGGlobeStyles *styles) __asm__("FUN_0931bca4");
    void transformCorners(SGGRPoint *corners, const CScreenRect &area, const CGGRTransform &transform) const __asm__("FUN_0931b808");
    void invertCorners(SGGRPoint *corners, const CGGRTransform &transform, float left, float top, float right, float bottom) const
        __asm__("FUN_0931cda8");
    void mapCorners(CScreenPoint *corners) const __asm__("FUN_0931b3e2");
    void drawStyle(CGSurfaceQnx *surface, const CScreenRect &area) __asm__("FUN_0931be30");
    float polygonArea(const SGPolygonVertex *polygon) const __asm__("FUN_0931cd08");

protected:
    int m_4[4];
    SGGlobeStyle *m_style;
    CGGlobeLoader *m_loader;
    int m_28[104];
    SGGlobeContext m_context;
    int m_mapStyle;
    int m_480[23];
    CGTextureManager *m_textures;
    CGGlobeTunnels *m_tunnels;
    int m_redrawDelay;
    short m_heading;
    CGGlobeModels *m_models;
    int m_592;
    int m_hasTint;
    int m_highlightX;
    int m_highlightY;
    int m_highlightTargetX;
    int m_highlightTargetY;
    int m_highlightInnerSize;
    int m_highlightOuterSize;
    float m_tintRed;
    float m_tintGreen;
    float m_tintBlue;
    float m_tintStrength;
    int m_carsorImage;
    SGMapStyleTexture m_texture;
    CGTexturedFace *m_carsorFace;
    int m_660[13];
    SGGlobeStyles *m_styles;
    CGGlobeLight m_light;
    CGMapPainter *m_painter;
    CGSkyRenderer *m_sky;
    CGGlobeStyleStore m_store;
    const CHBList<int> *m_configurations;
    int m_816;
    CGGlobeLandmarks *m_landmarks;
};

class CGGlobeSurfaces {
public:
    CGGlobeSurfaces();
    ~CGGlobeSurfaces();

private:
    int m_0[630];
};

class CGGlobeIds {
public:
    CGGlobeIds();
    void resize(int count, const int &id) __asm__("FUN_0814b1e0");
    unsigned &operator[](int index) __asm__("FUN_0806baf8");
    ~CGGlobeIds();

private:
    int m_0[4];
};

class CGGlobeVertexList {
public:
    CGGlobeVertexList();
    ~CGGlobeVertexList();
    void resize(int count, const float &value) __asm__("FUN_0855f058");
    float &operator[](int index) __asm__("FUN_081139e0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CGGlobeTileList {
public:
    CGGlobeTileList();
    CGGlobeTileList(int capacity);
    ~CGGlobeTileList();
    int count() const { return m_count; }
    CGGRTile *&operator[](int index) __asm__("FUN_092d4900");
    void clear() { resize(0, 0); }
    void append(CGGRTile *const &tile) { insert(m_count, 1, &tile); }

private:
    void resize(int count, CGGRTile *const &tile) __asm__("FUN_09317cd0");
    void insert(int index, int count, CGGRTile *const *tiles) __asm__("FUN_092d51e0");

    int m_count;
    int m_4[3];
};

struct SGGlobePixelOffset {
    SGGlobePixelOffset(int x, int y) : m_x(x), m_y(y) {}
    ~SGGlobePixelOffset() {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct SGGlobePixelRect {
    SGGlobePixelRect();
    SGGlobePixelRect(const SGGlobePixelOffset &position, const SGGlobePixelOffset &size);
    SGGlobePixelRect(const SGGlobePixelRect &other);
    SGGlobePixelRect &operator=(const SGGlobePixelRect &other) __asm__("FUN_080bbd40");
    SGGlobePixelRect operator|(const SGGlobePixelRect &other) const __asm__("FUN_08d526e0");
    int operator!=(const SGGlobePixelRect &other) const __asm__("FUN_080bc200");
    void normalize() __asm__("FUN_080bc260");
    SGGlobePixelRect &moveBack(const SGGlobePixelOffset &offset) __asm__("FUN_08d563fc");
    int right() const { return m_position.x() + m_size.x(); }
    int bottom() const { return m_position.y() + m_size.y(); }
    void setPosition(const SGGlobePixelOffset &position)
    {
        m_position.m_x = position.x();
        m_position.m_y = position.y();
    }
    void setPosition(int x, int y)
    {
        m_position.m_x = x;
        m_position.m_y = y;
    }
    void setWidth(int width)
    {
        m_size.m_x = width;
        normalize();
    }
    void setHeight(int height)
    {
        m_size.m_y = height;
        normalize();
    }
    int width() const { return m_size.x(); }
    int height() const { return m_size.y(); }

    SGGlobePixelOffset m_position;
    SGGlobePixelOffset m_size;
};

class CGGlobeBufferedRect : public SGGlobePixelRect {
public:
    CGGlobeBufferedRect();
    ~CGGlobeBufferedRect();
    CGGlobeBufferedRect &operator=(const SGGlobePixelRect &other)
    {
        SGGlobePixelRect::operator=(other);
        return *this;
    }
};

struct SGFacePosition;

struct SG25DMatrix {
    SG25DMatrix();
    SG25DMatrix(const SG25DMatrix &other);
    SG25DMatrix &operator=(const SG25DMatrix &other) __asm__("FUN_093c63da");
    SG25DMatrix operator*(const SG25DMatrix &other) const __asm__("FUN_093c6660");
    SGFacePosition operator*(const SGFacePosition &position) const __asm__("FUN_093c69d4");
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    void setTranslation(const SGFacePosition &offset) __asm__("FUN_093c6734");
    void setFrustum(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_093c67ac");
    float at(int index) const { return m_values[index]; }
    operator const float *() const { return m_values; }

    float m_values[16];
};

struct SG25DPoint {
    SG25DPoint() : m_x(0), m_y(0) {}
    SG25DPoint(float x, float y) : m_x(x), m_y(y) {}
    SG25DPoint(const SG25DPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    SG25DPoint &operator=(const SG25DPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

struct SG25DCorner : SG25DPoint {
    SG25DCorner() {}
    ~SG25DCorner() {}
    using SG25DPoint::operator=;
};

struct SGGlobeLayer {
    ~SGGlobeLayer() {}

    int m_0[9];
};

struct SGGlobeLayers {
    SGGlobeLayers();
    ~SGGlobeLayers() {}

    SGGlobeLayer m_layers[6];
};

struct CGGlobeBuffer {
    CGGlobeBuffer(unsigned size);
    ~CGGlobeBuffer() { operator delete(m_data); }
    unsigned size() const { return m_data ? *m_data : 0; }
    void *data() const { return m_data ? m_data + 1 : 0; }
    void swap(CGGlobeBuffer &other)
    {
        unsigned *data = other.m_data;
        other.m_data = m_data;
        m_data = data;
    }

    unsigned *m_data;
};

struct SGGlobeRectState {
    SGGlobeRectState();

    int m_changes;
    int m_isChanged;
    int m_isTileChanged;
    int m_12;
    CGGlobeBufferedRect m_rect;
};

struct SGGlobeHeightKey {
    float m_scale;
    short m_tileIndex;
    signed char m_tileState;
    signed char m_level;
};

class CGGlobeRenderer : public CGGlobeRendererBase, public CGGlobeListener {
public:
    CGGlobeRenderer(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device, CGSurfaceQnx *painter,
        CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner);
    virtual ~CGGlobeRenderer();
    virtual void unused80();
    virtual int scroll(const SGGlobeVector &distance);
    virtual void scroll(const SGGlobePoint &distance, float &height) __asm__("FUN_092e14a0");

    void resetTile(SGGlobeTile &tile) const __asm__("FUN_092e0e64");
    int wrap(int value, int count) const __asm__("FUN_092e0ef0") __attribute__((const));
    void stepSpiral(int &x, int &y, int &stepX, int &stepY, int &remaining, int &length) const __asm__("FUN_092e0f24");
    void setVisible(const SGGlobePosition &topLeft, const SGGlobePosition &bottomRight, int isVisible) __asm__("FUN_092e0a94");
    void setVisible(const SGGlobeWindow &window) __asm__("FUN_092e0bb8");
    int heightAt(float &height, SGGlobeVector position, const SGGlobeTile &tile) const __asm__("FUN_092e1524");
    int heightAt(float &height, SGGlobeVector position) const __asm__("FUN_092e1894");
    int updateHeight(const SGGlobeVector &position, float &height, SGGlobeHeightKey &key) const __asm__("FUN_092e1944");
    int levelFor(double scale) const __asm__("FUN_092e0c14");
    float tilt(const CGGlobeProjection *projection) const __asm__("FUN_092e0f74");
    void updateTextureLevels(const CGGlobeCamera &camera, double scale) __asm__("FUN_092e0fa0");
    void beginProjection(float distance, float left, float right, float bottom, float top, float near, float far) __asm__("FUN_092e1a6c");
    void cellAt(int &x, int &y, const SGGlobeVector &position, int level) const __asm__("FUN_092e091c");
    void toMap(SGGlobePoint &point) const __asm__("FUN_092e1fd8");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_092e204c");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_092e20c0");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_092e2168");
    void updateBufferedRect(const SGGlobeHeightArea &area) __asm__("FUN_092e40dc");
    void setLight() __asm__("FUN_092e1c38");
    void updateVisibleArea(float distance, float bottom, float top, float near, float far, float height) __asm__("FUN_092e3c98");
    float switchRenderToScreen() __asm__("FUN_092e3efc");
    int triangulate(SGGlobeTile *tile) __asm__("FUN_092e2b1c");
    void doTriangulation(float scale, const CHBList<SGGlobeTile *> &tiles, int isForced) __asm__("FUN_092e775c");
    void bindBuffer();
    void unbindBuffer();
    void upload(SGGlobeTile *tile);
    void drawModels() __asm__("FUN_092e38ec");
    void clear() __asm__("FUN_092e1ed8");
    void finishRender() __asm__("FUN_092e79d8");
    int renderTiles(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera *const camera, int unknown, int isRedrawForced, SGGlobeStyles *styles) __asm__("FUN_092eadf8");
    int renderStripes(const CHBList<CGGRTile *> &tiles, const CHBList<CScreenPoint> &cells, float scale, int &changes, signed char kind, int pass, signed char &remaining) __asm__("FUN_092e9588");
    void drawTexturedFaces(const SGFaceCenter &center, float radius) __asm__("FUN_092e425c");
    void doNaming(CGGRTile *const *tiles, int count, const SGGlobePoint &offset) __asm__("FUN_092e49f0");
    void setView(const SGGlobeHeightArea &area, unsigned count, CGGRTile *const *tiles, const CGGlobeCamera &camera, int changes) __asm__("FUN_092e5074");
    void prepareSurface() __asm__("FUN_092e07e4");
    void createTiles() __asm__("FUN_092e3180");
    void visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera) const __asm__("FUN_092e6edc");
    void wakeup() __asm__("FUN_092e3614");
    void createTextures() __asm__("FUN_092e2564");
    void releaseTextures() __asm__("FUN_092e28c4");
    void deleteTextures() __asm__("FUN_092e2804");
    static void corners(SGGlobeCorner *corners, unsigned quadrant, unsigned size) __asm__("FUN_092e03ec");

private:
    enum { TileCount = 64 };

    CGGlobeSurfaces m_surfaces;
    CGGlobeIds m_ids;
    CScreenRect m_visibleRect;
    int m_3380;
    int m_viewHeight;
    int m_textureLength;
    int m_3392;
    SGGlobeTile m_tiles[TileCount];
    int m_7236;
    float m_7240;
    float m_7244;
    CGGlobeCamera *m_projection;
    CGGlobeCamera m_camera;
    double m_tileWidth;
    double m_tileHeight;
    int m_7544;
    float m_7548;
    CGGlobeVertexList m_vertexData;
    int m_vertexCount;
    SGGlobeHeightArea m_heightArea;
    SGGlobePosition m_7588;
    CGGlobeTileList m_visibleTiles;
    float m_7620;
    float m_scale;
    int m_7628;
    float m_7632;
    float m_7636;
    float m_7640;
    float m_heightScale;
    float m_7648;
    int m_level;
    float m_7656;
    unsigned m_shadowTexture;
    void *m_vertices;
    SGGlobeRectState m_rectState;
    int m_tileCount;
    int m_7704;
    float m_lightX;
    float m_lightY;
    float m_lightZ;
    float m_lightW;
    int m_hasBuffer;
    int m_verticesPerTile;
    unsigned m_buffer;
    int m_isTriangulated;
    int m_fogMode;
    int m_hasBufferObjects;
    float m_7748;
    float m_7752;
    SGGlobeTarget m_target;
    int m_isFlat;
    int m_hasLevels;
    int m_firstLevel;
    int m_lastLevel;
    unsigned long long m_deadline;
    unsigned m_7932;
    SGGlobeLayers m_layers;
    int m_8152[16];
    SGGlobeTarget m_capture;
    int m_isCaptured;
    unsigned m_captureTexture;
    CGGlobeBuffer m_namingTiles;
    int m_isQuickDraw;
};

#endif
