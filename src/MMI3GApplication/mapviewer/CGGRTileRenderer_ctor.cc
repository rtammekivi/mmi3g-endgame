/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CGGRTileRendererC1Ev=0x092b2fbc _ZN8CGGRListI8CGGRTileEC2Ei=0x08072908 _ZN13CGGRTransformC1Ev=0x08d59844 _ZN16CGGRLineRendererC1Ev=0x092b37d4 _ZN15CGGRTileJobHeapC1Ev=0x092b205c */
#include "CGGRTileRenderer.h"

CGGRTileRenderer::CGGRTileRenderer() : m_scale(1.0f), m_noTexture(0), m_firstLayer(0), m_lastLayer(0)
{
}
