/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
#include "CHRINode.h"

CHRINodeWithWay &CHRINodeWithWay::operator=(const CHRINodeWithWay &other)
{
    CHRINode::operator=(other);
    m_way = other.m_way;
    m_isVisible = other.m_isVisible;
    return *this;
}
