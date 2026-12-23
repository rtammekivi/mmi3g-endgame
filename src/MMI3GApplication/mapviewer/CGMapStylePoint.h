#ifndef CGMAPSTYLEPOINT_H
#define CGMAPSTYLEPOINT_H

#pragma interface
#include "CGMapStyleContext.h"
#include "CGMapStyleImages.h"

struct SGMapStylePosition {
    SGMapStylePosition() {}
    SGMapStylePosition(int x, int y) : m_x(x), m_y(y) {}
    ~SGMapStylePosition() {}
    void set(const SGMapStylePosition &position, const SGMapStylePosition &origin)
    {
        int x = position.m_x - origin.m_x;
        int y = position.m_y - origin.m_y;
        m_x = x;
        m_y = y;
    }

    int m_x;
    int m_y;
};

struct SGMapStyleIconSize : SGMapStyleSize {
    SGMapStyleIconSize(int width, int height)
    {
        m_width = width;
        m_height = height;
    }
    ~SGMapStyleIconSize() {}
};

class CGMapStylePointArchive {
public:
    int load(unsigned key, CGMapStyleImage &image, int &format) __asm__("FUN_08d1e180");
};

class CGMapNameIcon {
public:
    int width() __asm__("FUN_08d0f238");
    int height() __asm__("FUN_08d0f248");
};

class CGMapDrawContext;
class CGMapNameDevice;
class CGMapFont;

class CGMapNameIconCache {
public:
    CGMapNameIcon *find(unsigned key, CGMapNameDevice *device, void *loader) __asm__("FUN_08d2006c");
    CGMapNameIcon *find(unsigned key, CGMapDrawContext *context, void *loader) __asm__("FUN_08d2006c");
};

struct SGMapNameImages {
    int m_reserved;
    int m_loader[2];
    CGMapNameIconCache m_cache;
};

class CGMapStyleTexture {
public:
    CGMapStyleTexture(int texture) __asm__("FUN_092afae4");

    int m_texture;
    int m_4[2];
};

class CGTextureInitializer {
public:
    CGTextureInitializer() __asm__("FUN_092a60fc");
    virtual ~CGTextureInitializer();
};

class CGMapPointContext;

class CGMapStyleImageInitializer {
public:
    CGMapStyleImageInitializer(CGMapPointContext *context, CGMapStyleTexture &texture, const SGMapStyleSize &size);
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void addImage(unsigned key, const SGMapStylePosition &position) __asm__("FUN_09271134");

private:
    int m_reserved[9];
};

class CGMapTextureManager {
public:
    int allocate(const SGMapStyleSize &size, CGMapStyleTexture &texture) __asm__("FUN_092b12b4");
    void initialize(CGMapStyleImageInitializer *initializer) __asm__("FUN_092b0a7c");
    void release(CGMapStyleTexture &texture) __asm__("FUN_092b1a48");
};

struct SGMapPointDrawing {
    int m_reserved[5];
    CGMapTextureManager *m_textures;
};

class CGMapStylePOI;

struct SGMapStylePointEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStylePosition m_anchor;
    unsigned m_icon;
    SGMapStylePosition m_smallAnchor;
    unsigned m_smallIcon;
    int m_32[9];
    unsigned m_flags;
    int m_72;
};

class CGMapPointContext {
public:
    virtual void context0();
    virtual void context1();
    virtual void context2();
    virtual void context3();
    virtual const CGMapFont *font(unsigned short id);
    virtual int pattern(int id);
    virtual void adjustColor(unsigned &color, int kind);
    virtual void context7();
    virtual CGMapStylePOI *containerStyle();

    CGMapNameIcon *icon(unsigned key) { return m_images->m_cache.find(key, m_device, m_images->m_loader); }
    CGMapNameIcon *icon(unsigned key, CGMapDrawContext *context)
    {
        return m_images->m_cache.find(key, context, m_images->m_loader);
    }
    unsigned points(const SGMapStylePointEntry **entries)
    {
        return m_properties.pois(m_path, (const SGMapStylePoi **)entries);
    }
    int shadowRanges(const SGMapStyleShadowRange **ranges)
    {
        return CGMapStyleContext::findShadowRanges(&m_properties, m_path, ranges);
    }
    CGMapStylePointArchive *archive() { return (CGMapStylePointArchive *)m_images; }

    int m_4[4];
    SGMapNameImages *m_images;
    CGMapNameDevice *m_device;
    CGMapStyleProperties m_properties;
    CGMapStylePath m_path;
    unsigned m_scale;
    int m_colorScheme;
    int m_variant;
    int m_60;
    int m_isMonochrome;
    int m_68[50];
    int m_layer;
};

class CGMapStyle {
public:
    CGMapStyle(CGMapPointContext *context);
    virtual ~CGMapStyle();
    virtual int style2();
    virtual int isVisible();
    virtual int isEnabled();
    virtual int setEnabled(int isEnabled);

protected:
    CGMapPointContext *m_context;
    int m_isEnabled;
};

class CGMapStylePoint : public CGMapStyle {
public:
    CGMapStylePoint(CGMapPointContext *context);
    virtual ~CGMapStylePoint();
    virtual int point6();
    virtual int point7();
    virtual CGMapStyleTexture *acquireTexture(SGMapPointDrawing *drawing, int isSmall);
    virtual void releaseTexture(SGMapPointDrawing *drawing, int isSmall);
    virtual int point10();
    virtual void point11();
    virtual void point12();
    virtual int isContainer();

};

#endif
