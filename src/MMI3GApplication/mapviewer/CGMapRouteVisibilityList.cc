/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN7CHBListI20CGMapRouteVisibilityEC1ERKS1_=0x08dcb8f8 _Z10hbListCopyI20CGMapRouteVisibilityEvPT_PKS1_i=0x08118b94 _ZN20CGMapRouteVisibilityC1Ev=0x08d669cc _ZN20CGMapRouteVisibilityC1ERKS_=0x08d669e4 */
#include "CHBList.h"

class CGMapRouteVisibility {
public:
    CGMapRouteVisibility();
    CGMapRouteVisibility(const CGMapRouteVisibility &other);

private:
    int m_type;
    int m_isVisible;
    int m_isZoomable;
};

template CHBList<CGMapRouteVisibility>::CHBList(const CHBList &other);
