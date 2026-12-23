/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/MMI3GApplication/hb */
/* asmtree-syms: atexit=0x0804bfac __tcf_0=0x092ecc3c _ZN7CGColorC1Ev=0x08cf92cc _ZGVZN19CGGRVertexContainer4drawEP15SGGRDrawContextE5color=0x09d89d00 _ZZN19CGGRVertexContainer4drawEP15SGGRDrawContextE5color=0x09d89d08 _ZGVZN19CGGRVertexContainer4drawEP15SGGRDrawContextE6offset=0x09d89cf8 _ZZN19CGGRVertexContainer4drawEP15SGGRDrawContextE6offset=0x09d89d0c */
#include "CGGRDrawContext.h"
#include "CGColor.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGRPrimitiveContainerVBO[] __asm__("s_09a09e78");

class CGGROffset {
public:
    CGGROffset() : m_x(0), m_y(0) {}
    ~CGGROffset() {}

private:
    short m_x;
    short m_y;
};

class CGGRVertexItem {
public:
    CGGRVertexItem *next() const { return m_next; }
    void fill(SGGRDrawContext *context, int isOutline) __asm__("FUN_092f3dc4");
    void draw(SGGRDrawContext *context, const CGColor &fill, const CGColor &border, const CGColor &shadow,
              const CGGROffset &offset) __asm__("FUN_092f407c");

private:
    int m_0;
    CGGRVertexItem *m_next;
};

class CGGRVertexContainer {
public:
    void draw(SGGRDrawContext *context) __asm__("FUN_092ecc4c");
    void fill(SGGRDrawContext *context) __asm__("FUN_092ecd44");

private:
    int m_0[2];
    CGGRVertexItem *m_first;
    int m_12[8];
    int m_firstVertex;
    int m_vertexCount;
    int m_firstIndex;
    int m_indexCount;
};

void CGGRVertexContainer::draw(SGGRDrawContext *context)
{
    static CGColor color;
    static CGGROffset offset;
    unsigned flags = context->m_flags;
    context->m_flags = 0;
    for (CGGRVertexItem *item = m_first; item && !*context->m_isStopped;) {
        item->draw(context, color, color, color, offset);
        CGGRVertexItem *next = item->next();
        item = next;
    }
    context->m_flags = flags;
    int first;
    int count;
    context->m_graphics->nextRanges(first, count, m_firstIndex, m_indexCount, sizeof(int));
    if (count)
        hbAssertFailed(75, fileCGGRPrimitiveContainerVBO);
}

void CGGRVertexContainer::fill(SGGRDrawContext *context)
{
    for (CGGRVertexItem *item = m_first; item;) {
        item->fill(context, 0);
        CGGRVertexItem *next = item->next();
        item = next;
    }
    int first;
    int count;
    context->m_graphics->nextRanges(m_firstVertex, m_vertexCount, first, count, sizeof(int));
    if (count)
        hbAssertFailed(104, fileCGGRPrimitiveContainerVBO);
}
