#ifndef CGMAPNAMETOPTARGETTMC_H
#define CGMAPNAMETOPTARGETTMC_H

#pragma interface
#include "CGMapName.h"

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

    int m_4[4];
    struct SGMapTmcImage {
        int isStatic() const { return !m_isAnimated; }

        int m_0[17];
        unsigned m_flags : 4;
        unsigned m_isAnimated : 1;
    } *m_image;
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

class CGMapNameTopTargetTMC : public CGMapName {
public:
    enum { TypeTmcSmall = 0, TypeTmc = 1, TypeTmcMessage = 9, TypeTopTarget = 10 };

    CGMapNameTopTargetTMC();
    virtual ~CGMapNameTopTargetTMC();
    virtual void addCollisions(CGMapCollision *collision) __asm__("FUN_0929954c");
    virtual void draw(CGMapNameDrawContext *context, int pass, int isAll, void *target);
    virtual void move(const SGMapNamePoint &offset) __asm__("FUN_092998f8");
    virtual void boundingRect(CGMapNameRect &rect, CGMapNameContext *view);
    virtual int overlaps(CGMapNameContext *context, const CGMapNameRect &rect) __asm__("FUN_0929930c");
    virtual void release(CGMapNameDrawContext *context) __asm__("FUN_0929911c");
    virtual void resetImages(CGMapNameDrawContext *context) __asm__("FUN_092991d0");
    virtual int releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *target, int mode);
    virtual int isSame(const SGMapTmcMessageSource &source) __asm__("FUN_09299cb4");
    void set(CGMapNameContext *view, const SGMapTmcMessageSource &source) __asm__("FUN_09299368");
    void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) const __asm__("FUN_09299200");
    void set(CGMapNameContext *view, const SGMapTmcSource &source) __asm__("FUN_09299458");
    void set(CGMapNameContext *view, const SGMapTopTargetSource &source, CGMapTmcStyle *style) __asm__("FUN_09299496");
    int check(CGMapCollision *collision, int ignored, int isExact) __asm__("FUN_092994dc");

private:
    inline int isSameTmc(const SGMapTmcSource &source) const;

    SGMapNamePoint m_geoPosition;
    int m_24;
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
