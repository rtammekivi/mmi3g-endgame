/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CSwdlTimerD1Ev=0x086ed054 _ZN12CASWDLTestMDD0Ev=0x0863518c _ZN12CASWDLTestMDD1Ev=0x086352f0 _ZN17CSwdlStringVectorD1Ev=0x0860caa4 _ZN17CSwdlTimerHandlerD2Ev=0x080857fc _ZN18CSGOnOffClientBaseD2Ev=0x08769b7c _ZN24CSPSwdlDevCtrlClientBaseD2Ev=0x086c0778 _ZN26CSGMediaDetectorClientBaseD2Ev=0x08fb705c _ZN7CHBListI11CSwdlMediumED1Ev=0x083d093c _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CASWDLTestMD=0x095ae620 _ZThn72_N12CASWDLTestMDD0Ev=0x08635150 _ZThn72_N12CASWDLTestMDD1Ev=0x086352b4 _ZThn84_N12CASWDLTestMDD0Ev=0x08635144 _ZThn84_N12CASWDLTestMDD1Ev=0x086352a8 _ZdlPv=0x0807e414 */
#include "CASWDLTestMD.h"

extern int testMDRunning __asm__("d_09a38444");

CASWDLTestMD::~CASWDLTestMD()
{
    testMDRunning = 0;
}
