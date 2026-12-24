/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CNavTreeReaderC1EPKhiiiiP15CNavTreeVisitor=0x08f3e984 memset=0x0804b7cc */
#include "CNavTreeReader.h"

extern "C" void *memset(void *target, int value, unsigned int size);

static inline int swapped(int value)
{
    __asm__("swap.b %0,%0" : "+r"(value));
    __asm__("swap.w %0,%0" : "+r"(value));
    __asm__("swap.b %0,%0" : "+r"(value));
    return value;
}

CNavTreeReader::CNavTreeReader(const unsigned char *data, int x, int y, int width, int height, CNavTreeVisitor *visitor)
{
    setData(0);
    m_visitor = 0;
    memset(&m_area, 0, sizeof(m_area));
    m_x = 0;
    m_y = 0;
    m_quadrantEnd = 0;
    m_childEnd = 0;
    m_pointEnd = 0;
    m_namesOffset = 0;
    m_stack.init();
    init(data, x, y, width, height, visitor);
}

int SNavTreeArea::overlaps(const SNavTreeArea &other) const
{
    const int x = other.m_x;
    const int y = other.m_y;
    const int right = x + other.m_width;
    const int bottom = y + other.m_height;

    if (!(right > m_x))
        return false;
    if (!(bottom > m_y))
        return false;
    if (!(m_x + m_width > x))
        return false;
    return m_y + m_height > y;
}

int CNavTreeStack::current(SNavTreePosition &position)
{
    if (m_size > 0 && m_depth < m_size) {
        position = m_positions[m_depth];
        return 1;
    }
    return 0;
}

int CNavTreeStack::push(const SNavTreePosition &position)
{
    if (m_depth > 15)
        return 0;
    m_positions[m_depth] = position;
    m_size = ++m_depth;
    return 1;
}

int CNavTreeReader::select(const SNavTreeState &state, unsigned offset)
{
    if (!offset)
        return 0;
    if (offset < m_quadrantEnd)
        return selectQuadrant(state, offset);
    if (offset < m_childEnd)
        return selectChild(state, offset);
    return selectPoint(state, offset);
}

int CNavTreeReader::find()
{
    if (!m_visitor)
        return 0;
    SNavTreeState root;
    root.m_offsetWidth = 2;
    root.m_valueWidth = m_data[34];
    root.m_area.m_x = swapped(*(const int *)(m_data + 36));
    root.m_area.m_y = swapped(*(const int *)(m_data + 40));
    root.m_area.m_width = swapped(*(const int *)(m_data + 44));
    root.m_area.m_height = swapped(*(const int *)(m_data + 48));
    if (!overlaps(root))
        return 0;
    unsigned offset = swapped(*(const int *)(m_data + 52));
    m_stack.rewind();
    return select(root, offset);
}
