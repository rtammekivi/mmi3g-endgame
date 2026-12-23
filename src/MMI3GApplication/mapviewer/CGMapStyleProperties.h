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

struct CGHighwaySign;
struct CGHighwayBigSign;
struct CGHighwayExitSign;
class CScreenRect;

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

private:
    CGMapStylePropertyTree m_tree;
};
