/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZNK13CTileAccessor18getBasicAttributesEjR20STileBasicAttributes=0x09246a10 _ZNK13CTileAccessor7getFormEj=0x09246868 _ZNK13CTileAccessor14getDisplayNameEjjPvjPcPtPb=0x09246954 _ZNK13CTileAccessor20getExtendedAttributeEj=0x09246af0 _ZNK13CTileAccessor12getBoundingsEjR9STileRect=0x09246b74 _ZNK13CTileAccessor17getNumberOfPointsEj=0x09246c04 _ZNK13CTileAccessor9getPointsEjtjR15IPointsReceiver=0x09246c88 _ZNK13CTileAccessor12getTmcRangesEj=0x09246d24 _ZNK13CTileAccessor10readPointsEjtjtP10STilePoint=0x09246dc0 _ZN19CPointArrayReceiver8addPointEtiis=0x09246e7c _ZN19CPointArrayReceiver8addPointEtiit=0x09246eca _ZN19CPointArrayReceiver8addPointEtiist=0x09246f1a _ZN19CPointArrayReceiverC1EttP10STilePoint=0x09246da8 _ZTV19CPointArrayReceiver=0x099f1644 */
#include "CTileAccessor.h"

extern const CGnTraceContext traceForm __asm__("d_099f1918");
extern const CGnTraceContext traceDisplayName __asm__("d_099f1924");
extern const CGnTraceContext traceBasicAttributes __asm__("d_099f1930");
extern const CGnTraceContext traceExtendedAttribute __asm__("d_099f193c");
extern const CGnTraceContext traceBoundings __asm__("d_099f1948");
extern const CGnTraceContext traceNumberOfPoints __asm__("d_099f1954");
extern const CGnTraceContext tracePoints __asm__("d_099f1960");
extern const CGnTraceContext traceTmcRanges __asm__("d_099f196c");
extern const CGnTraceContext traceReadPoints __asm__("d_099f1978");
extern const char s_elementInRange[] __asm__("s_099f16ac");
extern const char s_elementInvalid[] __asm__("s_099f16d4");
extern const char s_pointsOrSize[] __asm__("s_099f18c8");
extern const char s_invalidArguments[] __asm__("s_099f18e8");

#define CHECK_ELEMENT_INDEX(context, line) \
    do { \
        if (elementIndex >= getNumberOfElements()) \
            GN_ASSERT(context, GnError, line, s_elementInRange,                      \
                      (s_elementInvalid, elementIndex, getNumberOfElements())); \
    } while (0)

int CTileAccessor::getForm(unsigned elementIndex) const
{
    CGnTraceScope trace(&traceForm);
    CHECK_ELEMENT_INDEX(&traceForm, 167);
    return 0;
}

int CTileAccessor::getDisplayName(unsigned elementIndex, unsigned, void *, unsigned size, char *name,
                                  unsigned short *type, bool *isLast) const
{
    CGnTraceScope trace(&traceDisplayName);
    CHECK_ELEMENT_INDEX(&traceDisplayName, 309);
    if ((name && size) + 0)
        *name = 0;
    if (isLast)
        *isLast = false;
    *type = 0;
    return 0;
}

void CTileAccessor::getBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const
{
    CGnTraceScope trace(&traceBasicAttributes);
    CHECK_ELEMENT_INDEX(&traceBasicAttributes, 346);
    attributes.clearCodes();
    attributes.clear(0);
}

int CTileAccessor::getExtendedAttribute(unsigned elementIndex) const
{
    CGnTraceScope trace(&traceExtendedAttribute);
    CHECK_ELEMENT_INDEX(&traceExtendedAttribute, 380);
    return 0;
}

void CTileAccessor::getBoundings(unsigned elementIndex, STileRect &rect) const
{
    CGnTraceScope trace(&traceBoundings);
    CHECK_ELEMENT_INDEX(&traceBoundings, 392);
    rect.clear();
}

unsigned CTileAccessor::getNumberOfPoints(unsigned elementIndex) const
{
    CGnTraceScope trace(&traceNumberOfPoints);
    CHECK_ELEMENT_INDEX(&traceNumberOfPoints, 404);
    return 0;
}

unsigned CTileAccessor::getPoints(unsigned elementIndex, unsigned short, unsigned, IPointsReceiver &) const
{
    CGnTraceScope trace(&tracePoints);
    CHECK_ELEMENT_INDEX(&tracePoints, 450);
    return 0;
}

unsigned CTileAccessor::getTmcRanges(unsigned elementIndex) const
{
    CGnTraceScope trace(&traceTmcRanges);
    CHECK_ELEMENT_INDEX(&traceTmcRanges, 477);
    return 0;
}

unsigned CTileAccessor::readPoints(unsigned elementIndex, unsigned short first, unsigned step, unsigned short size, STilePoint *points) const
{
    if (!points) {
        GN_LIGHT_ASSERT((points != 0) | (size == 0), &traceReadPoints, GnError, 424, s_pointsOrSize, (s_invalidArguments));
        return 0;
    }
    CPointArrayReceiver receiver(first, size, points);
    return getPoints(elementIndex, first, step, receiver);
}

CPointArrayReceiver::CPointArrayReceiver(unsigned short first, unsigned short size, STilePoint *points)
    : m_first(first), m_size(size), m_points(points)
{
}

int CPointArrayReceiver::addPoint(unsigned short index, int x, int y, short height)
{
    unsigned short position = index - m_first;
    if (position < m_size) {
        m_points[position].m_x = x;
        m_points[position].m_y = y;
        m_points[position].m_height = static_cast<signed char>(height);
        m_points[position].m_12 = 0;
        m_points[position].m_identifier = 0;
        return true;
    }
    return index < m_first;
}

int CPointArrayReceiver::addPoint(unsigned short index, int x, int y, unsigned short flags)
{
    unsigned short position = index - m_first;
    if (position < m_size) {
        m_points[position].m_x = x;
        m_points[position].m_y = y;
        m_points[position].m_height = 0;
        m_points[position].m_12 = static_cast<unsigned char>(flags);
        m_points[position].m_identifier = 0;
        return true;
    }
    return index < m_first;
}

int CPointArrayReceiver::addPoint(unsigned short index, int x, int y, short height, unsigned short identifier)
{
    unsigned short position = index - m_first;
    if (position < m_size) {
        m_points[position].m_x = x;
        m_points[position].m_y = y;
        m_points[position].m_height = static_cast<signed char>(height);
        m_points[position].m_12 = 0;
        m_points[position].m_identifier = identifier;
        return true;
    }
    return index < m_first;
}
