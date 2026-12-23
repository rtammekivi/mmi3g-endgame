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
    virtual void tmc9();
    virtual void tmc10();
    virtual void tmc11();
    virtual void tmc12();
    virtual void tmc13();
    virtual int messageBounds(SGMapNamePoint *size, SGMapNamePoint *anchor, signed char scale);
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
    void displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) const __asm__("FUN_09299200");
    void set(CGMapNameContext *view, const SGMapTmcSource &source) __asm__("FUN_09299458");
    void set(CGMapNameContext *view, const SGMapTopTargetSource &source, CGMapTmcStyle *style) __asm__("FUN_09299496");
    int check(CGMapCollision *collision, int ignored, int isExact) __asm__("FUN_092994dc");

private:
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
