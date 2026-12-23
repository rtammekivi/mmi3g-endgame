#ifndef CGMAPSTYLETOPTARGET_H
#define CGMAPSTYLETOPTARGET_H

#pragma interface
#include "CGMapStylePoint.h"

class CGMapStyleTopTarget : public CGMapStylePoint {
public:
    enum Kind { KindIntermediate, KindFinal, KindTop, KindVcard, KindPreselect, KindAlertPoint };

    CGMapStyleTopTarget(CGMapPointContext *context, int kind, unsigned short id);
    virtual ~CGMapStyleTopTarget();
    int iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor) __asm__("FUN_09275864");
    CGMapStyleTexture *acquireTexture(SGMapPointDrawing *drawing) __asm__("FUN_09275b1c");
    void releaseTexture(SGMapPointDrawing *drawing) __asm__("FUN_09275c44");

    void draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position, int a, int b,
              int isSelected) __asm__("FUN_092758e0");

private:
    void selectEntry() __asm__("FUN_092756dc");

    unsigned m_entryCount;
    const SGMapStylePointEntry *m_entries;
    const SGMapStylePointEntry *m_entry;
    int m_kind;
    unsigned short m_id;
    unsigned m_scale;
    int m_colorScheme;
    int m_variant;
    CGMapStyleTexture m_texture;
    unsigned short m_textureUsers;
};

#endif
