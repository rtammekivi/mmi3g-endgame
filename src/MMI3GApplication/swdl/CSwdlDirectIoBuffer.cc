/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN19CSwdlDirectIoBufferC1Ev=0x0864c48c */
#include "CASWDLFileCopy.h"

CSwdlDirectIoBuffer::CSwdlDirectIoBuffer() : m_blocks(0), m_address(0), m_physicalAddress(0), m_isMapped(0) {}
