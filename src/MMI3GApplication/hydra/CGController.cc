/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZTV12CGController=0x099f1554 _ZN12CGControllerC2EP13CGHydraServer=0x0924669c _ZN12CGControllerD2Ev=0x092466b0 _ZN12CGControllerD0Ev=0x092466d8 _ZN12CGController7destroyEv=0x092466f8 _ZN12CGController26requestGetContainersInAreaEiijRK7CHBListI7SGPointE=0x0924672c _ZN12CGController25requestGetSingleContainerEiijy=0x09246744 _ZN12CGController28requestGetMultipleContainersEiij7CHBListIyE=0x0924675c _ZN12CGController36requestGetExtendedElementInformationERKiRKjRKyS1_RK7CHBListItE=0x092467a0 _ZdlPv=0x0807e414 */
#include "CGController.h"

template <> CHBList<unsigned long long>::~CHBList();

CGController::CGController(CGHydraServer *server) : m_server(server), m_changed(false)
{
    CGnTraceNull trace;
}

CGController::~CGController()
{
    CGnTraceNull trace;
    m_changed = false;
}

void CGController::destroy()
{
    CGnTraceNull trace;
    delete this;
}

void CGController::requestGetContainersInArea(int token, int, unsigned, const CHBList<SGPoint> &)
{
    CGnTraceNull trace;
    m_server->errorGetContainersInArea(token);
}

void CGController::requestGetSingleContainer(int token, int, unsigned, unsigned long long)
{
    CGnTraceNull trace;
    m_server->errorGetSingleContainer(token);
}

void CGController::requestGetMultipleContainers(int token, int, unsigned, CHBList<unsigned long long>)
{
    CGnTraceNull trace;
    m_server->errorGetMultipleContainers(token);
}

void CGController::requestGetExtendedElementInformation(const int &, const unsigned &, const unsigned long long &,
                                                        const int &, const CHBList<unsigned short> &)
{
    CGnTraceNull trace;
    m_server->rejectRequest(0x80000007);
}
