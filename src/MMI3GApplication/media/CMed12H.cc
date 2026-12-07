/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R0879d8ccD1Ev=0x0879d884 _ZN9R0879d8ccD2Ev=0x0879d884 _ZN7CHBListI9R0879d8ccED1Ev=0x0879d8cc */
#include "CHBList.h"

struct R0879d8cc {
    char m_pad[32];
    ~R0879d8cc();
};

template CHBList<R0879d8cc>::~CHBList();
