/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN12CtemicGcfRefC1Ev=0x08fd14a8 */
#include "CtemicBthsApi.h"

CtemicGcfRef *CtemicGcfRef::copy(CtemicGcfRef *source)
{
    CtemicGcfRef *ref = 0;
    if (source) {
        CtemicGcfRef *from = source->self();
        if (from) {
            ref = new CtemicGcfRef();
            if (from->gcf())
                ref->setGcf(from->gcf());
        }
    }
    return ref;
}
