/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CGClientTileLayerD2Ev=0x08c869d8 _ZN16CGEmptyTileLayer11descriptionEv=0x09262bc4 _ZGVZN16CGEmptyTileLayer11descriptionEvE6source=0x09d838e0 _ZZN16CGEmptyTileLayer11descriptionEvE6source=0x09d839b4 _ZGVZN16CGEmptyTileLayer11descriptionEvE11description=0x09d838d8 _ZZN16CGEmptyTileLayer11descriptionEvE11description=0x09d83a1c _ZN17CGClientTileLayerC2Ev=0x08c867e0 _ZTV18CGEmptyLayerSource=0x099f92d4 _ZN18CGLayerDescriptionC1ERK17CGClientTileLayer=0x092643b4 atexit=0x0804bfac __tcf_0=0x09262b84 __tcf_1=0x09262ba8 _ZN18CGLayerDescriptionD1Ev=0x09264380 */
#pragma interface

#include "CGCollector.h"

class CGClientTileLayer {
public:
    CGClientTileLayer();
    virtual ~CGClientTileLayer();

private:
    char m_layer[100];
};

class CGEmptyLayerSource : public CGClientTileLayer {
public:
    virtual ~CGEmptyLayerSource() {}
};

class CGEmptyTileLayer : public IGTileLayer {
public:
    virtual const CGLayerDescription *description();
};

const CGLayerDescription *CGEmptyTileLayer::description()
{
    static CGEmptyLayerSource source;
    static CGLayerDescription description(source);
    return &description;
}
