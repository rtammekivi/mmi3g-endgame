/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN26CSGTmcDataClientClientBaseC2EPv=0x080ef2e0 _ZN26CSGTmcDataClientClientBaseD2Ev=0x080ef34c _ZN8CTmcTaskC2EP16CTmcSharedMemoryiPS_=0x080f92b0 _ZN8CTmcTaskD2Ev=0x080f9368 _ZN16CTmcDataListenerD2Ev=0x080d2f20 _ZN25CGTmcShmDevCtrlDataClientC1ERK9CHBStringP16CGTmcDataHandlerP16CTmcSharedMemory=0x080e2d6c _ZN25CGTmcShmDevCtrlDataClientD1Ev=0x080e2e14 _ZN25CGTmcShmDevCtrlDataClientD0Ev=0x080e2e90 _ZTV25CGTmcShmDevCtrlDataClient=0x093e4560 _ZTV16CTmcDataListener=0x093e2408 */
#include "CGTmcShmDevCtrlDataClient.h"

enum { ATTRIBUTE_REFRESH = 0xc0000000, ALL_RESPONSES = 0x80000000 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_093e4630");

void CSGTmcDataClientClientBase::memInit(int address, int length, int pid, const CHBString &path, int offset)
{
    if (!m_broker)
        hbAssertFailed(239, s_file);
    else
        m_broker->memInit(address, length, pid, path, offset);
}

CGTmcShmDevCtrlDataClient::CGTmcShmDevCtrlDataClient(const CHBString &name, CGTmcDataHandler *dataHandler,
                                                     CTmcSharedMemory *memory)
    : CSGTmcDataClientClientBase((void *)name.c_str()), CTmcTask(memory, -1, 0), m_dataHandler(dataHandler)
{
    registerClient();
    request(ALL_RESPONSES, true);
    request(ATTRIBUTE_REFRESH, true);
}

CGTmcShmDevCtrlDataClient::~CGTmcShmDevCtrlDataClient()
{
    m_dataHandler = 0;
}

void CGTmcShmDevCtrlDataClient::memInit(const int &address, const int &length, const int &pid, const CHBString &path,
                                        const int &offset)
{
    CSGTmcDataClientClientBase::memInit(address, length, pid, path, offset);
    CTmcTask::memInit(address, length, pid, path, offset);
}
