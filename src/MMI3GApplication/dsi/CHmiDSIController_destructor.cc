/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CHmiDSIController=0x093cb150 _ZN14CDSIControllerD2Ev=0x086f9ad8 _ZN17CHmiDSIControllerD1Ev=0x0805db9c _ZN17CHmiDSIControllerD0Ev=0x0805dbe8 _ZdlPv=0x0807e414 */
#pragma interface

#include "CDSIController.h"

class CHmiDSIController : public CDSIController {
public:
    CHmiDSIController();
    virtual ~CHmiDSIController();
};

CHmiDSIController::~CHmiDSIController()
{
}
