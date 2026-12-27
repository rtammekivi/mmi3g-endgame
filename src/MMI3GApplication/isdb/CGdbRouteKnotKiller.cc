/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: sqrt=0x08048dcc fabs=0x08048d78 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 _ZN19CGdbRouteKnotKillerC1EiijPK19CGdbRawRoutePointerPP20TGdbRouteContentLinejRK18TGdbRouteRectanglei=0x08cba878 */
#include "CGdbRouteKnotKiller.h"
#include "CGnTrace.h"

double getSquareRoot(double value) __asm__("sqrt");
double getAbsolute(double value) __asm__("fabs");
extern const float s_tolerances[] __asm__("d_09a5a6e8");

extern const CGnTraceContext traceGetCoordinates __asm__("d_0982262c");
extern const CGnTraceContext traceGetLine __asm__("d_09822638");
extern const CGnTraceContext traceSlimRoute __asm__("d_09822644");
extern const char s_indexPointCount[] __asm__("s_09822444");
extern const char s_indexOutOfRange[] __asm__("s_09822458");
extern const char s_indexMNumberOfLines[] __asm__("s_09822504");
extern const char s_lineNull[] __asm__("s_098225bc");
extern const char s_canNotGetRouteContentLineAtIndex[] __asm__("s_098225cc");

static inline int isPresent(const void *data) { return data != 0; }

double CGdbRouteKnotKiller::getScaledDistance(const double &distance) const
{
    CGnTraceNull trace;
    double meters = 800.0;
    return meters / m_scale * distance;
}

double CGdbRouteKnotKiller::getDistance(const TGdbRawRouteVector *point, const TGdbRawRouteVector *first,
                                        const TGdbRawRouteVector *last) const
{
    CGnTraceNull trace;
    double firstX = first->m_x;
    double firstY = first->m_y;
    double lastX = last->m_x;
    double lastY = last->m_y;
    double x = point->m_x;
    double y = point->m_y;
    return getAbsolute(((firstY - lastY) * x + (lastX - firstX) * y + (firstX * lastY - lastX * firstY)) /
                getSquareRoot((lastX - firstX) * (lastX - firstX) + (lastY - firstY) * (lastY - firstY)));
}

int CGdbRouteKnotKiller::getPointCount(const TGdbRouteContentLine *line) const
{
    CGnTraceNull trace;
    return getEnd(line) - line->m_start;
}

int CGdbRouteKnotKiller::getCoordinates(const TGdbRouteContentLine *line, unsigned index, TGdbRawRouteVector *point) const
{
    CGnTraceScope trace(&traceGetCoordinates);
    unsigned pointCount = (*m_route)->m_data.getVectorAmount();
    if (index >= pointCount)
        GN_ASSERT(&traceGetCoordinates, GnError, 498, s_indexPointCount, (s_indexOutOfRange));
    int isValid = 0;
    unsigned position = line->m_start + index;
    if (position < pointCount) {
        const TGdbRawRouteVector &vector = (*m_route)->m_data.getVector(position);
        point->m_twid = vector.m_twid;
        point->m_x = vector.m_x;
        point->m_y = vector.m_y;
        isValid = 1;
    }
    return isValid;
}

int CGdbRouteKnotKiller::isInside(const TGdbRawRouteVector *point) const
{
    CGnTraceNull trace;
    int isInside = 0;
    if (point->m_x >= m_rectangle.m_left && point->m_x <= m_rectangle.m_right && point->m_y >= m_rectangle.m_bottom &&
        point->m_y <= m_rectangle.m_top)
        isInside = 1;
    return isInside;
}

int CGdbRouteKnotKiller::isUsed(unsigned index, const TGdbRouteContentLine *line) const
{
    CGnTraceNull trace;
    TGdbRawRouteVector current;
    TGdbRawRouteVector previous;
    TGdbRawRouteVector next;
    unsigned pointCount = getPointCount(line);
    if (index)
        getCoordinates(line, index - 1, &previous);
    if (index < pointCount)
        getCoordinates(line, index, &current);
    else if (index < pointCount - 1)
        getCoordinates(line, index + 1, &next);
    return 1;
}

void CGdbRouteKnotKiller::findRange(const TGdbRouteContentLine *line, int *first, int *last) const
{
    int pointCount = getPointCount(line);
    TGdbRawRouteVector point;
    int i;
    for (i = 0; i <= pointCount; i++) {
        getCoordinates(line, i, &point);
        if (isInside(&point)) {
            *first = i;
            break;
        }
    }
    if (*first)
        (*first)--;
    *last = *first;
    for (i = pointCount; i >= 0; i--) {
        getCoordinates(line, i, &point);
        if (isInside(&point)) {
            *last = i;
            break;
        }
    }
    if ((unsigned)*last < (unsigned)pointCount)
        (*last)++;
}

float CGdbRouteKnotKiller::getTolerance(unsigned scale) const
{
    int index = 6;
    if (scale < 12500000)
        index = 5;
    if (scale < 2010000)
        index = 4;
    if (scale < 750000)
        index = 3;
    if (scale < 350000)
        index = 2;
    if (scale < 150000)
        index = 1;
    if (scale < 30000)
        index = 0;
    return s_tolerances[index];
}

TGdbRouteContentLine *CGdbRouteKnotKiller::getLine(unsigned index) const
{
    CGnTraceScope trace(&traceGetLine);
    TGdbRouteContentLine *line = 0;
    if (index >= m_numberOfLines)
        GN_ASSERT(&traceGetLine, GnError, 436, s_indexMNumberOfLines, (s_indexOutOfRange));
    if (index < m_numberOfLines)
        line = &(*m_lines)[index];
    return line;
}

unsigned short CGdbRouteKnotKiller::getTwid(const TGdbRawRouteVector *point) const
{
    CGnTraceNull trace;
    return getGdbTwid(point->m_x, point->m_y, 0);
}

void CGdbRouteKnotKiller::slimPart(TGdbRouteContentLine *&line, unsigned first, unsigned last, double tolerance, TGdbRawRouteVector *point)
{
    CGnTraceNull trace;
    TGdbRawRouteVector firstPoint;
    TGdbRawRouteVector lastPoint;
    TGdbRawRouteVector current;
    getCoordinates(line, first, &firstPoint);
    getCoordinates(line, last, &lastPoint);
    if (isUsed(first, line)) {
        if (point->m_x != firstPoint.m_x && point->m_y != firstPoint.m_y) {
            line->m_level = getTwid(&firstPoint) - line->m_twid + 1;
            *point = firstPoint;
        }
    }
    double longest = 0.0;
    unsigned position = 0;
    for (unsigned i = first + 1; i < last; i++) {
        if (getCoordinates(line, i, &current) != 1)
            return;
        double distance = getDistance(&current, &firstPoint, &lastPoint);
        if (distance > longest) {
            longest = distance;
            position = i;
        }
    }
    if (getScaledDistance(longest) > tolerance) {
        slimPart(line, first, position, tolerance, point);
        slimPart(line, position, last, tolerance, point);
    } else {
        line->m_level = getTwid(&lastPoint) - line->m_twid + 1;
        *point = lastPoint;
    }
    if (isUsed(last, line)) {
        if (point->m_x != lastPoint.m_x && point->m_y != lastPoint.m_y) {
            line->m_level = getTwid(&lastPoint) - line->m_twid + 1;
            *point = lastPoint;
        }
    }
}

void CGdbRouteKnotKiller::slimLine(TGdbRouteContentLine *&line)
{
    CGnTraceNull trace;
    unsigned pointCount = getPointCount(line);
    if (pointCount > 4) {
        TGdbRawRouteVector point;
        int first = 0;
        int last = 0;
        findRange(line, &first, &last);
        getCoordinates(line, first, &point);
        line->m_state = TGdbRouteContentLine::StateSlimmed;
        line->m_twid = getTwid(&point);
        line->m_level = 1;
        getCoordinates(line, first + 1, &point);
        line->m_level = getTwid(&point) - line->m_twid + 1;
        slimPart(line, first + 2, last - 2, getTolerance(m_scale), &point);
        getCoordinates(line, last - 1, &point);
        line->m_level = getTwid(&point) - line->m_twid + 1;
        getCoordinates(line, last, &point);
        line->m_level = getTwid(&point) - line->m_twid + 1;
    }
}

int CGdbRouteKnotKiller::slimRoute()
{
    int amount = 0;
    CGnTraceScope trace(&traceSlimRoute);
    for (unsigned i = 0; i < m_numberOfLines; i++) {
        TGdbRouteContentLine *line = getLine(i);
        getPointCount(line);
        if (!line)
            GN_ASSERT(&traceSlimRoute, GnError, 406, s_lineNull, (s_canNotGetRouteContentLineAtIndex, i));
        if (line && line->m_state == TGdbRouteContentLine::StateUnknown) {
            CGnTraceNull null;
            slimLine(line);
            amount += line->m_level;
        }
    }
    return amount;
}

CGdbRouteKnotKiller::CGdbRouteKnotKiller(int mode, int level, unsigned scale, const CGdbRawRoutePointer *route, TGdbRouteContentLine **lines, unsigned numberOfLines, const TGdbRouteRectangle &rectangle, int flags)
{
    while (0)
        CGnTraceNull();
    m_level = level;
    m_route = route;
    m_mode = mode;
    m_scale = scale;
    m_lines = lines;
    m_numberOfLines = numberOfLines;
    m_rectangle = rectangle;
    m_flags = flags;
}
