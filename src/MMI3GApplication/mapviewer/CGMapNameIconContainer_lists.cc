/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI18SGMapNameIconEntryEC1Ei=0x0929c120 _ZN7CHBListI18SGMapNameIconEntryE6insertEiiPKS0_=0x0929d00c _ZN7CHBListI19SGMapNameFaceVertexEC1Ei=0x0929ffdc */
#define MAPNAME_FILE "s_09a00a80"
#include "CGMapNameIconContainer.h"

struct SGMapNameFaceVertex {
    SGMapNameFaceVertex() : m_x(0), m_y(0), m_z(0) {}

    float m_x;
    float m_y;
    float m_z;
};

template <> void hbListCopy<SGMapNameIconEntry>(SGMapNameIconEntry *to, const SGMapNameIconEntry *from, int count) __asm__("FUN_0929cf84");
template CHBList<SGMapNameIconEntry>::CHBList(int capacity);
template void CHBList<SGMapNameIconEntry>::insert(int index, int count, const SGMapNameIconEntry *values);
template CHBList<SGMapNameFaceVertex>::CHBList(int capacity);
