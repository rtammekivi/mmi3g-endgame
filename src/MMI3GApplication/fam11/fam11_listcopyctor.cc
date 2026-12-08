/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI9E0861f144EC1ERKS1_=0x0861f144 _Z10hbListCopyI9E0861f144EvPT_PKS1_i=0x0861ef44 _ZN9E0861f144C1Ev=0x0907b3f8 _ZN9E0861f144C1ERKS_=0x0907b44c _ZN7CHBListI9E08635404EC1ERKS1_=0x08635404 _Z10hbListCopyI9E08635404EvPT_PKS1_i=0x0860eb30 _ZN9E08635404C1Ev=0x08609ac0 _ZN9E08635404C1ERKS_=0x08609b84 _ZN7CHBListI9E08648424EC1ERKS1_=0x08648424 _Z10hbListCopyI9E08648424EvPT_PKS1_i=0x08648208 _ZN9E08648424C1Ev=0x086df27c _ZN9E08648424C1ERKS_=0x08626318 */
#include "CHBList.h"

struct E0861f144 {
    E0861f144();
    E0861f144(const E0861f144 &o);
    ~E0861f144();
    char m_d[8];
};

template CHBList<E0861f144>::CHBList(const CHBList &other);

struct E08635404 {
    E08635404();
    E08635404(const E08635404 &o);
    ~E08635404();
    char m_d[12];
};

template CHBList<E08635404>::CHBList(const CHBList &other);

struct E08648424 {
    E08648424();
    E08648424(const E08648424 &o);
    ~E08648424();
    char m_d[80];
};

template CHBList<E08648424>::CHBList(const CHBList &other);

