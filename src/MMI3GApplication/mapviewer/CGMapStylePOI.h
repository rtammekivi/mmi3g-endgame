#ifndef CGMAPSTYLEPOI_H
#define CGMAPSTYLEPOI_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleShadow;

class CGMapStylePOI : public CGMapStylePoint {
public:
    enum { TypeNone = 0xffff, TypeDefault = 0xfffe, TypeTunnel = 0xfffd };

    CGMapStylePOI(CGMapPointContext *context, int event, const SGMapStyleShadow **shadow);
    CGMapStylePOI(CGMapPointContext *context, unsigned short type, const SGMapStyleShadow **shadow, int isGdbType);
    CGMapStylePOI(CGMapPointContext *context, unsigned short type, unsigned short subType,
                  const SGMapStyleShadow **shadow, int isGdbType);
    virtual ~CGMapStylePOI();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    virtual void releaseTexture(SGMapPointDrawing *drawing, int isContained);
    virtual int isContainer();
    virtual void draw();
    virtual int iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor, int isContained);
    virtual CGMapStyleTexture *acquireIcon(SGMapPointDrawing *drawing, int isContained);

    unsigned short type() const { return m_type; }
    unsigned short subType() const { return m_subType; }

private:
    enum { FlagWithIcon = 1, ContainerBit = 5 };

    void selectEntry() __asm__("FUN_0927a4c4");

    unsigned m_entryCount;
    const SGMapStylePointEntry *m_entries;
    const SGMapStylePointEntry *m_entry;
    unsigned short m_type;
    unsigned short m_subType;
    unsigned m_scale;
    int m_colorScheme;
    int m_variant;
    CGMapStyleTexture m_texture;
    CGMapStyleTexture m_containedTexture;
    unsigned short m_textureUsers;
    unsigned short m_containedTextureUsers;
    int m_isGdbType;
    const SGMapStyleShadow **m_shadow;
};

#endif
