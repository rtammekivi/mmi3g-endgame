/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CHeapFreeObjectC1Ev=0x080b8990 _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZTV15CHeapFreeObject=0x093df7cc */
#include "CHeapObject.h"

CHeapFreeObject::CHeapFreeObject() : CHeapObject(0, 0)
{
    m_time = 0;
}
