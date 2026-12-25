#ifndef CGMAPNAMETOPTARGETTMC_H
#define CGMAPNAMETOPTARGETTMC_H

#pragma interface
#include "CGMapName.h"

struct SGMapTmcZoomRange {
    unsigned m_minimum;
    unsigned m_maximum;
};

struct SGMapNameKey;

class CGMapTmcStyle {
public:
    virtual ~CGMapTmcStyle();
    virtual void tmc2();
    virtual void tmc3();
    virtual void tmc4();
    virtual void tmc5();
    virtual int iconBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, int isSmall);
    virtual int targetBounds(SGMapNamePoint *size, SGMapNamePoint *anchor);
    virtual void tmc8();
    virtual void releaseImage(CGMapNameDrawContext *context, int isSmall);
    virtual void tmc10();
    virtual void tmc11();
    virtual void tmc12();
    virtual void tmc13();
    virtual int messageBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, signed char scale);
    void select() __asm__("FUN_092756dc");
    void selectIcon() __asm__("FUN_09279c2c");
    int isMessageInRange(unsigned zoom) const { return m_image && m_image->m_range.m_minimum <= zoom && m_image->m_range.m_maximum >= zoom; }
    int isMessageVisible(unsigned zoom)
    {
        select();
        return isMessageInRange(zoom);
    }
    int isIconVisible(unsigned zoom)
    {
        selectIcon();
        return isMessageInRange(zoom);
    }
    int isTargetInRange(unsigned zoom) const { return m_targetRange && m_targetRange->m_minimum <= zoom && m_targetRange->m_maximum >= zoom; }

    int m_4[4];
    struct SGMapTmcImage {
        int isStatic() const { return !m_isAnimated; }

        SGMapTmcZoomRange m_range;
        int m_8[15];
        unsigned m_flags : 4;
        unsigned m_isAnimated : 1;
    } *m_image;
    SGMapTmcZoomRange *m_targetRange;
};

class CGMapTopTargetStyle {
public:
    virtual ~CGMapTopTargetStyle();
    virtual void target2();
    virtual void target3();
    virtual void target4();
    virtual void target5();
    virtual void releaseImage(CGMapNameDrawContext *context);
};

struct SGMapTmcSource {
    int m_0[3];
    CGMapTmcStyle *m_style;
    SGMapNamePoint m_position;
    unsigned short m_index;
    int m_28[5];
    int m_id;
};

struct SGMapTopTargetSource {
    SGMapNamePoint m_position;
    unsigned short m_id;
};

struct SGMapTmcMessageSource {
    int m_0;
    int m_type;
    int m_8;
    CGMapTmcStyle *m_style;
    SGMapNamePoint m_position;
    int m_id;
    unsigned short m_index;
    int m_priority;
    int m_36[3];
    int m_tmcId;
};

struct SGMapCollisionHit {
    SGMapCollisionHit() : m_name(0), m_isRemovable(0) {}

    CGMapName *m_name;
    int m_isRemovable;
};

class CGMapNameValidator {
public:
    virtual int isValid(const CGMapName *name);
};

class CGMapNameTopTargetTMC : public CGMapName {
public:
    enum { TypeTmcSmall = 0, TypeTmc = 1, TypeTmcMessage = 9, TypeTopTarget = 10 };

    CGMapNameTopTargetTMC();
    virtual ~CGMapNameTopTargetTMC();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929954c");
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target) __asm__("FUN_092995c0");
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_092998f8");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view) __asm__("FUN_09299f60");
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) __asm__("FUN_0929930c");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929911c");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_092991d0");
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode);
    virtual int isSame(const SGMapTmcMessageSource &source) __asm__("FUN_09299cb4");
    virtual int place(CGMapNameContext *view, int changes, CGMapNameDrawContext *context, int mode) __asm__("FUN_09299b08");
    virtual int collect(CGMapNameContext *view, CGMapNameContext *faceView, const SGMapNamePoint &point, int radius, CGMapObjectSelection *hits) __asm__("FUN_09299d94");
    virtual int addHit(CGMapObjectSelection *hits, const SGMapNamePoint &point, const CGMapNameRect *rect) __asm__("FUN_09299ff0");
    int show(CGMapNameContext *view, int mode, CGMapNameDrawContext *context, CGMapNameValidator *names, int isOthersRemoved) __asm__("FUN_0929991c");
    void set(CGMapNameContext *view, const SGMapTmcMessageSource &source) __asm__("FUN_09299368");
    void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) const __asm__("FUN_09299200");
    void set(CGMapNameContext *view, const SGMapTmcSource &source) __asm__("FUN_09299458");
    void set(CGMapNameContext *view, const SGMapTopTargetSource &source, CGMapTmcStyle *style) __asm__("FUN_09299496");
    int check(CGMapCollision *collision, int ignored, int isExact) __asm__("FUN_092994dc");

private:
    friend class CGMapNameManager;

    inline int isSelected(const SGMapNameKey &key) const;

    inline int isSameTmc(const SGMapTmcSource &source) const;

    SGMapNamePoint m_geoPosition;
    unsigned m_zoom;
    int m_id;
    unsigned short m_index;
    SGMapNamePoint m_position;
    SGMapNamePoint m_size;
    CGMapNameTarget m_target;
    float m_faceScale;
    SGMapNameFaceAnchor m_faceAnchor;
    int m_80;
    CGMapTmcStyle *m_style;
};

#endif
