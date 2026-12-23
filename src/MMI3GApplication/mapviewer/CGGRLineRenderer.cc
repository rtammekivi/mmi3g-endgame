/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __fpscr_values=0x09a61230 _ZN16CGGRLineRendererC1Ev=0x092b37d4 _ZN16CGGRLineRendererD1Ev=0x092b386c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGGRLineRenderer.h"
#include "CHBString.h"

extern "C" void *hbRealloc(void *memory, unsigned size) __asm__("FUN_0805e680");
extern "C" void hbFree(void *memory) __asm__("FUN_0805e7a0");
void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
int divide(int value, int divisor) __asm__("FUN_08048e3c");

template <int Count>
struct SGGRCapIndices {
    unsigned char m_indices[Count];
};

extern int capSegments __asm__("d_09a5f628");
extern const CGGRValue capOffsets[] __asm__("d_09d890d0");
extern const unsigned char capDirections[] __asm__("0x09a06ab0");
extern const SGGRCapIndices<2> startCap2 __asm__("0x09a06ac4");
extern const SGGRCapIndices<4> startCap4 __asm__("0x09a06ac6");
extern const SGGRCapIndices<6> startCap6 __asm__("0x09a06aca");
extern const SGGRCapIndices<4> endCap4 __asm__("0x09a06ad0");
extern const SGGRCapIndices<6> endCap6 __asm__("0x09a06ad4");
extern const char textReallocFailed[] __asm__("s_09a06adc");
extern const char textErrorReturned[] __asm__("s_09a06b0c");
extern const char fileCGGRLineRenderer[] __asm__("s_09a06b30");
extern const char textLine[] __asm__("0x09a06b48");
extern const int vertexType __asm__("0x09a0a360");

CGGRLineRenderer::CGGRLineRenderer() : m_begin(0), m_next(0), m_capacity(0)
{
    m_count = 0;
    m_scale[0] = m_scale[1] = 0;
    for (unsigned i = 0; i < PointCount * 2; i++)
        m_points[i] = 0.0f;
    for (unsigned i = 0; i < PointCount; i++)
        m_isChanged[i] = 1;
}

CGGRLineRenderer::~CGGRLineRenderer()
{
    if (m_begin)
        hbFree(m_begin);
}

void CGGRLineRenderer::setStackSize(int size)
{
    capSegments = (size - 128) / 12;
}

void CGGRLineRenderer::invalidate()
{
    for (int i = 0; i < PointCount; i++)
        m_isChanged[i] = 1;
}

void CGGRLineRenderer::reserve()
{
    if (m_count > m_capacity) {
        int doubled = m_capacity * 2;
        int size = m_count;
        if (size <= doubled)
            size = doubled;
        int capacity = size;
        int used = 0;
        if (m_begin && m_next)
            used = m_next - m_begin;
        float *memory = (float *)hbRealloc(m_begin, size * 16);
        if (!memory) {
            CHBString reason;
            reason.format(textReallocFailed, size);
            {
                CHBString text;
                text.format(textErrorReturned, fileCGGRLineRenderer, 1516, reason.c_str());
                hbSyslog(0, 1, text.c_str());
                hbPrintf(textLine, text.c_str());
            }
            hbFree(m_begin);
            capacity = 0;
            used = 0;
        }
        m_begin = memory;
        m_capacity = capacity;
        if (memory)
            m_next = memory + used;
    }
}

int CGGRLineRenderer::capPoint(int cap, int direction, const SGGRDrawContext &context)
{
    int index = cap * CapPoints + direction;
    if (m_isChanged[index]) {
        int point = index;
        point += point;
        m_points[point] = context.m_capScaleX * capOffsets[point];
        point++;
        m_points[point] = context.m_capScaleY * capOffsets[point];
        m_isChanged[index] = 0;
    }
    return index;
}

void CGGRLineRenderer::addCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context, const unsigned char *points, int count)
{
    for (int i = 0; i < count; i++) {
        int direction = capDirections[cap + points[i]];
        int point = capPoint(direction, direction, context) * 2;
        CGGRValue pointX(x + m_points[point]);
        CGGRValue pointY(y + m_points[point + 1]);
        if (context.m_textureKind == eVertexStart) {
            if (!context.m_graphics->hasShortVertices())
                addPoint(pointX, pointY, CGGRValue(0), CGGRValue(0));
            else
                addPoint(pointX, pointY, CGGRValue(0));
        } else {
            if (!context.m_graphics->hasShortVertices())
                addPoint(pointX, pointY, pointX, pointY);
            else
                addVertex(pointX, pointY, context.m_textureKind);
        }
    }
}

void CGGRLineRenderer::addStartCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context)
{
    signed char segments = context.m_capWidth + capSegments;
    if (segments <= 5) {
        SGGRCapIndices<2> indices = startCap2;
        addCap(x, y, cap, context, indices.m_indices, 2);
    } else if (segments <= 10) {
        SGGRCapIndices<4> indices = startCap4;
        addCap(x, y, cap, context, indices.m_indices, 4);
    } else {
        SGGRCapIndices<6> indices = startCap6;
        addCap(x, y, cap, context, indices.m_indices, 6);
    }
}

void CGGRLineRenderer::addEndCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context)
{
    signed char segments = context.m_capWidth + capSegments;
    if (segments <= 5) {
        SGGRCapIndices<2> indices = startCap2;
        addCap(x, y, cap, context, indices.m_indices, 2);
    } else if (segments <= 10) {
        SGGRCapIndices<4> indices = endCap4;
        addCap(x, y, cap, context, indices.m_indices, 4);
    } else {
        SGGRCapIndices<6> indices = endCap6;
        addCap(x, y, cap, context, indices.m_indices, 6);
    }
}

SGGRPointDelta SGGRPointDelta::operator-() const
{
    return SGGRPointDelta(-m_x, -m_y);
}

void CGGRLineRenderer::addTexturedCap(CGGRValue x, CGGRValue y, CGGRValue nextX, CGGRValue nextY, const SGGRPointDelta &delta, const SGGRDrawContext &context, int isFirst, int isLast)
{
    CGGRValue scale(1.0f / delta.length());
    CGGRValue offsetX(context.m_halfWidthX * scale * CGGRValue(delta.m_x));
    CGGRValue offsetY(context.m_halfWidthY * scale * CGGRValue(delta.m_y));
    if (isFirst)
        addPoint(x + offsetX, y + offsetY, context.m_capStart.m_s, context.m_capStart.m_t);
    addPoint(x + offsetX, y + offsetY, context.m_capStart.m_s, context.m_capStart.m_t);
    addPoint(nextX + offsetX, nextY + offsetY, context.m_capEnd.m_s, context.m_capEnd.m_t);
    if (isLast)
        addPoint(nextX + offsetX, nextY + offsetY, context.m_capEnd.m_s, context.m_capEnd.m_t);
}

void CGGRLineRenderer::setPointers(int stride, const float *vertices, const SGGRDrawContext &context)
{
    context.m_graphics->setVertexPointer(2, vertexType, stride, vertices);
    if (vertices) {
        int components = context.m_isPatterned || !context.m_graphics->hasShortVertices() ? 2 : context.m_textureKind;
        if (components)
            context.m_graphics->setTexturePointer(components, vertexType, stride, vertices + 2);
    }
}
