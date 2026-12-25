/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI9CGGRValueEC1Ev=0x09321c80 _ZN7CHBListI9CGGRValueED1Ev=0x09321ca4 _ZN7CHBListI9CGGRValueEixEi=0x09321d10 _ZNK7CHBListI11CShortPointEixEi=0x09321cdc _ZN7CHBListI9CGGRValueE6insertEiiPKS0_=0x09321d94 sqrtf=0x08049788 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGRLineRenderer.h"
#include "CGColor.h"
#include "CGMapLineStyles.h"
#include "CHBTrace.h"

extern template class CHBList<CGGRValue>;
extern template class CHBList<CShortPoint>;

enum {
    GL_LINES = 1,
    GL_LINE_LOOP = 2,
    GL_LINE_STRIP = 3,
    GL_TRIANGLES = 4,
    GL_TRIANGLE_STRIP = 5,
    PointSize = 2 * sizeof(float)
};

extern const int vertexType __asm__("d_09a0a360");
extern const CHBTraceInfo traceDraw __asm__("d_09d8a600");
extern const char textFile[] __asm__("d_09a0e25c");
extern const char textNotImplemented[] __asm__("d_09a0e278");

class CGPrimitiveLineRenderer {
public:
    void draw(const SGGRLinePoints &line, const SGMapLineEnd &shape, CGGRValue scale, CGGRGraphics *graphics) const __asm__("FUN_09321ed4");
};

struct SGGRValuePoint {
    SGGRValuePoint() {}
    SGGRValuePoint(const CGGRValue &x, const CGGRValue &y) : m_x(x), m_y(y) {}
    SGGRValuePoint(const SGGRValuePoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~SGGRValuePoint() {}
    SGGRValuePoint &operator=(const SGGRValuePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    CGGRValue x() const { return m_x; }
    CGGRValue y() const { return m_y; }
    void setX(const CGGRValue &x) { m_x = x; }
    void setY(const CGGRValue &y) { m_y = y; }
    SGGRValuePoint &operator+=(const SGGRValuePoint &other)
    {
        m_x = x() + other.x();
        m_y = y() + other.y();
        return *this;
    }

    CGGRValue m_x;
    CGGRValue m_y;
};

static inline SGGRValuePoint operator-(const SGGRValuePoint &a, const SGGRValuePoint &b)
{
    return SGGRValuePoint(a.m_x - b.m_x, a.m_y - b.m_y);
}

static inline int operator!=(const SGGRValuePoint &a, const SGGRValuePoint &b)
{
    return a.m_x != b.m_x || a.m_y != b.m_y;
}

static inline const SGGRLinePoint &pointOf(const SGGRLinePoints &line, unsigned index)
{
    if (index >= line.m_count)
        hbAssertFailed(314, textFile);
    return line.m_points[index];
}

static inline CGGRValue lengthOf(const CGGRValue &x, const CGGRValue &y)
{
    return CGGRValue(sqrtf(x.value() * x.value() + y.value() * y.value()));
}

static inline int largestOf(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

static inline void addValue(CHBList<CGGRValue> &values, const CGGRValue &value)
{
    values.insert(values.count(), 1, &value);
}

static inline void addShape(CHBList<CGGRValue> &vertices, const CShortPoint *points, int count, const SGGRValuePoint &position, const CGGRValue &x, const CGGRValue &y)
{
    if (points) {
        for (int i = 0; i < count; i++) {
            addValue(vertices, position.x() + CGGRValue(points[i].m_x) * y + CGGRValue(points[i].m_y) * x);
            addValue(vertices, position.y() - CGGRValue(points[i].m_x) * x + CGGRValue(points[i].m_y) * y);
        }
    }
}

static inline void advance(CGGRValue &offset, CGGRValue &distance, SGGRValuePoint &position, const CGGRValue &size, const SGGRValuePoint &step)
{
    offset += size;
    distance += size;
    position += step;
}

void CGPrimitiveLineRenderer::draw(const SGGRLinePoints &line, const SGMapLineEnd &shape, CGGRValue scale, CGGRGraphics *const graphics) const
{
    CHBTrace trace(&traceDraw);
    if (line.m_count > 1 && shape.m_size > 0 && shape.m_range.count() > 0) {
        CShortPoint from = shape.m_range[0];
        CShortPoint to = shape.m_range[0];
        for (int i = 1; i < shape.m_range.count(); i++) {
            short x = shape.m_range[i].m_x;
            short y = shape.m_range[i].m_y;
            if (x < from.m_x)
                from.m_x = x;
            if (y < from.m_y)
                from.m_y = y;
            if (to.m_x < x)
                to.m_x = x;
            if (to.m_y < y)
                to.m_y = y;
        }
        CShortPoint extent(to.m_x - from.m_x, to.m_y - from.m_y);
        CGGRValue largest(largestOf(extent.m_x, extent.m_y));
        CGGRValue ratio = CGGRValue(0.5f) / (largest > CGGRValue(0) ? largest : CGGRValue(1));
        int count = shape.m_range.count();
        CHBList<CGGRValue> vertices;
        const CShortPoint *points = &shape.m_range[0];
        CGGRValue size = CGGRValue(shape.m_size) * scale;
        CGGRValue offset = size / CGGRValue(2);
        SGGRValuePoint position(CGGRValue(pointOf(line, 0).m_x), CGGRValue(pointOf(line, 0).m_y));
        SGGRValuePoint next(CGGRValue(pointOf(line, 1).m_x), CGGRValue(pointOf(line, 1).m_y));
        int remaining = shape.m_flags.m_value[0];
        CGGRValue drawn = offset;
        CGGRValue travelled(0);
        int hasBorder = ((const CGColor *)&shape.m_4)->alpha() != 0;
        SGGRValuePoint delta = next - position;
        SGGRValuePoint deltas[3] = { delta, delta, delta };
        for (unsigned i = 1; i < line.m_count; i++) {
            SGGRValuePoint following = next;
            deltas[0] = deltas[1];
            deltas[1] = deltas[2];
            if (i + 1 < line.m_count) {
                following = SGGRValuePoint(CGGRValue(pointOf(line, i + 1).m_x), CGGRValue(pointOf(line, i + 1).m_y));
                deltas[2] = following - next;
            }
            if (next != position) {
                const SGGRValuePoint &course = deltas[1];
                CGGRValue length = lengthOf(course.x(), course.y());
                travelled += length;
                if (remaining) {
                    CGGRValue directionX = course.x() / length;
                    CGGRValue directionY = course.y() / length;
                    SGGRValuePoint step(directionX * size, directionY * size);
                    CGGRValue x = directionX * scale;
                    CGGRValue y = directionY * scale;
                    position.m_x = position.x() + directionX * offset;
                    position.m_y = position.y() + directionY * offset;
                    if (length > offset) {
                        while (remaining && largest > offset) {
                            CGGRValue part = offset * ratio + CGGRValue(0.5f);
                            CGGRValue mixedX = (CGGRValue(1) - part) * deltas[0].x() + part * course.x();
                            CGGRValue mixedY = (CGGRValue(1) - part) * deltas[0].y() + part * course.y();
                            CGGRValue factor = scale / lengthOf(mixedX, mixedY);
                            CGGRValue normalX = mixedX * factor;
                            CGGRValue normalY = mixedY * factor;
                            addShape(vertices, points, count, position, normalX, normalY);
                            advance(offset, drawn, position, size, step);
                            remaining--;
                        }
                        while (remaining && length - largest > offset) {
                            addShape(vertices, points, count, position, x, y);
                            advance(offset, drawn, position, size, step);
                            remaining--;
                        }
                        while (remaining && offset < length) {
                            CGGRValue part = (length - offset) * ratio + CGGRValue(0.5f);
                            CGGRValue mixedX = (CGGRValue(1) - part) * deltas[2].x() + part * course.x();
                            CGGRValue mixedY = (CGGRValue(1) - part) * deltas[2].y() + part * course.y();
                            CGGRValue factor = scale / lengthOf(mixedX, mixedY);
                            CGGRValue normalX = mixedX * factor;
                            CGGRValue normalY = mixedY * factor;
                            addShape(vertices, points, count, position, normalX, normalY);
                            advance(offset, drawn, position, size, step);
                            remaining--;
                        }
                    }
                    offset -= length;
                }
            }
            position = next;
            next = following;
        }
        remaining = shape.m_flags.m_value[1];
        if (remaining > 0) {
            unsigned last = line.m_count - 1;
            offset = size / CGGRValue(2);
            position.m_x = CGGRValue(pointOf(line, last).m_x);
            position.m_y = CGGRValue(pointOf(line, last).m_y);
            CGGRValue overlap = drawn - travelled + size;
            CGGRValue limit(0);
            for (int i = last - 1; i >= 0; i--) {
                next.setX(CGGRValue(pointOf(line, i).m_x));
                next.setY(CGGRValue(pointOf(line, i).m_y));
                if (next != position) {
                    SGGRValuePoint delta = next - position;
                    CGGRValue squareX = delta.x() * delta.x();
                    CGGRValue squareY = delta.y() * delta.y();
                    CGGRValue square = squareX + squareY;
                    CGGRValue length(sqrtf(square.value()));
                    CGGRValue directionX = delta.m_x / length;
                    CGGRValue directionY = delta.m_y / length;
                    SGGRValuePoint step(directionX * size, directionY * size);
                    CGGRValue x = directionX * scale;
                    CGGRValue y = directionY * scale;
                    position.m_x = position.x() + directionX * offset;
                    position.m_y = position.y() + directionY * offset;
                    while (remaining && offset < length && overlap < limit) {
                        addShape(vertices, points, count, position, -x, -y);
                        advance(offset, overlap, position, size, step);
                        remaining--;
                    }
                    if (!remaining || overlap > limit)
                        break;
                    offset -= length;
                }
                position = next;
            }
        }
        if (vertices.count()) {
            const CGGRValue *values = &vertices[0];
            graphics->setVertexPointer(2, vertexType, 0, values);
            graphics->setColor(*(const CGColor *)&shape.m_id);
            if (shape.m_width == GL_TRIANGLE_STRIP) {
                for (int i = 0; i <= vertices.count() / 2 - count; i += count)
                    graphics->draw(shape.m_width, i, count);
            } else
                graphics->draw(shape.m_width, 0, vertices.count() / 2);
            if (hasBorder) {
                switch (shape.m_width) {
                case GL_TRIANGLES:
                    graphics->setColor(*(const CGColor *)&shape.m_4);
                    for (int i = 0; i <= vertices.count() / 2 - count; i += count)
                        graphics->draw(GL_LINE_LOOP, i, count);
                    break;
                case GL_TRIANGLE_STRIP:
                    if (vertices.count() > 2) {
                        int i;
                        graphics->setColor(*(const CGColor *)&shape.m_4);
                        for (i = 0; i <= vertices.count() / 2 - count; i += count) {
                            graphics->draw(GL_LINES, i, 2);
                            graphics->draw(GL_LINES, i + count - 2, 2);
                        }
                        values = &vertices[0];
                        graphics->setVertexPointer(2, vertexType, 2 * PointSize, values);
                        for (i = 0; i <= vertices.count() / 2 - count; i += count)
                            graphics->draw(GL_LINE_STRIP, (i + 1) / 2, (i + count + 1) / 2 - (i + 1) / 2);
                        values = &vertices[2];
                        graphics->setVertexPointer(2, vertexType, 2 * PointSize, values);
                        for (i = 0; i <= vertices.count() / 2 - count; i += count)
                            graphics->draw(GL_LINE_STRIP, i / 2, (i + count) / 2 - i / 2);
                    }
                    break;
                }
            }
        }
    } else
        trace.warning(textNotImplemented);
}
