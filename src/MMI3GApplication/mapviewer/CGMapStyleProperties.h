#pragma interface

class CGMapStylePath {
public:
    void set(const char *name, unsigned index);
    void setHash(int hash, unsigned index);
    const int *names() const __asm__("FUN_08d1c2d4");
    int depth() const __asm__("FUN_08d1c30c");

private:
    int *m_names;
    unsigned m_capacity;
    int m_depth;
};

struct SGMapStyleLineLayer {
    int m_words[4];
};

struct SGMapStyleRange {
    int m_words[3];
};

struct SGMapStyleArea {
    int m_words[19];
};

struct SGMapStyleIcon {
    int m_words[14];
};

struct SGMapStylePoi {
    int m_words[19];
};

struct SGMapStyleRoadIcon {
    int m_words[53];
};

struct SGMapStyleSign {
    int m_words[18];
};

class CGMapStyleColor {
public:
    CGMapStyleColor(unsigned rgb, unsigned alpha) : m_value(rgb | alpha << 24) {}
    ~CGMapStyleColor() {}
    unsigned rgb() const { return m_value & 0xffffff; }

private:
    unsigned m_value;
};

struct CGMapStyleBlob {
    unsigned m_size;
    const unsigned *m_data;
};

struct CGMapStyleFont {
    short m_size;
    int m_isBold;
    int m_isItalic;
    const char *m_name;
};

class CGMapStylePropertyTree {
public:
    int findColor(const int *path, int depth, unsigned *color) __asm__("FUN_08d1dd3c");

private:
    void *m_root;
};

struct SGMapCityModelAttributes;
struct SGMapCityModelLight;
struct SGMapCityModelDetail;
struct SGMapCityModelLandUse;
struct SGMapStyleTmcMarkerEntry;
struct CGHighwaySign;
struct CGHighwayBigSign;
struct CGHighwayExitSign;
class CScreenRect;
struct SGMapStyleSky;
struct SGMapStyleSkyLayer;
struct SGMapStyleManeuverEntry;
struct SGMapStyleModel;
struct SGMapStyleLight;
struct SGMapStylePerspective;
struct SGMapStreetRule;
struct SGMapStyleAnimationFrame;
struct SGMapStyleTracesEntry;
struct SGMapStreetName;
struct SGMapStreetPrimitive;
struct SGMapStreetPrimitivePoint;
struct SGMapStyleAreaEntry;
struct SGMapStyleEvent;
struct SGMapStyleEventEntry;
struct SGMapStyleAreaNameEntry;
struct SGMapStyleScaleRange;
struct SGMapStyleOverlapRule;
struct SGMapStyleMarker;

class CGMapStyleProperties {
public:
    virtual void properties0();
    virtual void properties1();
    virtual int value(const CGMapStylePath &path, unsigned *value) const;
    virtual int data(const CGMapStylePath &path, const unsigned **data) const;
    virtual int text(const CGMapStylePath &path, const char **text) const;

    int flag(const CGMapStylePath &path, int *isSet) const;
    int data(const CGMapStylePath &path, const unsigned **data, unsigned *size) const;
    int colorValue(const CGMapStylePath &path, CGMapStyleColor *color) const;
    int color(const CGMapStylePath &path, unsigned *color);
    int lineLayers(const CGMapStylePath &path, const SGMapStyleLineLayer **layers, unsigned *count) const;
    int range(const CGMapStylePath &path, const SGMapStyleRange **range) const;
    int areas(const CGMapStylePath &path, const SGMapStyleArea **areas) const;
    int words(const CGMapStylePath &path, const unsigned **words) const;
    int icons(const CGMapStylePath &path, const SGMapStyleIcon **icons) const;
    int pois(const CGMapStylePath &path, const SGMapStylePoi **pois) const;
    int roadIcons(const CGMapStylePath &path, const SGMapStyleRoadIcon **icons) const;
    int signs(const CGMapStylePath &path, const SGMapStyleSign **signs) const;
    int blob(const CGMapStylePath &path, CGMapStyleBlob *blob) const;
    int font(const CGMapStylePath &path, CGMapStyleFont *font) const;
    unsigned bigSigns(const CGMapStylePath &path, const CGHighwayBigSign **signs) const __asm__("FUN_08d1c7bc");
    unsigned exitSigns(const CGMapStylePath &path, const CGHighwayExitSign **signs) const __asm__("FUN_08d1c6d8");
    unsigned streetSigns(const CGMapStylePath &path, const CGHighwayBigSign **signs) const __asm__("FUN_08d1cef4");
    unsigned signVariants(const CGMapStylePath &path, const CGHighwaySign **signs) const __asm__("FUN_08d1d018");
    unsigned screenArea(const CGMapStylePath &path, const CScreenRect **area) const __asm__("FUN_08d1cf90");
    int number(const CGMapStylePath &path, int *value) const __asm__("FUN_08d1dab4");
    int width(const CGMapStylePath &path, int *value) const __asm__("FUN_08d1dae0");
    int skies(const CGMapStylePath &path, const SGMapStyleSky **skies) const __asm__("FUN_08d1d1c0");
    unsigned skyLayers(const CGMapStylePath &path, const SGMapStyleSkyLayer **layers) const __asm__("FUN_08d1ce6c");
    unsigned maneuvers(const CGMapStylePath &path, const SGMapStyleManeuverEntry **entries) const __asm__("FUN_08d1ca60");
    unsigned models(const CGMapStylePath &path, const SGMapStyleModel **models) const __asm__("FUN_08d1c87c");
    unsigned traces(const CGMapStylePath &path, const SGMapStyleTracesEntry **entries) const __asm__("FUN_08d1cdd4");
    unsigned streetNames(const CGMapStylePath &path, const SGMapStreetName **names) const __asm__("FUN_08d1cc04");
    unsigned streetPrimitives(const CGMapStylePath &path, const SGMapStreetPrimitive **primitives) const __asm__("FUN_08d1c4c2");
    unsigned streetPrimitivePoints(const CGMapStylePath &path, const SGMapStreetPrimitivePoint **points) const __asm__("FUN_08d1c69c");
    unsigned animation(const CGMapStylePath &path, const SGMapStyleAnimationFrame **frames) const __asm__("FUN_08d1cd4c");
    unsigned streetRules(const CGMapStylePath &path, const SGMapStreetRule **rules) const __asm__("FUN_08d1cea8");
    unsigned perspectives(const CGMapStylePath &path, const SGMapStylePerspective **perspectives) const __asm__("FUN_08d1c488");
    unsigned light(const CGMapStylePath &path, const SGMapStyleLight **light) const __asm__("FUN_08d1c8c8");
    unsigned areaFills(const CGMapStylePath &path, const SGMapStyleAreaEntry **entries) const __asm__("FUN_08d1cd98");
    unsigned areaNames(const CGMapStylePath &path, const SGMapStyleAreaNameEntry **entries) const __asm__("FUN_08d1c724");
    unsigned eventStyles(const CGMapStylePath &path, const SGMapStyleEvent **styles) const __asm__("FUN_08d1cc78");
    unsigned eventMarkers(const CGMapStylePath &path, const SGMapStyleEventEntry **entries) const __asm__("FUN_08d1cc3e");
    unsigned tmcMarkers(const CGMapStylePath &path, const SGMapStyleTmcMarkerEntry **entries) const __asm__("FUN_08d1ca14");
    unsigned cityModelAttributes(const CGMapStylePath &path, const SGMapCityModelAttributes **attributes) const __asm__("FUN_08d1c904");
    unsigned cityModelLight(const CGMapStylePath &path, const SGMapCityModelLight **light) const __asm__("FUN_08d1c950");
    unsigned cityModelDetails(const CGMapStylePath &path, const SGMapCityModelDetail **details) const __asm__("FUN_08d1c98c");
    unsigned cityModelLandUses(const CGMapStylePath &path, const SGMapCityModelLandUse **landUses) const __asm__("FUN_08d1c9d8");
    unsigned scaleRanges(const CGMapStylePath &path, const SGMapStyleScaleRange **ranges) const __asm__("FUN_08d1c770");
    unsigned namingDistances(const CGMapStylePath &path, const int **distances) const __asm__("FUN_08d1c604");
    int angle(const CGMapStylePath &path, short *angle) const __asm__("FUN_08d1db0c");
    unsigned overlapRules(const CGMapStylePath &path, const SGMapStyleOverlapRule **rules) const __asm__("FUN_08d1ce20");
    unsigned markers(const CGMapStylePath &path, const SGMapStyleMarker **markers) const __asm__("FUN_08d1caac");
    unsigned routeScroller(const CGMapStylePath &path, int *parameters) const __asm__("FUN_08d1d064");

private:
    CGMapStylePropertyTree m_tree;
};
