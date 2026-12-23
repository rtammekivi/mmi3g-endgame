/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CAreaStyleContextC2Ev=0x0926b6d0 _ZTV17CGMapStyleContext=0x099faeb8 _ZTV17CGMapPointContext=0x099fafac _ZN20CGMapStylePropertiesC1EP18CGMapStyleDatabase=0x08d1c404 _ZN14CGMapStylePathC1Ei=0x08d1c1c8 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN31CGMapStylePriorityCollisionRuleC1Ev=0x09272740 _ZN14CGMapSignFontsC1Ev=0x08d04404 _ZN11CGNameColorC1Ej=0x08cf939e _ZN20CGMapStylePOIHandlerC1EP17CGMapPointContext=0x09272828 _ZN20CGMapStyleSignLayoutC1EP17CGMapPointContext=0x09271f98 _ZN17CGMapStyleTextureC1Ev=0x092693bc _ZN22CGMapStyleTextureStoreC1EP17CGMapPointContext=0x09268bc4 _ZN17CGMapStyleOverlayC1EP17CGMapPointContext=0x09273714 _ZN13CGMapStylePOIC1EP17CGMapPointContexttPKvi=0x0927a370 _ZN18CGMapStylePositionC1EP17CGMapPointContext=0x0927a338 _ZN22CGMapStyleStreetMarkerC1EP17CGMapPointContexti=0x09275d48 _ZN27CGMapStyleStreetSignHandlerC1EP17CGMapPointContext=0x09271bdc _ZN19CGMapStyleCityModelC1EP17CGMapPointContext=0x092746c4 _ZN20CGMapStyleModelGroupC1EP17CGMapPointContext=0x0927416c _ZN23CGMapStyleLandmarkGroupC1EP17CGMapPointContext=0x09273f8c _ZN20CGMapStyleRouteLabelC1EP17CGMapPointContextii=0x0927b980 _ZN20CGMapStyleImageCacheC1EP17CGMapPointContext=0x092688a0 _ZN17CGMapPointContextC1EP16SGMapStyleSourceP13CGMapRendererPKc=0x0927020c memset=0x0804b7cc */

extern "C" void *memset(void *target, int value, unsigned size);
int hashName(const char *name, int length) __asm__("FUN_08d1dd98");
extern const char streetMarkerName[] __asm__("s_099fbbe0");
extern const char routeName[] __asm__("s_099fbae4");

class CGMapStyleDatabase;
class CGMapPointContext;

struct SGMapStyleSource {
    int m_reserved[8];
    CGMapStyleDatabase *m_database;
};

class CGMapRenderer {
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
    virtual int textureLimit();
};

class CAreaStyleContext {
public:
    CAreaStyleContext();
    virtual void update();

private:
    int m_mutex[2];
    unsigned *m_buffer;
    unsigned m_capacity;
};

class CGMapStyleProperties {
public:
    CGMapStyleProperties(CGMapStyleDatabase *database);

private:
    int m_words[2];
};

class CGMapStylePath {
public:
    CGMapStylePath(int capacity);
    void set(const char *name, unsigned part);

private:
    int m_words[3];
};

class CGMapStylePriorityCollisionRule {
public:
    CGMapStylePriorityCollisionRule();

    int m_reserved[33];
    int m_isEnabled;
    int m_rest[189];
};

class CGMapStyleContext : public CAreaStyleContext {
public:
    CGMapStyleContext(SGMapStyleSource *source, CGMapRenderer *renderer)
        : m_source(source), m_renderer(renderer), m_properties(source->m_database), m_path(7), m_scale(-1),
          m_isDay(1), m_mode(0), m_flags(0)
    {
    }
    virtual void update();

protected:
    SGMapStyleSource *m_source;
    CGMapRenderer *m_renderer;
    CGMapStyleProperties m_properties;
    CGMapStylePath m_path;
    int m_scale;
    int m_isDay;
    int m_mode;
    int m_flags;
    int m_reserved;
    CGMapStylePriorityCollisionRule m_collisionRule;
};

class CGMapSignFonts {
public:
    CGMapSignFonts();
    int m_fonts[4];
};

class CGNameColor {
public:
    CGNameColor(unsigned color);
    unsigned m_color;
};

template <int size> struct TGMapStyleWords {
    int m_words[size];
};

class CGMapStylePOIHandler : TGMapStyleWords<40> {
public:
    CGMapStylePOIHandler(CGMapPointContext *context);
};

class CGMapStyleSignLayout : TGMapStyleWords<10> {
public:
    CGMapStyleSignLayout(CGMapPointContext *context);
};

class CGMapStyleTexture : TGMapStyleWords<2> {
public:
    CGMapStyleTexture();
};

class CGMapStyleTextureStore : TGMapStyleWords<13> {
public:
    CGMapStyleTextureStore(CGMapPointContext *context);
};

class CGMapStyleOverlay : TGMapStyleWords<13> {
public:
    CGMapStyleOverlay(CGMapPointContext *context);
};

class CGMapStylePOI : TGMapStyleWords<19> {
public:
    CGMapStylePOI(CGMapPointContext *context, unsigned short type, const void *shadow, int flags);
};

class CGMapStylePosition : TGMapStyleWords<9> {
public:
    CGMapStylePosition(CGMapPointContext *context);
};

class CGMapStyleStreetMarker : TGMapStyleWords<9> {
public:
    CGMapStyleStreetMarker(CGMapPointContext *context, int name);
};

class CGMapStyleStreetSignHandler : TGMapStyleWords<21> {
public:
    CGMapStyleStreetSignHandler(CGMapPointContext *context);
};

class CGMapStyleCityModel : TGMapStyleWords<35> {
public:
    CGMapStyleCityModel(CGMapPointContext *context);
};

class CGMapStyleModelGroup : TGMapStyleWords<7> {
public:
    CGMapStyleModelGroup(CGMapPointContext *context);
};

class CGMapStyleLandmarkGroup : TGMapStyleWords<7> {
public:
    CGMapStyleLandmarkGroup(CGMapPointContext *context);
};

class CGMapStyleRouteLabel : TGMapStyleWords<9> {
public:
    CGMapStyleRouteLabel(CGMapPointContext *context, int name, int flags);
};

class CGMapStyleImageCache : TGMapStyleWords<7> {
public:
    CGMapStyleImageCache(CGMapPointContext *context);
};

struct SGMapStyleCounters {
    SGMapStyleCounters() { clear(); }
    void clear() { memset(this, 0, sizeof *this); }
    int m_counts[13];
};

class CGMapPointContext : public CGMapStyleContext {
public:
    CGMapPointContext(SGMapStyleSource *source, CGMapRenderer *renderer, const char *name);
    virtual void update();

private:
    void loadStyles() __asm__("FUN_0926ed64");

    int m_pointCount;
    int m_visibleCount;
    CGMapSignFonts m_signFonts;
    CGNameColor m_nameColor;
    float m_textScale;
    int m_textMargin;
    int m_textOffset;
    int m_textMode;
    float m_pixelSize;
    float m_iconScale;
    int m_iconMode;
    int m_iconFlags;
    int m_iconCount;
    int m_textureLimit;
    int m_textureState0;
    int m_textureState1;
    int m_textureState2;
    int m_textureState3;
    int m_textureState4;
    int m_textureState5;
    int m_textureState6;
    int m_textureState7;
    int m_textureState8;
    int m_textureState9;
    int m_textureState10;
    CGMapStylePOIHandler m_poiHandler;
    int m_poiState0;
    int m_poiState1;
    int m_poiState2;
    int m_poiState3;
    int m_poiState4;
    int m_poiState5;
    int m_poiState6;
    int m_poiState7;
    int m_poiState8;
    int m_poiState9;
    int m_poiState10;
    int m_poiState11;
    CGMapStyleSignLayout m_signLayout;
    int m_signState0;
    int m_signState1;
    int m_signState2;
    int m_signState3;
    int m_signState4;
    CGMapStyleTexture m_texture;
    CGMapStyleTextureStore m_textureStore;
    int m_storeState0;
    int m_storeState1;
    int m_storeState2;
    int m_storeState3;
    int m_storeState4;
    int m_storeState5;
    int m_storeState6;
    int m_storeState7;
    int m_storeState8;
    int m_storeState9;
    int m_storeState10;
    int m_storeState11;
    int m_storeState12;
    int m_storeState13;
    int m_storeState14;
    int m_storeState15;
    int m_storeState16;
    int m_storeState17;
    int m_storeState18;
    int m_storeState19;
    CGMapStyleOverlay m_overlay;
    int m_overlayMode;
    int m_isOverlayEnabled;
    int m_overlayCount;
    int m_pointCounts[13];
    int m_signCounts[13];
    int m_labelCounts[13];
    CGMapStylePOI m_poi;
    CGMapStylePosition m_position;
    int m_positionState0;
    int m_positionState1;
    int m_positionState2;
    int m_positionState3;
    int m_positionState4;
    int m_iconSizes[5];
    int m_iconOffsets[5];
    float m_nearFade;
    float m_farFade;
    float m_nearOffset;
    float m_farOffset;
    float m_fade;
    CGMapStyleStreetMarker m_streetMarker;
    int m_streetState0;
    int m_streetState1;
    int m_streetState2;
    int m_streetState3;
    int m_streetState4;
    int m_streetState5;
    int m_streetState6;
    int m_streetState7;
    CGMapStyleStreetSignHandler m_streetSignHandler;
    CGMapStyleCityModel m_cityModel;
    CGMapStyleModelGroup m_modelGroup;
    CGMapStyleLandmarkGroup m_landmarkGroup;
    CGMapStyleRouteLabel m_routeLabel;
    int m_isRouteVisible;
    SGMapStyleCounters m_counters;
    int m_firstCounter;
    int m_lastCounter;
    int m_counterState0;
    int m_counterState1;
    int m_counterState2;
    float m_minimumDistance;
    float m_distanceScale;
    int m_distanceMode;
    int m_distanceState0;
    int m_distanceState1;
    int m_distanceState2;
    int m_distanceState3;
    int m_distanceState4;
    int m_distanceState5;
    float m_heightScale;
    int m_heightMode;
    int m_maximumHeight;
    int m_heightLevels;
    int m_heightState;
    CGMapStyleImageCache m_imageCache;
    int m_imageCount;
    int m_imageMode;
    float m_imageTolerance;
    int m_isImageCacheEnabled;
    int m_imageState;
};

CGMapPointContext::CGMapPointContext(SGMapStyleSource *source, CGMapRenderer *renderer, const char *name)
    : CGMapStyleContext(source, renderer),
      m_pointCount(0),
      m_visibleCount(0),
      m_signFonts(),
      m_nameColor(0),
      m_textScale(1.41f),
      m_textMargin(4),
      m_textOffset(-20),
      m_textMode(0),
      m_pixelSize(0.00867f),
      m_iconScale(1.0f),
      m_iconMode(0),
      m_iconFlags(0),
      m_iconCount(0),
      m_textureLimit(renderer->textureLimit()),
      m_textureState0(0),
      m_textureState1(0),
      m_textureState2(0),
      m_textureState3(0),
      m_textureState4(0),
      m_textureState5(0),
      m_textureState6(0),
      m_textureState7(0),
      m_textureState8(0),
      m_textureState9(0),
      m_textureState10(0),
      m_poiHandler(this),
      m_poiState0(0),
      m_poiState1(0),
      m_poiState2(0),
      m_poiState3(0),
      m_poiState4(0),
      m_poiState5(0),
      m_poiState6(0),
      m_poiState7(0),
      m_poiState8(0),
      m_poiState9(0),
      m_poiState10(0),
      m_poiState11(0),
      m_signLayout(this),
      m_signState0(0),
      m_signState1(0),
      m_signState2(0),
      m_signState3(0),
      m_signState4(0),
      m_texture(),
      m_textureStore(this),
      m_storeState0(0),
      m_storeState1(0),
      m_storeState2(0),
      m_storeState3(0),
      m_storeState4(0),
      m_storeState5(0),
      m_storeState6(0),
      m_storeState7(0),
      m_storeState8(0),
      m_storeState9(0),
      m_storeState10(0),
      m_storeState11(0),
      m_storeState12(0),
      m_storeState13(0),
      m_storeState14(0),
      m_storeState15(0),
      m_storeState16(0),
      m_storeState17(0),
      m_storeState18(0),
      m_storeState19(0),
      m_overlay(this),
      m_overlayMode(0),
      m_isOverlayEnabled(1),
      m_overlayCount(0),
      m_poi(this, 0xffff, 0, 0),
      m_position(this),
      m_positionState0(0),
      m_positionState1(0),
      m_positionState2(0),
      m_positionState3(0),
      m_positionState4(0),
      m_fade(0.0f),
      m_streetMarker(this, hashName(streetMarkerName, -1)),
      m_streetState0(0),
      m_streetState1(0),
      m_streetState2(0),
      m_streetState3(0),
      m_streetState4(0),
      m_streetState5(0),
      m_streetState6(0),
      m_streetState7(0),
      m_streetSignHandler(this),
      m_cityModel(this),
      m_modelGroup(this),
      m_landmarkGroup(this),
      m_routeLabel(this, hashName(routeName, -1), 0),
      m_isRouteVisible(1),
      m_counters(),
      m_firstCounter(-1),
      m_lastCounter(-1),
      m_counterState0(0),
      m_counterState1(0),
      m_counterState2(0),
      m_minimumDistance(20.0f),
      m_distanceScale(1.0f),
      m_distanceMode(0),
      m_distanceState0(0),
      m_distanceState1(0),
      m_distanceState2(0),
      m_distanceState3(0),
      m_distanceState4(0),
      m_distanceState5(0),
      m_heightScale(1.0f),
      m_heightMode(0),
      m_maximumHeight(20000),
      m_heightLevels(7),
      m_heightState(0),
      m_imageCache(this),
      m_imageCount(0),
      m_imageMode(0),
      m_imageTolerance(0.001f),
      m_isImageCacheEnabled(1),
      m_imageState(0)
{
    m_path.set(name, 0);
    memset(m_iconSizes, 0, sizeof m_iconSizes);
    memset(m_iconOffsets, 0, sizeof m_iconOffsets);
    memset(m_pointCounts, 0, sizeof m_pointCounts);
    memset(m_labelCounts, 0, sizeof m_labelCounts);
    memset(m_signCounts, 0, sizeof m_signCounts);
    m_counters.clear();
    m_collisionRule.m_isEnabled = 1;
    m_nearFade = 0.5f;
    m_farFade = 0.8f;
    m_nearOffset = -1.0f;
    m_farOffset = -1.1f;
    loadStyles();
}
