/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN27CNavDeviceLocationInputCtrl12processEventERK10CMostEvent=0x081c2b84 _ZN27CNavDeviceLocationInputCtrl8onUpdateERK14SNCUpdateEvent=0x081c1e9c */
#include "CNavDeviceLocationInputCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75fb4");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75fc0");
extern const char unexpectedUpdateId[] __asm__("s_0940c768");
extern const char unhandledResponse[] __asm__("s_0940c914");
extern const char unimplementedPreload[] __asm__("s_0940ca0c");
extern const char unexpectedFunction[] __asm__("s_0940caec");
extern const char unexpectedReason[] __asm__("s_0940cb28");
extern const char handleSelectionCriteriaDescriptionLog[] __asm__("s_0940c7a4");
extern const char handleSelectionCriteriaLog[] __asm__("s_0940c7c8");
extern const char handleLocationDescriptionTransformLog[] __asm__("s_0940c7e0");
extern const char handleValueCountGetLog[] __asm__("s_0940c804");
extern const char handleValueListGetLog[] __asm__("s_0940c818");
extern const char handleValueSpellGetLog[] __asm__("s_0940c82c");
extern const char handleValueDetailGetLog[] __asm__("s_0940c840");
extern const char handleTryBestMatchLog[] __asm__("s_0940c858");
extern const char handleTryBestMatchPlusLog[] __asm__("s_0940c86c");
extern const char handleSDS_PrepareListLog[] __asm__("s_0940c884");
extern const char handleSDS_ReleaseListLog[] __asm__("s_0940c89c");
extern const char handleSDS_GetListInfoLog[] __asm__("s_0940c8b4");
extern const char handleSDS_TranslateListLog[] __asm__("s_0940c8cc");
extern const char updateValueListGetStatusLog[] __asm__("s_0940c8e4");
extern const char handleSendMOSTErrorLog[] __asm__("s_0940c900");
extern const char requestSelectionCriteriaDescriptionLog[] __asm__("s_0940c95c");
extern const char requestSelectionCriteriaLog[] __asm__("s_0940c980");
extern const char requestLocationDescriptionTransformLog[] __asm__("s_0940c998");
extern const char requestValueCountGetLog[] __asm__("s_0940c9bc");
extern const char requestValueListGetLog[] __asm__("s_0940c9d0");
extern const char requestValueSpellGetLog[] __asm__("s_0940c9e4");
extern const char requestValueDetailGetLog[] __asm__("s_0940c9f8");
extern const char requestTryBestMatchLog[] __asm__("s_0940ca58");
extern const char requestTryBestMatchPlusLog[] __asm__("s_0940ca70");
extern const char requestSDS_PrepareListLog[] __asm__("s_0940ca8c");
extern const char requestSDS_ReleaseListLog[] __asm__("s_0940caa4");
extern const char requestSDS_GetListInfoLog[] __asm__("s_0940cabc");
extern const char requestSDS_TranslateListLog[] __asm__("s_0940cad4");

int CNavDeviceLocationInputCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    switch (event.m_message.m_functionId) {
    case 1104:
        m_log.info(2, requestSelectionCriteriaDescriptionLog);
        requestSelectionCriteriaDescription(handle);
        break;
    case 593:
        m_log.info(2, requestSelectionCriteriaLog);
        requestSelectionCriteria(handle);
        break;
    case 1106:
        m_log.info(2, requestLocationDescriptionTransformLog);
        requestLocationDescriptionTransform(handle);
        break;
    case 595:
        m_log.info(2, requestValueCountGetLog);
        requestValueCountGet(handle);
        break;
    case 596:
        m_log.info(2, requestValueListGetLog);
        requestValueListGet(handle);
        break;
    case 597:
        m_log.info(2, requestValueSpellGetLog);
        requestValueSpellGet(handle);
        break;
    case 1110:
        m_log.info(2, requestValueDetailGetLog);
        requestValueDetailGet(handle);
        break;
    case 3922:
        trace.info(unimplementedPreload, event.m_message.m_functionId);
        break;
    case 3570:
        m_log.info(2, requestTryBestMatchLog);
        requestTryBestMatch(handle);
        break;
    case 3571:
        m_log.info(2, requestTryBestMatchPlusLog);
        requestTryBestMatchPlus(handle);
        break;
    case 3872:
        m_log.info(2, requestSDS_PrepareListLog);
        requestSDS_PrepareList(handle);
        break;
    case 3873:
        m_log.info(2, requestSDS_ReleaseListLog);
        requestSDS_ReleaseList(handle);
        break;
    case 3874:
        m_log.info(2, requestSDS_GetListInfoLog);
        requestSDS_GetListInfo(handle);
        break;
    case 3875:
        m_log.info(2, requestSDS_TranslateListLog);
        requestSDS_TranslateList(handle);
        break;
    default:
        trace.info(unexpectedFunction, event.m_message.m_functionId);
        break;
    }
    return 0;
}

void CNavDeviceLocationInputCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.error(unexpectedUpdateId);
        break;
    case 0x80000000:
        handleSelectionCriteriaDescription(update);
        m_log.info(2, handleSelectionCriteriaDescriptionLog);
        break;
    case 0x80000001:
        handleSelectionCriteria(update);
        m_log.info(2, handleSelectionCriteriaLog);
        break;
    case 0x80000002:
        handleLocationDescriptionTransform(update);
        m_log.info(2, handleLocationDescriptionTransformLog);
        break;
    case 0x80000003:
        handleValueCountGet(update);
        m_log.info(2, handleValueCountGetLog);
        break;
    case 0x80000004:
        handleValueListGet(update);
        m_log.info(2, handleValueListGetLog);
        break;
    case 0x80000005:
        handleValueSpellGet(update);
        m_log.info(2, handleValueSpellGetLog);
        break;
    case 0x80000006:
        handleValueDetailGet(update);
        m_log.info(2, handleValueDetailGetLog);
        break;
    case 0x80000007:
        handleTryBestMatch(update);
        m_log.info(2, handleTryBestMatchLog);
        break;
    case 0x8000000d:
        handleTryBestMatchPlus(update);
        m_log.info(2, handleTryBestMatchPlusLog);
        break;
    case 0x80000009:
        handleSDS_PrepareList(update);
        m_log.info(2, handleSDS_PrepareListLog);
        break;
    case 0x8000000a:
        handleSDS_ReleaseList(update);
        m_log.info(2, handleSDS_ReleaseListLog);
        break;
    case 0x8000000b:
        handleSDS_GetListInfo(update);
        m_log.info(2, handleSDS_GetListInfoLog);
        break;
    case 0x8000000c:
        handleSDS_TranslateList(update);
        m_log.info(2, handleSDS_TranslateListLog);
        break;
    case 0xc0000001:
        updateValueListGetStatus(update);
        m_log.info(2, updateValueListGetStatusLog);
        break;
    case 0x80000008:
        handleSendMOSTError(update);
        m_log.info(2, handleSendMOSTErrorLog);
        break;
    default:
        m_log.info(2, unhandledResponse);
        break;
    }
}

void CNavDeviceLocationInputCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    int reason = event.m_message.m_opType;
    switch (reason) {
    case 12:
        onConnected();
        break;
    case 13:
        onDisconnected();
        break;
    case 8:
    case 11:
        onCommand(event);
        break;
    default:
        trace.error(unexpectedReason);
        break;
    case 14:
        break;
    }
}
