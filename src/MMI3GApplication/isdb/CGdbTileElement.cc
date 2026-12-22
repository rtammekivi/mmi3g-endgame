/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN14CBlockIteratorC2EPKvj=0x080b6258 _ZN18TGdbLineAttributesC1Ev=0x08cb3ca4 _ZN18TGdbAreaAttributesC1Ev=0x08cb3cf8 _ZN16CGdbTileGeometryC1Ev=0x092534ac _ZN21CGdbTilePointIteratorC1Ev=0x09252224 _ZN23CGdbTileElementIteratorC1ERK21CGdbElementBagPointer=0x08cb4b04 _ZN13CGdbTileEntryC1Ev=0x08cb3ab0 */
#include "CGdbTileElement.h"
#include "CGdbCluster.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceTileElementIterator __asm__("d_09820338");
extern const char s_kachel[] __asm__("s_098201f4");
extern const char s_tileNotInitialised[] __asm__("s_098201fc");

CGdbTileEntry::CGdbTileEntry()
    : m_id(-1), m_level(0), m_x(0), m_y(0), m_layer(0), m_isExternal(0), m_offset(0), m_size(0)
{
}

void CGdbTileEntry::set(const CGdbTileEntry &other)
{
    m_id = other.m_id;
    m_level = other.m_level;
    m_x = other.m_x;
    m_y = other.m_y;
    m_layer = other.m_layer;
    m_isExternal = other.m_isExternal;
    m_offset = other.m_offset;
    m_size = other.m_size;
}

void TGdbLineAttributes::set(unsigned value)
{
    m_category = value;
    m_class = value >> 6;
    m_direction = value >> 9;
    m_bit11 = value >> 11;
    m_bit12 = value >> 12;
    m_bit13 = value >> 13;
    m_bit14 = value >> 14;
    m_geometry = value >> 15;
    m_bits17 = value >> 17;
    m_bits20 = value >> 20;
    m_bit23 = value >> 23;
    m_bit24 = value >> 24;
    m_bits25 = value >> 25;
    m_bits27 = value >> 27;
    m_bit29 = value >> 29;
    m_bit30 = value >> 30;
    m_reserved = 0;
}

void TGdbAreaAttributes::set(unsigned value)
{
    m_category = value;
    m_bit6 = value >> 6;
    m_bit7 = value >> 7;
    m_bits8 = value >> 8;
    m_reserved = 0;
}

CGdbTileElementIterator::CGdbTileElementIterator(const CGdbElementBagPointer &bag)
    : CBlockIterator(0, 0), m_bag(bag), m_remaining(0)
{
    CGnTraceScope trace(&traceTileElementIterator);
    m_index = -1;
    if (!bag.isValid())
        GN_ASSERT(&traceTileElementIterator, GnError, 74, s_kachel, (s_tileNotInitialised));
    if (bag.isValid())
        m_geometry.open(&((CGdbTileElementBag *)bag.m_object)->m_data);
    else
        m_geometry.close();
    initialize();
}

int CGdbTileElementIterator::isValid() const
{
    return m_index >= 0 && m_remaining >= 0;
}

int CGdbTileElementIterator::getElementOffset() const
{
    if (!isValid())
        return 0;
    if (!m_elementStart || !m_bag.isValid())
        return 0;
    return m_elementStart - ((CGdbTileElementBag *)m_bag.m_object)->m_data.getElements();
}

int CGdbTileElementIterator::getInfo(TGdbElementInfo &info) const
{
    if (!isValid())
        return 0;
    info.m_form = m_form;
    info.m_scale = m_scale;
    info.m_minimum = m_minimum;
    info.m_maximum = m_maximum;
    info.m_attribute = m_attribute;
    info.m_name = m_name == 0x3ffff ? -1 : m_name;
    info.m_elementOffset = getElementOffset();
    if (m_pointStart)
        info.m_pointOffset = m_pointStart - ((CGdbTileElementBag *)m_bag.m_object)->m_data.getElements();
    else
        info.m_pointOffset = -1;
    info.m_index = m_index;
    info.m_type = m_24;
    info.m_pointAmount = m_pointAmount;
    info.setGeometry(*(const short *)&m_geometryType);
    info.setBounds(m_left, m_bottom, m_right, m_top);
    return 1;
}

int CGdbTileElementIterator::readSymbol()
{
    CGdbTileGeometry &geometry = m_geometry;
    int x;
    int y;
    if (!geometry.getNextPoint(x, y))
        return 0;
    m_pointAmount = geometry.m_pointAmount - geometry.m_pointIndex - 1;
    m_x = x;
    m_y = y;
    m_angle = geometry.m_angle;
    m_width = geometry.m_width;
    m_height = geometry.m_height;
    return 1;
}
