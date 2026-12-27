#include "swdl/CSwdlFlashWorker.hpp"
#include "swdl/THBWorkerStarter.hpp"

HBOSTypes::ThreadContextID CSwdlFlashParam::start(char const* pThreadName)
{
    return THBWorkerStarter<CSwdlFlashWorker, CSwdlFlashParam>::start(*this, pThreadName);
}
