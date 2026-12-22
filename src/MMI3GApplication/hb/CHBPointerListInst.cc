/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI19CHBAttachedListenerE6removeEii=0x08087f38 _ZN7CHBListI18CHBAttachedServiceE6removeEii=0x0808bfd4 _ZN7CHBListI17CHBAttachedDeviceE7squeezeEv=0x0808d7e0 _Z10hbListCopyI17CHBAttachedDeviceEvPT_PKS1_i=0x0805ed48 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBList.h"

struct CHBAttachedListener {
    CHBAttachedListener &operator=(const CHBAttachedListener &other) __asm__("FUN_08065a48");

    void *m_listener;
};

struct CHBAttachedService {
    CHBAttachedService &operator=(const CHBAttachedService &other) __asm__("FUN_0808b660");

    void *m_service;
};

struct CHBAttachedDevice {
    void *m_device;
};

template void CHBList<CHBAttachedListener>::remove(int first, int last);
template void CHBList<CHBAttachedService>::remove(int first, int last);
template void CHBList<CHBAttachedDevice>::squeeze();
