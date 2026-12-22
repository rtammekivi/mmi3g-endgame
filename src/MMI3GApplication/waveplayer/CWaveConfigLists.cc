/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN17CWaveDeviceConfigC1Ev=0x085432d4 _Z10hbListCopyI17CWaveDeviceConfigEvPT_PKS1_i=0x08543470 _ZN7CHBListI17CWaveDeviceConfigE7squeezeEv=0x085445b4 _ZN18CWaveHWConfigEntryC1Ev=0x08545700 _ZN18CWaveHWConfigEntryD1Ev=0x08544696 _Z10hbListCopyI18CWaveHWConfigEntryEvPT_PKS1_i=0x08545c70 _ZN7CHBListI18CWaveHWConfigEntryE7squeezeEv=0x08545fd0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGWavePlayerConfig.h"

template <> void hbListCopy<CWaveDeviceConfig>(CWaveDeviceConfig *dst, const CWaveDeviceConfig *src, int n);
template void CHBList<CWaveDeviceConfig>::squeeze();

template <> void hbListCopy<CWaveHWConfigEntry>(CWaveHWConfigEntry *dst, const CWaveHWConfigEntry *src, int n);
template void CHBList<CWaveHWConfigEntry>::squeeze();
