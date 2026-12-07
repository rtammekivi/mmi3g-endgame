/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 memset=0x0804b7cc _ZN7CHBListI9R087774f4EC1Ei=0x087774f4 _ZN7CHBListI9R087775b0EC1ERKS1_=0x087775b0 _Z10hbListCopyI9R087775b0EvPT_PKS1_i=0x08777534 */
#include "CHBList.h"

struct R087774f4 {
    char m_d[12];
};

struct R087775b0 {
    char m_d[24];
};


template <> CHBList<R087774f4>::CHBList(int capacity) : m_data((hbListInit(this, capacity), new R087774f4[m_capacity])), m_default() {}
template CHBList<R087775b0>::CHBList(const CHBList &other);
