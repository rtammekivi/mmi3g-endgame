/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN12CPDMSDevCtrlC1Ev=0x085c02d0 _ZN12CPDMSDevCtrlD1Ev=0x085c053c _ZN12CPDMSDevCtrlD0Ev=0x085c077c _ZTV12CPDMSDevCtrl=0x0957c318 _ZN17CSPDMSDevCtrlBaseC2EP13CPDMSDatabase=0x08314aa8 _ZN17CSPDMSDevCtrlBaseD2Ev=0x0830cf28 _ZN13CPDMSDatabaseC1Ev=0x085c0d20 _Znwj=0x0807e738 _ZN13CPDMSDatabasenwEj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CPDMSDevCtrl.h"

CPDMSDevCtrl::CPDMSDevCtrl() : CSPDMSDevCtrlBase(new CPDMSDatabase)
{
}

CPDMSDevCtrl::~CPDMSDevCtrl()
{
}
