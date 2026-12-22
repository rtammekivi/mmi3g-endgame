/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */
#include "CNavDeviceLocationInputCtrl.h"

extern const CHBTraceInfo handleErrorTrace __asm__("d_09a75f9c");
extern const CHBTraceInfo paramErrorTrace __asm__("d_09a75fa8");
extern const char sendErrorLog[] __asm__("s_0940c6fc");
extern const char handleErrorText[] __asm__("s_0940c738");
extern const char paramErrorText[] __asm__("s_0940c92c");

void CNavDeviceLocationInputCtrl::updateValueListGetStatus(const SNCUpdate &)
{
    const CValueListGetStatus &status = m_proxy->m_status;
    m_device.responseValueListStatus(status.m_state, status.m_type, status.m_list, status.m_count, status.m_flags);
}

void CNavDeviceLocationInputCtrl::handleSelectionCriteriaDescription(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseSelectionCriteriaDescription(handle, m_proxy->m_description);
}

void CNavDeviceLocationInputCtrl::handleSelectionCriteria(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseSelectionCriteria(handle, m_proxy->m_criteria[0]);
}

void CNavDeviceLocationInputCtrl::handleLocationDescriptionTransform(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseLocationDescriptionTransform(handle, m_proxy->m_transformed[0]);
}

void CNavDeviceLocationInputCtrl::handleValueCountGet(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseValueCount(handle, m_proxy->m_valueCount, m_proxy->m_valueCountState);
}

static inline void responseValueList(CNavExDeviceLocationInput &device, const CMostHandle &handle, const unsigned char &state, const int &count, const int &values, const int &flags)
{
    device.responseValueList(handle, state, count, values, flags);
}

void CNavDeviceLocationInputCtrl::handleValueListGet(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    int count = m_proxy->m_listCount;
    responseValueList(m_device, handle, m_proxy->m_listState, count, m_proxy->m_values[0], m_proxy->m_valueFlags[0]);
}

void CNavDeviceLocationInputCtrl::handleValueSpellGet(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseValueSpell(handle, m_proxy->m_spelling, m_proxy->m_spellingCount, m_proxy->m_spellingFlags);
}

void CNavDeviceLocationInputCtrl::handleValueDetailGet(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseValueDetail(handle, m_proxy->m_detail[0]);
}

void CNavDeviceLocationInputCtrl::handleTryBestMatch(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseBestMatch(handle, m_proxy->m_matchState, m_proxy->m_match[0], m_proxy->m_matchFlags[0]);
}

void CNavDeviceLocationInputCtrl::handleTryBestMatchPlus(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    const int &match = m_proxy->m_matchPlus;
    const int &count = m_proxy->m_matchPlusCount;
    const int &type = m_proxy->m_matchPlusType;
    const int &mode = m_proxy->m_matchPlusMode;
    const int &flags = m_proxy->m_matchPlusFlags;
    int distance = m_proxy->m_matchPosition.distance();
    m_device.responseBestMatchPlus(handle, match, count, type, mode, flags, distance);
}

void CNavDeviceLocationInputCtrl::handleSDS_ReleaseList(const SNCUpdate &)
{
    CNavFblockProperty &property = m_fblock->releaseList();
    CMostHandle handle = m_proxy->m_handle;
    property.setTarget(handle.target());
    property.send();
}

void CNavDeviceLocationInputCtrl::handleSDS_PrepareList(const SNCUpdate &)
{
    CSpeechListProperty &property = m_fblock->prepareList();
    CMostHandle handle = m_proxy->m_handle;
    if (property.setList(m_proxy->m_preparedList)) {
        property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceLocationInputCtrl::handleSDS_GetListInfo(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseListInfo(handle.target(), m_proxy->m_listInfo[0]);
}

void CNavDeviceLocationInputCtrl::handleSDS_TranslateList(const SNCUpdate &)
{
    CMostHandle handle = m_proxy->m_handle;
    m_device.responseTranslateList(handle.target(), m_proxy->m_translatedList);
}

void CNavDeviceLocationInputCtrl::sendMOSTError(const CMostHandle &handle, unsigned id, int code, int info)
{
    m_log.info(2, sendErrorLog, id, code, info);
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000000:
        property = &m_fblock->selectionCriteriaDescription();
        break;
    case 0x80000001:
        property = &m_fblock->selectionCriteria();
        break;
    case 0x80000002:
        property = &m_fblock->locationDescriptionTransform();
        break;
    case 0x80000003:
        property = &m_fblock->valueCount();
        break;
    case 0x80000004:
        property = &m_fblock->valueList();
        break;
    case 0x80000005:
        property = &m_fblock->valueSpell();
        break;
    case 0x80000006:
        property = &m_fblock->valueDetail();
        break;
    case 0x80000007:
        property = &m_fblock->bestMatch();
        break;
    case 0x8000000d:
        property = &m_fblock->bestMatchPlus();
        break;
    case 0x80000009:
        property = &m_fblock->prepareList();
        break;
    case 0x8000000a:
        property = &m_fblock->releaseList();
        break;
    case 0x8000000b:
        property = &m_fblock->listInfo();
        break;
    case 0x8000000c:
        property = &m_fblock->translateList();
        break;
    }
    if (property)
        property->sendError(handle, code, data);
}

void CNavDeviceLocationInputCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&handleErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    sendMOSTError(handle, id, code, info);
    trace.info(handleErrorText, id, code, info);
}

void CNavDeviceLocationInputCtrl::sendMOSTParamError(const CMostHandle &handle, unsigned id)
{
    CHBTrace trace(&paramErrorTrace);
    sendMOSTError(handle, id, 6, 1);
    trace.info(paramErrorText, id, 6, 1);
}
