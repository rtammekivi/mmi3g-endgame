/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CDSIControllerD2Ev=0x086f9ad8 _ZN19CMMI3GDSIControllerD1Ev=0x0805db9c _ZTV19CMMI3GDSIController=0x093cb150 _ZdlPv=0x0807e414 */
#pragma interface
#include "CDSIController.h"

class CMMI3GDSIController : public CDSIController {
public:
    virtual ~CMMI3GDSIController();
};

CMMI3GDSIController::~CMMI3GDSIController()
{
}
