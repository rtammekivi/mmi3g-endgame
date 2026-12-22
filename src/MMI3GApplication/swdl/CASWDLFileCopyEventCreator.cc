/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN18CASWDLFileCopyInfoC1Ev=0x08640b4c _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZTV26CASWDLFileCopyEventCreator=0x095b1a14 */
#include "CASWDLFileCopyEvent.h"

CASWDLFileCopyEventCreator::CASWDLFileCopyEventCreator(int kind) : m_kind(kind), m_progress(-1), m_failed(0), m_error(0) {}
