/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN23CGResourceAdministratorC1EP13CGHydraServer=0x080b3f58 _ZN23CGResourceAdministratorD2Ev=0x080b3f68 _ZN23CGResourceAdministratorD0Ev=0x080b3f88 _ZTV23CGResourceAdministrator=0x093ddcdc _ZdlPv=0x0807e414 */
#include "CGFileResourceAdministrator.h"

CGResourceAdministrator::CGResourceAdministrator(CGHydraServer *server) : m_server(server)
{
    CGnTraceNull trace;
}

CGResourceAdministrator::~CGResourceAdministrator()
{
    CGnTraceNull trace;
}

void CGResourceAdministrator::destroy()
{
    CGnTraceNull trace;
    delete this;
}
