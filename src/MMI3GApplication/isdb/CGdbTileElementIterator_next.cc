/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CBlockIteratorC1EPKvj=0x080b625e */
#include "CGdbTileElement.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceHeadByte __asm__("d_098202c0");
extern const CGnTraceContext traceAreaHeadByte __asm__("d_098202cc");
extern const CGnTraceContext traceAttributeOffset __asm__("d_098202d8");
extern const CGnTraceContext traceAreaPoints __asm__("d_098202e4");
extern const CGnTraceContext traceAreaBounds __asm__("d_098202f0");
extern const CGnTraceContext traceLineHeadByte __asm__("d_098202fc");
extern const CGnTraceContext traceLinePoints __asm__("d_09820308");
extern const CGnTraceContext traceLineBounds __asm__("d_09820314");
extern const CGnTraceContext traceSymbolBounds __asm__("d_09820320");
extern const CGnTraceContext traceForm __asm__("d_0982032c");
extern const char s_false[] __asm__("s_098200a0");
extern const char s_defaultCase[] __asm__("s_098200a8");
extern const char s_headByte[] __asm__("s_098200c0");
extern const char s_headByteTooLarge[] __asm__("s_098200d0");
extern const char s_attributeOffset[] __asm__("s_098200e0");
extern const char s_invalidOffset[] __asm__("s_098200f0");
extern const char s_pointAmount[] __asm__("s_09820100");
extern const char s_emptyPolygon[] __asm__("s_09820114");
extern const char s_bounds[] __asm__("s_0982012c");
extern const char s_unknownBounds[] __asm__("s_0982013c");
extern const char s_invalidHeadByte[] __asm__("s_09820158");
extern const char s_emptyLine[] __asm__("s_0982016c");
extern const char s_nextFailed[] __asm__("s_09820180");

static inline const CGdbTileElementData &getTileData(const CGdbElementBagPointer &bag)
{
    return ((CGdbTileElementBag *)bag.m_object)->m_data;
}

int CGdbTileElementIterator::next()
{
    enum { FormArea, FormLine, FormSymbol };

    if (m_remaining <= 0) {
        m_index = -1;
        return 0;
    }
    if (!m_bag.isValid())
        return 0;
    m_remaining--;
    m_index++;
    unsigned char head = readUInt8();
    while (head & 0x80) {
        switch (head & 0xe0) {
        case 0xa0: {
            int step = head & 0x1f;
            if (step == 0)
                m_type = readUInt16();
            else if (step < 16)
                m_type += step;
            else
                m_type += step - 32;
            break;
        }
        case 0xc0:
            m_lastForm = head & 15;
            break;
        case 0xe0:
            switch (head) {
            case 0xe0:
                m_scale = readChar();
                break;
            case 0xe1:
                m_minimum = readChar();
                break;
            case 0xe2:
                m_maximum = readChar();
                break;
            case 0xe3:
                m_attribute = readUInt16();
                break;
            default:
                return 0;
            }
            break;
        default:
            GN_LIGHT_ASSERT(false, &traceHeadByte, GnWarning, 320, s_false, (s_defaultCase));
            return 0;
        }
        head = readUInt8();
    }
    m_form = m_lastForm;
    m_dataOffset = ((CGdbTileElementBag *)m_bag.m_object)->getPosition(m_data);
    switch (m_form) {
    case FormArea: {
        GN_LIGHT_ASSERT(head < 128, &traceAreaHeadByte, GnError, 348, s_headByte, (s_headByteTooLarge));
        switch (head & 3) {
        case 0:
            m_name = m_lastName;
            break;
        case 1:
            m_name = 0x3ffff;
            break;
        case 2:
            m_name = m_lastName + (short)readUInt16();
            break;
        case 3:
            m_name = readUInt32();
            break;
        }
        m_lastName = m_name;
        int type = 0;
        switch (head & 12) {
        case 0:
            type = m_lastType;
            break;
        case 4: {
            int offset = readUInt8();
            GN_LIGHT_ASSERT(offset >= 0, &traceAttributeOffset, GnError, 397, s_attributeOffset, (s_invalidOffset));
            const unsigned char *types = getTileData(m_bag).getTexts();
            if (types) {
                CBlockIterator iterator(types, 0);
                iterator.advance(offset * 4);
                type = iterator.readUInt32();
            }
            break;
        }
        case 8: {
            int offset = readUInt16();
            GN_LIGHT_ASSERT(offset >= 0, &traceAttributeOffset, GnError, 397, s_attributeOffset, (s_invalidOffset));
            const unsigned char *types = getTileData(m_bag).getTexts();
            if (types) {
                CBlockIterator iterator(types, 0);
                iterator.advance(offset * 4);
                type = iterator.readUInt32();
            }
            break;
        }
        case 12:
            type = readUInt32();
            break;
        }
        m_24 = type;
        m_lastType = type;
        m_areaAttributes.set(type);
        int pointAmount = head >> 4 & 7;
        if (pointAmount == 1) {
            pointAmount = readUInt8();
            if (pointAmount == 255)
                pointAmount = readUInt16();
        }
        m_pointAmount = pointAmount;
        GN_LIGHT_ASSERT(m_pointAmount > 0, &traceAreaPoints, GnError, 430, s_pointAmount, (s_emptyPolygon));
        m_pointStart = 0;
        m_points.open(0);
        m_elementStart = m_data;
        m_geometry.setPoints(CGdbTileGeometry::TypeArea, getElementOffset(), m_pointAmount, 0, 0, m_areaAttributes.m_bit6);
        m_data += m_geometry.getSize();
        m_geometryType = 0;
        if (m_geometry.isWithoutBounds() == true)
            m_geometry.calculateBounds();
        const TGdbTileBounds &bounds = m_geometry.m_bounds;
        GN_LIGHT_ASSERT(!bounds.isNull(), &traceAreaBounds, GnError, 453, s_bounds, (s_unknownBounds));
        m_left = bounds.m_lowerLeft.m_x;
        m_bottom = bounds.m_lowerLeft.m_y;
        m_right = bounds.m_upperRight.m_x;
        m_top = bounds.m_upperRight.m_y;
        return 1;
    }
    case FormLine: {
        GN_LIGHT_ASSERT(head < 128, &traceLineHeadByte, GnError, 473, s_headByte, (s_invalidHeadByte));
        switch (head & 3) {
        case 0:
            m_name = m_lastName;
            break;
        case 1:
            m_name = 0x3ffff;
            break;
        case 2:
            m_name = m_lastName + (short)readUInt16();
            break;
        case 3:
            m_name = readUInt32();
            break;
        }
        m_lastName = m_name;
        int type = 0;
        switch (head & 12) {
        case 0:
            type = m_lastType;
            break;
        case 4: {
            CBlockIterator iterator(getTileData(m_bag).getTexts(), 0);
            iterator.advance(readUInt8() * 4);
            type = iterator.readUInt32();
            break;
        }
        case 8: {
            CBlockIterator iterator(getTileData(m_bag).getTexts(), 0);
            iterator.advance(readUInt16() * 4);
            type = iterator.readUInt32();
            break;
        }
        case 12:
            type = readUInt32();
            break;
        }
        m_24 = type;
        m_lastType = type;
        m_lineAttributes.set(type);
        int pointAmount = 0;
        switch (head & 0x30) {
        case 0:
            pointAmount = 2;
            break;
        case 0x10:
            pointAmount = 3;
            break;
        case 0x20:
            pointAmount = 4;
            break;
        case 0x30:
            pointAmount = readUInt8();
            if (pointAmount == 255)
                pointAmount = readUInt16();
            break;
        }
        m_pointAmount = pointAmount;
        GN_LIGHT_ASSERT(m_pointAmount > 0, &traceLinePoints, GnError, 548, s_pointAmount, (s_emptyLine));
        if (head >> 6 & 1)
            m_pointStart = m_data;
        else
            m_pointStart = 0;
        m_points.setData(m_pointStart);
        m_points.readHeader();
        m_data += m_points.getSize();
        m_elementStart = m_data;
        m_geometry.setPoints(CGdbTileGeometry::TypeLine, getElementOffset(), m_pointAmount, m_lineAttributes.m_geometry, m_lineAttributes.m_bit30, 0);
        m_data += m_geometry.getSize();
        if (m_geometry.isWithoutBounds() == true)
            m_geometry.calculateBounds();
        const TGdbTileBounds &bounds = m_geometry.m_bounds;
        GN_LIGHT_ASSERT(!bounds.isNull(), &traceLineBounds, GnError, 578, s_bounds, (s_unknownBounds));
        m_left = bounds.m_lowerLeft.m_x;
        m_bottom = bounds.m_lowerLeft.m_y;
        m_right = bounds.m_upperRight.m_x;
        m_top = bounds.m_upperRight.m_y;
        m_x = 0;
        m_y = 0;
        if (m_lineAttributes.m_geometry)
            m_geometryType = m_geometry.getAverageAngle();
        else
            m_geometryType = 0;
        return 1;
    }
    case FormSymbol: {
        int type = head & 63;
        if (type == 62)
            type = readUInt8();
        else if (type == 63)
            type = readUInt16();
        else if (type == 61)
            type = readUInt24();
        m_24 = type;
        m_lastType = type;
        m_symbolAttributes.set(type);
        m_name = readUInt32();
        m_pointStart = 0;
        m_points.setData(0);
        m_elementStart = m_data;
        m_pointAmount = 1;
        m_elementStart = m_data;
        m_geometry.setPoints(CGdbTileGeometry::TypeSymbol, getElementOffset(), 1, 0, 0, 0);
        m_data += m_geometry.getSize();
        if (m_geometry.isWithoutBounds() == true)
            m_geometry.calculateBounds();
        const TGdbTileBounds &bounds = m_geometry.m_bounds;
        GN_LIGHT_ASSERT(!bounds.isNull(), &traceSymbolBounds, GnError, 680, s_bounds, (s_unknownBounds));
        m_left = bounds.m_lowerLeft.m_x;
        m_bottom = bounds.m_lowerLeft.m_y;
        m_right = bounds.m_upperRight.m_x;
        m_top = bounds.m_upperRight.m_y;
        m_geometryType = 0;
        readSymbol();
        return 1;
    }
    }
    GN_LIGHT_ASSERT(false, &traceForm, GnError, 699, s_false, (s_nextFailed));
    m_remaining = 0;
    return 0;
}
