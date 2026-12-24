/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN17CGCityVisibleSpotC1Ev=0x09362788 _Z10hbListCopyI17CGCityVisibleSpotEvPT_PKS1_i=0x09363e20 _ZN7CHBListI17CGCityVisibleSpotE6resizeEiRKS0_=0x09363ff8 _ZN14CGCitySpotHintC1Ev=0x093c5544 _ZN17CGCityVisibleSpotC1ERK18CGCitySpotPosition=0x093627dc _ZN18CGCitySpotPositionC1Ev=0x0931b208 _ZN7CHBListI17CGCityVisibleSpotE7reserveEi=0x09363f38 _ZN7CHBListI17CGCityVisibleSpotEixEi=0x093630a8 _ZNK7CHBListI17CGCityVisibleSpotEixEi=0x09363118 _ZNK7CHBListI18CGCitySpotPositionEixEi=0x093630e0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#define CGCITYVISIBLESPOTS_RESERVE
#include "CGCityModelRendererBase.h"

template <> void hbListCopy(CGCityVisibleSpot *to, const CGCityVisibleSpot *from, int count);

template void CHBList<CGCityVisibleSpot>::reserve(int capacity);
