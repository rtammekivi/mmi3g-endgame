/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN7CHBListI9E0916d250EC1ERKS1_=0x0916d250 _Z10hbListCopyI9E0916d250EvPT_PKS1_i=0x088b8e18 _ZN9E0916d250C1Ev=0x09077094 _ZN7CHBListI9E091b8358EC1ERKS1_=0x091b8358 _Z10hbListCopyI9E091b8358EvPT_PKS1_i=0x089a62d8 _ZN9E091b8358C1Ev=0x0907c4b8 _ZN7CHBListI9E091ba610EC1ERKS1_=0x091ba610 _Z10hbListCopyI9E091ba610EvPT_PKS1_i=0x089a6874 _ZN9E091ba610C1Ev=0x0907c540 */
#include "CHBList.h"

struct E0916d250 {
    E0916d250();
    int m_a, m_b;
};

template CHBList<E0916d250>::CHBList(const CHBList &other);

struct E091b8358 {
    E091b8358();
    int m_a, m_b;
};

template CHBList<E091b8358>::CHBList(const CHBList &other);

struct E091ba610 {
    E091ba610();
    int m_a, m_b;
};

template CHBList<E091ba610>::CHBList(const CHBList &other);
