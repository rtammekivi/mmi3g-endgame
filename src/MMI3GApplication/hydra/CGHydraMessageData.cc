/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CGHydraMessageDataC1Ev=0x08c8a6c8 _ZN18CGHydraMessageDataC1ER16CHBMessageStream=0x08c8b08c _ZN7CHBListI11CGLayerInfoEC1Ev=0x08c87b04 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListI15SGElementHandleEC1Ev=0x080af630 _ZN7CHBListI13SGElementTextEC1Ev=0x08c89ae4 */
#include "CGHydraInterface.h"

CGHydraMessageData::CGHydraMessageData()
{
}

CGHydraMessageData::CGHydraMessageData(CHBMessageStream &stream)
{
    stream >> *this;
}
