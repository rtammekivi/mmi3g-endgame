/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIP11CG2DOverlayEixEi=0x09308258 atexit=0x0804bfac _ZN13CGGRTransformC2Ev=0x08d59844 __tcf_0=0x093079ec _ZGVZN14CG25DRenderer212drawOverlaysEvE8identity=0x09d8a240 _ZZN14CG25DRenderer212drawOverlaysEvE8identity=0x09d8a248 */
#include "CG25DRenderer2.h"
#include "CGGRTransform.h"

class CGIdentityTransform : public CGGRTransform {
public:
    ~CGIdentityTransform() {}
};

static inline int either(const int &a, const int &b)
{
    return a || b;
}

int CG25DRenderer2::drawOverlays()
{
    int isDrawn = 0;
    int count = m_target.m_overlays.count();
    for (int i = 0; i < count; i++) {
        CG2DOverlay *overlay = m_target.m_overlays[i];
        if (overlay) {
            static CGIdentityTransform identity;
            isDrawn = either(isDrawn, overlay->draw(identity, m_context.graphics(), (CGSurfaceQnx *)m_context.m_device));
        }
    }
    return isDrawn;
}
