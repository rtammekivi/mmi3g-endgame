/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGHydraTaskD2Ev=0x080b3c60 _ZN27CGGdbGetSingleContainerTaskD1Ev=0x08c97d4c _ZN27CGGdbGetSingleContainerTaskD0Ev=0x08c97d7c _ZTV27CGGdbGetSingleContainerTask=0x09810090 _ZdlPv=0x0807e414 */
#pragma interface
#include "CGHydraScope.h"

class CGHydraTask {
public:
    virtual ~CGHydraTask();

private:
    int m_state;
    void *m_server;
};

class CGGdbGetSingleContainerTask : public CGHydraTask {
public:
    virtual ~CGGdbGetSingleContainerTask();

private:
    int m_controller;
    int m_layer;
    int m_level;
    long long m_container;
    int m_size;
    int m_result;
};

CGGdbGetSingleContainerTask::~CGGdbGetSingleContainerTask()
{
    CGHydraScope scope;
    m_controller = 0;
    m_layer = 0;
    m_level = 0;
    m_container = 0;
    m_size = 0;
    m_result = 0;
}
