/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CGMapPrimitiveSizeC1ERKS_=0x092788f0 */
#include "CGMapStyleTMCMarker.h"

CGMapPrimitiveSize::CGMapPrimitiveSize(const CGMapPrimitiveSize &other) : m_width(other.m_width), m_height(other.m_height)
{
}
