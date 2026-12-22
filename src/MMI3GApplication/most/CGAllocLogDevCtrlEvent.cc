/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CGAllocLogDevCtrl.h"


void CGAllocLogDevCtrl::handleEvent(const CLogDevEvent &event)
{
    switch (event.m_reason) {
    case REASON_RESULT:
        switch (event.m_function) {
        case FUNCTION_ALLOCATE:
            processAllocateResult(event);
            break;
        case FUNCTION_DEALLOCATE:
            processDeallocateResult(event);
            break;
        case FUNCTION_EXT_ALLOCATE:
            processExtAllocateResult(event);
            break;
        case FUNCTION_EXT_DEALLOCATE:
            processExtDeallocateResult(event);
            break;
        default:
            processEvent(event);
            break;
        }
        break;
    case REASON_TIMEOUT:
        switch (event.m_function) {
        case FUNCTION_ALLOCATE:
            processAllocateTimeout(event);
            break;
        case FUNCTION_DEALLOCATE:
            processDeallocateTimeout(event);
            break;
        case FUNCTION_EXT_ALLOCATE:
            processExtAllocateTimeout(event);
            break;
        case FUNCTION_EXT_DEALLOCATE:
            processExtDeallocateTimeout(event);
            break;
        default:
            processEvent(event);
            break;
        }
        break;
    case REASON_ERROR:
        switch (event.m_function) {
        case FUNCTION_ALLOCATE:
            processAllocateError(event);
            break;
        case FUNCTION_DEALLOCATE:
            processDeallocateError(event);
            break;
        case FUNCTION_EXT_ALLOCATE:
            processExtAllocateError(event);
            break;
        case FUNCTION_EXT_DEALLOCATE:
            processExtDeallocateError(event);
            break;
        default:
            processEvent(event);
            break;
        }
        break;
    default:
        processEvent(event);
        break;
    }
}
