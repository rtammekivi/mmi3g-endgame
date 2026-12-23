/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 __movstrSI12_i4=0x0804d180 _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c */
#include "CHBList.h"

struct SGBrunnelVertex {
    SGBrunnelVertex() : m_x(0), m_y(0), m_z(0) {}

    float m_x;
    float m_y;
    float m_z;
};

template <> void hbListCopy<SGBrunnelVertex>(SGBrunnelVertex *to, const SGBrunnelVertex *from, int count) __asm__("FUN_092a640c");
template CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
