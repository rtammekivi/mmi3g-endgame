#ifndef CGGRSTRIPLIST_H
#define CGGRSTRIPLIST_H

#pragma interface

#include "CGGRTransform.h"

struct SGGRExtent {
    SGGRExtent();
    SGGRExtent(const SGGRPosition &a, const SGGRPosition &b);
    void clear() __asm__("FUN_092d3674");
    void unite(const SGGRExtent &other) __asm__("FUN_08d0cfbc");
    SGGRPosition center() const __asm__("FUN_092f3500");
    const SGGRPosition &from() const { return m_from; }
    const SGGRPosition &to() const { return m_to; }

    SGGRPosition m_from;
    SGGRPosition m_to;
};


SGGRPosition operator+(const SGGRPosition &a, const SGGRPosition &b) __asm__("FUN_09255ffe");
SGGRPosition operator*(const SGGRPosition &position, float factor) __asm__("FUN_092f34bc");

class CGGRStrip;

class CGGRStripJob {
public:
    void add(CGGRStrip *strip) __asm__("FUN_092f307c");
};

class CGGRStrip {
public:
    CGGRStrip *next() const { return m_next; }
    void setNext(CGGRStrip *next) { m_next = next; }
    const SGGRExtent &bounds() const { return m_bounds; }

    CGGRStripJob *m_job;
    int m_4[2];
    CGGRStrip *m_next;
    int m_size;
    SGGRExtent m_bounds;
};

class CGGRStripQuad {
public:
    int isVisible(const SGGRExtent &rect, unsigned char &edges) const __asm__("FUN_092d1510");
};

class CGGRStripList {
public:
    enum { ChildCount = 4 };

    CGGRStripList();
    ~CGGRStripList();
    void add(CGGRStrip *strip) __asm__("FUN_092f319c");
    void removeEmptyChildren() __asm__("FUN_092f31c0");
    void createChildren(const SGGRPosition &center) __asm__("FUN_092f3210");
    int childOf(const CGGRStrip *strip, const SGGRPosition &center) const __asm__("FUN_092f331c");
    void distribute(const SGGRPosition &center) __asm__("FUN_092f3360");
    CGGRStripList *onlyChild() const __asm__("FUN_092f33d0");
    void clearChildren() __asm__("FUN_092f3400");
    void skipOnlyChild(int index) __asm__("FUN_092f341c");
    void updateBounds() __asm__("FUN_092f347c");
    void split(unsigned depth, unsigned minimumCount) __asm__("FUN_092f353c");
    void collect(const CGGRStripQuad *quad, unsigned char edges, float scale) const __asm__("FUN_092f3640");

private:
    CGGRStrip *m_first;
    CGGRStrip *m_last;
    unsigned m_count;
    CGGRStripList *m_children[ChildCount];
    SGGRExtent m_bounds;
};

#endif
