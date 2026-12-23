#ifndef CGSCENERYTILEVBO_H
#define CGSCENERYTILEVBO_H

#pragma interface

#include "CGSceneryTile.h"

class CGVertexBufferManager;

template <> CHBList<CGSceneryBufferPart>::~CHBList();
template <> void CHBList<CGSceneryBufferPart>::resize(int count, const CGSceneryBufferPart &value);

struct CGSceneryBufferParts : CHBList<CGSceneryBufferPart> {
    CGSceneryBufferParts();
    ~CGSceneryBufferParts();
    void removeAll() { resize(0, CGSceneryBufferPart()); }
    void append(const CGSceneryBufferPart &part) { insert(m_count, 1, &part); }
};

class CGSceneryTileVbo : public CGSceneryTile {
public:
    CGSceneryTileVbo();
    virtual ~CGSceneryTileVbo();

    int load(CGVertexBufferManager *manager) __asm__("FUN_0936ab48");

private:
    CGSceneryBufferParts m_parts;
    unsigned m_buffer;
};

#endif
