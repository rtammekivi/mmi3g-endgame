#ifndef CGMAPJVRENDERER_H
#define CGMAPJVRENDERER_H

#pragma interface

#include "CGLineStipple.h"
#include "CGMapJVRendererBase.h"
#include "CHBTimer.h"
#include "CHBTimerListener.h"

class CGMapJVRenderer;

struct CScreenPoint {
    CScreenPoint() {}
    CScreenPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CScreenPoint() {}
    CScreenPoint(const CScreenPoint &other) : m_x(other.m_x), m_y(other.m_y) {}

    CScreenPoint &operator=(const CScreenPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    CScreenPoint &operator+=(const CScreenPoint &other)
    {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }
    CScreenPoint &operator-=(const CScreenPoint &other)
    {
        m_x -= other.m_x;
        m_y -= other.m_y;
        return *this;
    }
    CScreenPoint operator-(const CScreenPoint &other) const { return CScreenPoint(m_x - other.m_x, m_y - other.m_y); }
    CScreenPoint operator+(const CScreenPoint &other) const { return CScreenPoint(m_x + other.m_x, m_y + other.m_y); }
    bool operator==(const CScreenPoint &other) const { return m_x == other.m_x && m_y == other.m_y; }
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct CScreenSize {
    CScreenSize() {}
    CScreenSize(int width, int height) : m_width(width), m_height(height) {}
    CScreenSize(const CScreenSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    CScreenSize &operator=(const CScreenSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }
    bool operator==(const CScreenSize &other) const { return m_width == other.m_width && m_height == other.m_height; }
    void normalize(int &width, int &height)
    {
        if (m_width < 0) {
            m_width = -m_width;
            width = m_width;
        }
        if (m_height < 0) {
            m_height = -m_height;
            height = m_height;
        }
    }
    int isEmpty() const { return m_width == 0 || m_height == 0; }
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct CScreenRect {
    CScreenRect();
    void set(const CScreenPoint &position, const CScreenSize &size) __asm__("FUN_080bc2a0");
    CScreenRect(const CScreenPoint &position, const CScreenSize &size);
    CScreenRect(const CScreenRect &other);
    CScreenRect operator&(const CScreenRect &other) const __asm__("FUN_08cfd3e4");
    CScreenRect &operator=(const CScreenRect &other) __asm__("FUN_080bbd40");
    bool operator!=(const CScreenRect &other) const __asm__("FUN_080bc200");
    CScreenRect &normalize() __asm__("FUN_080bc260");
    CScreenRect &operator|=(const CScreenRect &other) __asm__("FUN_08cf9dd0");
    const CScreenPoint &position() const { return m_position; }
    const CScreenSize &size() const { return m_size; }
    int isEmpty() const { return m_size.isEmpty(); }
    void setPosition(const CScreenPoint &position)
    {
        m_position.m_x = position.m_x;
        m_position.m_y = position.m_y;
    }

    void setWidth(int width)
    {
        m_size.m_width = width;
        normalize();
    }
    void setHeight(int height)
    {
        m_size.m_height = height;
        normalize();
    }

    CScreenPoint m_position;
    CScreenSize m_size;
};

class CGMapWindowId {
public:
    int isValid() const __asm__("FUN_080d2bde");

    int m_id;
};

class CGMapSurface {
public:
    int isValid() const __asm__("FUN_080d2eac");
    CScreenRect &operator|=(const CScreenRect &other) __asm__("FUN_08cf9dd0");
    const CScreenSize &size() const __asm__("FUN_080d2cb6");
};

class CGMapWindowManagerProxy {
public:
    void setVisible(const CGMapWindowId &window) __asm__("FUN_080d1b8c");
    int requestUpdate(void *client, const CGMapWindowId &window) __asm__("FUN_080d1b34");
    void setViewport(const CGMapWindowId &window, const CScreenRect &viewport) __asm__("FUN_080d1ae4");
    void destroyWindow(const CGMapWindowId &window) __asm__("FUN_080d1aac");
};

class CGMapWindowListener {
public:
    void notify(int finished) __asm__("FUN_08d21be8");
};

class CGMapFrameListener {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void frameFinished() = 0;
};

struct CGSignPostText;

class CGManeuverAppearance {
public:
    CGManeuverAppearance();
    ~CGManeuverAppearance();
    CGManeuverAppearance &operator=(const CGManeuverAppearance &other) __asm__("FUN_08341458");
    int count() const __asm__("FUN_08340e40");
    CGManeuverAppearance &append(const CGSignPostText &text) __asm__("FUN_08341788");

    int m_0[5];
    unsigned short m_maneuver;
};

int operator==(const CGManeuverAppearance &first, const CGManeuverAppearance &second) __asm__("FUN_08341394");

struct CGMapJVViewport {
    CScreenRect m_rect;
    CScreenRect m_area;
    const char *m_image;
    CScreenPoint m_imagePosition;
    int m_hasBackground;
    int m_30[2];
    unsigned m_state;
    unsigned m_stateMask;
};

struct CGMapJVClearArea {
    CScreenRect m_rect;
    int m_alpha;
};

struct CGMapJVOverlay {
    CGMapJVOverlay()
        : m_configuration(0), m_color(0), m_isColorSet(0), m_fontSize(0), m_image(0), m_imagePosition(0, 0), m_2c(0),
          m_30(0), m_34(0, 0), m_3c(0), m_40(0), m_44(0)
    {
    }

    CScreenRect m_rect;
    int m_configuration;
    int m_color;
    int m_isColorSet;
    int m_fontSize;
    const char *m_image;
    CScreenPoint m_imagePosition;
    int m_2c;
    int m_30;
    CScreenPoint m_34;
    int m_3c;
    int m_40;
    int m_44;
};

struct CGMapJVLabelStyle {
    int m_0[3];
    CScreenPoint m_offset;
    CScreenSize m_size;
    int m_configuration;
    int m_color;
};

class CGColor {
public:
    CGColor(int color);
    CGColor(float red, float green, float blue, float alpha);

private:
    unsigned m_value;
};

class CGMapFont;

class CGImage {
public:
    int width() const __asm__("FUN_08d0f238");
    int height() const __asm__("FUN_08d0f248");
};

struct CGMapJVOverlayImage {
    const char *m_name;
    CScreenPoint m_position;
};

struct CGMapJVArrowColors {
    CGMapJVArrowColors();

    float m_width;
    float m_length;
    CGLineColor m_colors[5];
    float m_borderWidth;
};

class CGMapStyleKey {
public:
    CGMapStyleKey(int parts);
    ~CGMapStyleKey();
    void set(const char *name, int part) __asm__("FUN_08d1c220");

private:
    int m_0[3];
};

class CGMapStyleTable;

struct CGMapJVArrowStyle {
    CGMapJVArrowStyle() : m_isDefault(1) {}
    void load(const CGMapStyleKey &key, const CGMapStyleTable *table) __asm__("FUN_080c0220");

    int m_isDefault;
    CGMapJVArrowColors m_colors;
    float m_arrowWidth;
    float m_arrowLength;
};

class CGMapStyleImages;

class CGMapStylePath {
private:
    int m_0[2];
};

struct CGMapJVTransformation;

struct CGMapStyleProvider {
    int m_0;
    CGMapStylePath m_path;
    CGMapStyleImages *m_images;
};

struct CGMapTurnToSymbol {
    int m_type;
    CScreenPoint m_offset;
    int m_spacing;
    unsigned m_flags;
};

struct CGMapJVManeuverStyle {
    int isShown() const { return m_isShown; }

    int m_0[5];
    int m_isShown;
    int m_18[5];
    const CGMapTurnToSymbol *m_symbols;
    unsigned m_symbolAmount;
    int m_34[3];
};

struct CGMapJVConfigurationRange {
    unsigned m_minimumManeuver;
    unsigned m_maximumManeuver;
    unsigned m_minimumFrom;
    unsigned m_maximumFrom;
    unsigned m_minimumState;
    unsigned m_maximumState;
    unsigned m_minimumDistance;
    unsigned m_maximumDistance;
    unsigned m_index;
};

const CGImage *loadStyleImage(CGMapStyleImages *const *images, const char *name, void *context,
                           const CGMapStylePath *path) __asm__("FUN_08d2012c");

class CGMapStyleDB {
public:
    CGMapStyleDB(CGMapStyleProvider *provider, const char *name);
    virtual const CGMapFont *textFont(unsigned char configuration) const;
    unsigned selectConfiguration() __asm__("FUN_08d55370");
    const CGMapFont *font(unsigned char configuration) const __asm__("FUN_08d55468");
    const CGMapJVLabelStyle *getSign(const CHBString &text, const CGImage **image, int character, const char *name, void *context,
                                     unsigned &flags) const __asm__("FUN_08d55570");

    CGMapStyleProvider *m_provider;
    int m_8[2];
    CGMapStyleKey m_key;
    const CGMapJVOverlay *m_titleOverlay;
    const CGMapJVOverlay *m_distanceOverlay;
    int m_24[2];
    const CGMapJVOverlay *m_overlays;
    const int *m_overlayOrder;
    unsigned m_overlayAmount;
    const CGMapJVOverlayImage *m_turnToImage;
    int m_3c[16];
    CGMapJVManeuverStyle m_maneuver;
    int m_bc[3];
    const CGMapJVOverlayImage *m_image;
    unsigned m_imageAmount;
    int m_d0;
    int m_hasConfigurations;
    unsigned char m_configuration;
    int m_isConfigurationSet;
    int m_e0[2];
};

struct CGMapJVTunnelStyle {
    int m_color;
    int m_shadeColor;
    unsigned m_height;
    int m_c;
};

class CGMapSymbolicJVStyleDB : public CGMapStyleDB {
public:
    CGMapSymbolicJVStyleDB(CGMapStyleProvider *provider, const char *name, int client);
    ~CGMapSymbolicJVStyleDB();
    int update(unsigned state) __asm__("FUN_080bfd70");
    const CGImage *loadOverlayImage(CScreenPoint *position, void *context, unsigned index = 0) const
    {
        const CGImage *image = 0;
        if (m_image && index < m_imageAmount) {
            image = loadStyleImage(&m_provider->m_images, m_image[index].m_name, context,
                                   &m_provider->m_path);
            *position = m_image[index].m_position;
        }
        return image;
    }
    const CGImage *loadImage(CScreenPoint *position, void *context) const __asm__("FUN_080bf6ec");
    void getViewport(CScreenRect *viewport) const
    {
        if (m_viewports)
            *viewport = m_viewports[m_viewport].m_rect;
    }
    const CGMapJVOverlay *overlay(unsigned amount = 1) const
    {
        if (!m_overlays)
            return 0;
        if (!m_overlayOrder)
            return m_overlays;
        if (amount > m_overlayAmount)
            amount = m_overlayAmount;
        return &m_overlays[m_overlayOrder[amount - 1]];
    }
    int setConfiguration(unsigned char configuration)
    {
        m_isConfigurationSet = 1;
        if (m_configuration == configuration)
            return 0;
        m_configuration = configuration;
        if (configuration < m_viewportAmount)
            m_viewport = configuration;
        return 1;
    }
    const CGMapJVOverlay *titleOverlay() const { return m_titleOverlay; }
    const CGMapJVOverlay *distanceOverlay() const { return m_distanceOverlay; }
    const CGImage *loadNamedImage(const char *name, void *context) const __asm__("FUN_080bf7c4");
    int showsManeuver() const { return m_maneuver.isShown(); }
    unsigned short animationInterval() const { return m_animationInterval; }
    float laneWidth() const { return m_laneWidth; }
    float borderWidth() const { return m_isBorderWide ? m_wideBorderWidth : m_borderWidth; }
    const CGLineColor &lineColor() const { return m_lineColor; }
    const CGLineColor &stippleColor() const { return m_stippleColor; }
    float stippleWidth() const { return m_stippleWidth; }
    float exitDistance() const { return m_1d4; }
    void getTunnelColor(CGLineColor *color) const __asm__("FUN_080bf7e4");
    void getTunnelShadeColor(CGLineColor *color) const __asm__("FUN_080bf81c");
    float tunnelHeight() const
    {
        if (m_tunnels && m_tunnels[m_viewport].m_height)
            return static_cast<double>(m_tunnels[m_viewport].m_height >> 16);
        return 0.0f;
    }
    int tunnelTexture() const { return m_tunnelTexture; }
    int hasTunnels() const { return m_tunnels != 0; }
    int hasRanges() const { return m_rangeAmount > 1; }
    unsigned rangeAmount() const { return m_rangeAmount; }
    int hasBackground() const { return m_viewports && m_viewports[m_viewport].m_hasBackground; }
    void getDrawingArea(CScreenRect *area) const
    {
        if (m_viewports)
            *area = m_viewports[m_viewport].m_area;
    }
    void loadBackground() const __asm__("FUN_080bf614");
    void loadTunnelTexture(unsigned texture) const __asm__("FUN_080bf678");
    const CGMapJVClearArea *clearAreas(unsigned *amount) const __asm__("FUN_08d5544c");
    const CGLineColor *backgroundColor() const { return reinterpret_cast<const CGLineColor *>(m_backgroundColor); }
    int hasTitle() const { return m_titleOverlay || m_viewports; }
    unsigned imageAmount() const { return m_imageAmount; }
    const void *material() const { return &m_arrow.m_colors; }
    void setBorderWide(int isWide) { m_isBorderWide = isWide; }
    unsigned short configurationIndex(unsigned from, unsigned maneuver, unsigned state, unsigned short distance) const
        __asm__("FUN_080bf088");
    void getTransformation(CGMapJVTransformation *transformation, unsigned short index, unsigned type, int mode) const
        __asm__("FUN_080bf12c");
    int animation() const { return m_animation; }
    unsigned short animationTime() const { return m_animationTime; }
    int setNight(int flags, int mask) __asm__("FUN_080bfe68");
    void updateCache() __asm__("FUN_080bf854");

    int m_client;
    unsigned short m_ec;
    int m_isNight;
    const CGMapJVViewport *m_viewports;
    unsigned m_viewportAmount;
    unsigned m_viewport;
    CScreenRect m_screen;
    CGMapJVArrowStyle m_arrow;
    int m_178;
    int m_17c;
    int m_180;
    int m_184;
    unsigned short m_188;
    unsigned short m_18a;
    const CGMapJVConfigurationRange *m_ranges;
    unsigned m_rangeAmount;
    CGLineColor m_lineColor;
    CGLineColor m_stippleColor;
    float m_backgroundColor[4];
    float m_stippleWidth;
    float m_laneWidth;
    float m_borderWidth;
    float m_wideBorderWidth;
    float m_1d4;
    int m_isBorderWide;
    int m_animation;
    unsigned short m_animationTime;
    unsigned short m_animationInterval;
    int m_1e4;
    int m_1e8;
    const CGMapJVTunnelStyle *m_tunnels;
    int m_1f0;
    int m_tunnelTexture;
};

class CGLContext;
class CGMapIconContext;

struct CGMapManeuverState {
    CGMapManeuverState()
    {
        m_8 = 0;
        m_c = 0;
        m_laneAmount = 1;
        m_kind = 2;
    }

    int m_kind;
    int m_laneAmount;
    int m_8;
    int m_c;
};

class CGMapBasicInfoDrawer {
public:
    virtual ~CGMapBasicInfoDrawer();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    void setAppearance(const CGManeuverAppearance &appearance, int hasIcon, int hasIconText) __asm__("FUN_08d50800");
    void drawManeuver(const CGMapStyleDB &styles, CGLContext &context, const CScreenSize &size, unsigned short maneuver,
                      const CScreenPoint &position, const CScreenRect &rect) __asm__("FUN_08d521c4");
    void layout(CGLContext &context, const CGMapIconContext &icons, const CScreenSize &size, const CScreenRect &viewport,
                const CGMapManeuverState &state, int flags, int *icon, int *distance) __asm__("FUN_08d53a90");
    void drawOverlay(const CGMapStyleDB &styles, CGLContext &context, const CScreenSize &size, int flags)
        __asm__("FUN_08d53724");

protected:
    CHBString m_styleName;
    CHBString m_overlayName;
    int m_c[52];
};

class CGMapImageDrawer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void drawImage(const CGImage *image, int x, int y);
    virtual void slot3();
    virtual void slot4();
};

class CGLContext {
public:
    ~CGLContext();
    void setConfiguration(int configuration) __asm__("FUN_08d075c4");
    void setSurface(const CScreenSize &size, const CGMapSurface &surface) __asm__("FUN_08d07ef4");
    void activate() __asm__("FUN_08d075d2");
    void prepare(const CScreenSize &size) __asm__("FUN_08d08be4");
    void swap(const CScreenSize &size) __asm__("FUN_08d07f60");
    void deactivate() __asm__("FUN_08d07e38");
    void setViewport(const CScreenSize &size, const CScreenRect &viewport) __asm__("FUN_08d0e1b4");
    void fill(const CScreenSize &size, const CScreenRect &rect, const CGColor &color) __asm__("FUN_08d099e8");
    void clear(const CScreenRect &rect, int alpha, const CScreenSize &size) __asm__("FUN_08d096ec");
    void drawImage(const CScreenSize &size, const CGImage *image, const CScreenRect &target, const CScreenPoint &origin,
                   const CGColor &color, int isBlended) __asm__("FUN_08d09450");

private:
    int m_0[28];
};

class CGMapWindowManagerClientBase {
public:
    virtual ~CGMapWindowManagerClientBase();
    virtual void slot2();
    virtual void slot3();
    virtual void setWindowId(const CGMapWindowId &window);
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void responseUpdate(int client, const CGMapSurface &surface);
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

private:
    int m_4[3];
};

class CGMapWindowManagerConnection {
public:
    virtual ~CGMapWindowManagerConnection();
    virtual void slot2();
    virtual void slot3();

    CGMapWindowManagerProxy *m_proxy;
};

enum { CoordinateNotSet = 0x7fffffff, AxisX = 0, AxisZ = 2 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_rendererFile[] __asm__("s_093e0dbc");

class CGMapWindowManagerClient : public CGMapWindowManagerClientBase, public CGMapWindowManagerConnection {
public:
    ~CGMapWindowManagerClient();
    void updateWindow(int window, int visible, const CGLContext &context, const CScreenSize &size) __asm__("FUN_08d216a8");
    void destroyWindow(const CGMapWindowId &window)
    {
        if (!m_proxy)
            hbAssertFailed(300, s_rendererFile);
        else
            m_proxy->destroyWindow(window);
    }
    void setViewport(const CGMapWindowId &window, const CScreenRect &viewport)
    {
        if (!m_proxy)
            hbAssertFailed(311, s_rendererFile);
        else
            m_proxy->setViewport(window, viewport);
    }
    void requestUpdate(const CGMapWindowId &window)
    {
        if (!m_proxy)
            hbAssertFailed(322, s_rendererFile);
        else
            m_proxy->requestUpdate(this, window);
    }
    void setVisible(const CGMapWindowId &window)
    {
        if (!m_proxy)
            hbAssertFailed(338, s_rendererFile);
        else
            m_proxy->setVisible(window);
    }

    int m_18;
    CGMapFrameListener *m_frameListener;
    CGMapWindowListener *m_windowListener;
    CGMapWindowListener *m_pendingListener;
};

struct CGMapImageQueue {
    void getBounds(CScreenRect *bounds) const __asm__("FUN_08d05210");
    int hasImages() const __asm__("FUN_08d05704");
    void draw(CGMapImageDrawer *drawer) __asm__("FUN_08d05fc0");

    int m_0[3];
};

class CGMapIconTable {
public:
    ~CGMapIconTable();
    int isFilled() const { return m_amount != 0; }

private:
    int m_amount;
    int m_4[333];
};

class CIconFinder {
public:
    ~CIconFinder();

private:
    int m_0[2];
};

class CIconKey {
public:
    ~CIconKey();
    int isValid() const { return m_c != 0; }

private:
    int m_0[3];
    int m_c;
    int m_10[21];
};

class CIconImageCache {
public:
    ~CIconImageCache();

private:
    int m_0[4];
};

class CGMapIconContext {
public:
    int setNight(int flags, int mask) __asm__("FUN_08d04e3c");

    int m_0;
    CIconFinder m_finder;
    CIconKey m_key;
    CIconImageCache m_cache;
};

class CGFrameBuffer {
public:
    void begin() __asm__("FUN_08d0f5f0");
    void end() __asm__("FUN_08d0f6b0");

private:
    int m_0[73];
};

struct CGMapJVTransformation {
    int operator!=(const CGMapJVTransformation &other) const
    {
        return m_scale != other.m_scale || m_angleX != other.m_angleX || m_x != other.m_x || m_y != other.m_y
            || m_angleZ != other.m_angleZ;
    }

    float m_scale;
    float m_angleX;
    float m_x;
    float m_y;
    float m_angleZ;
};

class CGMapJVAnimation {
public:
    void start(const CGMapJVTransformation &from, const CGMapJVTransformation &to, unsigned duration)
        __asm__("FUN_080c040c");
    int animate(CGMapJVTransformation *transformation) __asm__("FUN_080c05b0");

    CGMapJVAnimation();
    int isRunning() const { return m_steps; }

private:
    CGMapJVTransformation m_current;
    int m_steps;
    CGMapJVTransformation m_step;
};

class CGLConfigurationList {
public:
    ~CGLConfigurationList();
    int &at(int i) __asm__("FUN_0806baf8");

private:
    int m_0[4];
};

class CGMapJVRenderer : public CGMapJVRendererBase,
                        public CGMapBasicInfoDrawer,
                        public CGMapImageDrawer,
                        public CGMapWindowManagerClient,
                        public CHBTimerListener {
public:
    virtual void setStyleName(const CHBString &name) __asm__("FUN_080be718");
    virtual void setOverlayName(const CHBString &name) __asm__("FUN_080be7bc");
    virtual void setPosition(int x, int y);
    virtual void setVisible(int visible, int immediate) __asm__("FUN_080be00c");
    virtual int setDemo(unsigned flags, unsigned mask) __asm__("FUN_080bbdd4");
    virtual void setMetricSystem(int metricSystem);
    virtual void setWindowClient(CGMapWindowClient *client);
    virtual void setText(const CHBString &text) __asm__("FUN_080bdea4");
    virtual void setTile(CG3dJVScene *scene, const CGManeuverTile *tile, unsigned short id) __asm__("FUN_080be39c");
    virtual void setLanes(const CHBList<CGLaneData> &lanes);
    virtual void setRotation(int axis, float angle) __asm__("FUN_080bdd78");
    virtual void setScale(float scale) __asm__("FUN_080bdd30");
    virtual void setTranslation(float x, float y, float z) __asm__("FUN_080bdce0");
    virtual void setManeuver(unsigned short id, int valid, int distance, int hasDistance) __asm__("FUN_080bdb90");
    virtual void setAppearance(const CGManeuverAppearance &appearance) __asm__("FUN_080bdc4c");
    virtual void setConfiguration(unsigned char configuration) __asm__("FUN_080bdb20");
    virtual ~CGMapJVRenderer();
    virtual void slot18();
    virtual void drawImage(const CGImage *image, int x, int y) __asm__("FUN_080bd6f4");
    virtual void processEvent(CHBTimerEvent *event) __asm__("FUN_080bdde8");
    virtual void setWindowId(const CGMapWindowId &window) __asm__("FUN_080be25c");
    virtual void slot22();
    virtual void responseUpdate(int client, const CGMapSurface &surface) __asm__("FUN_080be198");
    virtual void slot24();
    virtual void drawOverlapPlusRest() __asm__("FUN_080bc650");

private:
    void selectConfiguration(int index)
    {
        const int &configuration = m_configurations.at(index);
        m_context.setConfiguration(configuration);
    }
    void drawImageAt(const CGImage *image, const CScreenPoint &position)
    {
        m_context.drawImage(m_size, image, CScreenRect(position, CScreenSize(image->width(), image->height())),
                            CScreenPoint(0, 0), CGColor(0), 1);
    }
    void drawLabel(const CScreenPoint &position, const CGImage *image, const CGMapJVLabelStyle &style, const CHBString &text)
        __asm__("FUN_080bd5a0");
    void drawImageAt(const CGImage *image, int x, int y)
    {
        m_context.drawImage(m_size, image,
                            CScreenRect(CScreenPoint(x, y), CScreenSize(image->width(), image->height())),
                            CScreenPoint(0, 0), CGColor(0), 1);
    }
    void drawLabelText(const CScreenPoint &position, const CGMapJVLabelStyle &style, const CHBString &text);
    void drawDistance() __asm__("FUN_080bc500");
    void redraw(int finished) __asm__("FUN_080bda74");
    void updateViewport() __asm__("FUN_080bd944");
    void finishUpdate() __asm__("FUN_080be0e8");
    void clear(const CGMapSurface &surface) __asm__("FUN_080bd7c0");
    void drawManeuverId(const CGMapSurface &surface) __asm__("FUN_080bc2c8");
    int drawTile(const CGMapSurface &surface, CG3dJVScene *scene, const CGManeuverTile *tile) __asm__("FUN_080bc854");
    int draw(const CGMapSurface &surface)
    {
        if (surface.size().m_width > 0 && surface.size().m_height > 0 && m_isVisible) {
            if (!m_scene) {
                drawManeuverId(surface);
                return 1;
            }
            return drawTile(surface, m_scene, m_tile);
        }
        return 0;
    }
    void redrawIfVisible()
    {
        if (m_isVisible && m_window.isValid())
            redraw(0);
    }
    void updateWindow(int visible) { CGMapWindowManagerClient::updateWindow(m_window.m_id, visible, m_context, m_size); }

    CGMapImageQueue m_images;
    CGMapIconTable m_icons;
    CGMapSymbolicJVStyleDB m_styles;
    CGMapIconContext m_iconContext;
    int m_metricSystem;
    CGLContext m_context;
    CScreenSize m_size;
    CGFrameBuffer m_frameBuffer;
    int m_2684;
    CScreenRect m_viewport;
    int m_isVisible;
    int m_x;
    int m_y;
    CHBString m_text;
    int m_isTextSet;
    unsigned short m_maneuver;
    int m_isManeuverValid;
    int m_distance;
    int m_hasDistance;
    CGMapJVTransformation m_transformation;
    CG3dJVScene *m_scene;
    const CGManeuverTile *m_tile;
    unsigned short m_tileId;
    CGManeuverAppearance m_appearance;
    CHBTimer m_timer;
    int m_isAnimated;
    CGMapJVAnimation m_animation;
    int m_mode;
    unsigned m_background;
    int m_isBackgroundChanged;
    unsigned m_tunnelTexture;
    int m_isTunnelTextureChanged;
    CGLConfigurationList m_configurations;
    CGMapWindowId m_window;
    int m_isUpdating;
    int m_isUpdatePending;
};

#endif
