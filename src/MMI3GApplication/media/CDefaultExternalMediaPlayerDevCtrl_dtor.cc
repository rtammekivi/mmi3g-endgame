/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN34CDefaultExternalMediaPlayerDevCtrlD1Ev=0x085d1ac4 _ZTV34CDefaultExternalMediaPlayerDevCtrl=0x0958bde4 _ZN29CSGExternalMediaPlayerDevCtrlD2Ev=0x08f90bbc _ZdlPv=0x0807e414 */
#include "CSGExternalMediaPlayerDevCtrl.h"

#pragma interface

class CDefaultExternalMediaPlayerDevCtrl : public CSGExternalMediaPlayerDevCtrl {
public:
    CDefaultExternalMediaPlayerDevCtrl();
    virtual ~CDefaultExternalMediaPlayerDevCtrl();
};

CDefaultExternalMediaPlayerDevCtrl::~CDefaultExternalMediaPlayerDevCtrl()
{
}
