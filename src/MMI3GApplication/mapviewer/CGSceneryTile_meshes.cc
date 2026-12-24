/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI14CGSceneryImageEC1Ev=0x0936b42c _ZN7CHBListI20CGSceneryScreenPointED1Ev=0x0936bab8 _ZN7CHBListI17CGSceneryBuildingED1Ev=0x0936bb4c _ZN7CHBListI13CGSceneryMeshED1Ev=0x0936d178 _ZdaPv=0x0807e79c _ZN13CGSceneryAreaC1Ev=0x080bbd60 _ZN17CGSceneryOutlinesD1Ev=0x0936baf4 _ZN17CGSceneryRangeMapD1Ev=0x0936d100 _ZN7CHBListI15CGSceneryNormalED1Ev=0x0936a45c _ZN7CHBListI15CGSceneryVertexED1Ev=0x0936a4ac _ZN7CHBListI26CGSceneryTextureCoordinateED1Ev=0x0936a484 _ZN16CGSceneryOutlineC1Ev=0x0936bba4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryGeometry.h"

template <> CHBList<CGSceneryNormal>::~CHBList();
template <> CHBList<CGSceneryTextureCoordinate>::~CHBList();
template <> CHBList<CGSceneryVertex>::~CHBList();
template <> CHBList<CGSceneryScreenPoint>::CHBList();

template CHBList<CGSceneryImage>::CHBList();
template CHBList<CGSceneryScreenPoint>::~CHBList();
template CHBList<CGSceneryBuilding>::~CHBList();
template CHBList<CGSceneryMesh>::~CHBList();
