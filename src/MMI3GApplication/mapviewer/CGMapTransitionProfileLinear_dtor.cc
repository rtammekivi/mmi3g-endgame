/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN22CGMapTransitionProfileD2Ev=0x0935f744 _ZN28CGMapTransitionProfileLinearD1Ev=0x0935f420 _ZTV28CGMapTransitionProfileLinear=0x09a17090 */
#pragma interface

class CGMapTransitionProfile {
public:
    virtual ~CGMapTransitionProfile();
};

class CGMapTransitionProfileLinear : public CGMapTransitionProfile {
public:
    virtual ~CGMapTransitionProfileLinear();
};

CGMapTransitionProfileLinear::~CGMapTransitionProfileLinear()
{
}
