/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 _ZN15CWaypointFilterC1Ev=0x08e30a80 _ZN15CWaypointFilterD1Ev=0x08e30ab0 _ZN18CSelectionCriteriaC1Ev=0x08e3a9fc _ZN18CSelectionCriteriaD1Ev=0x08e3aab0 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN15CWaypointImportC1ERKS_=0x081de884 _ZN15CWaypointImportD1Ev=0x081de898 */
#include "CNavDeviceWPNavigationCtrl.h"

extern const CHBTraceInfo handleErrorTrace __asm__("d_09a76040");
extern const CHBTraceInfo paramErrorTrace __asm__("d_09a7604c");
extern const char handleErrorText[] __asm__("s_0940d670");
extern const char paramErrorText[] __asm__("s_0940d6dc");

void CNavDeviceWPNavigationCtrl::handleWaypointList(const SNCUpdate &)
{
    CSNCNavWPNavigationProxy *proxy = m_proxy;
    m_device.responseWaypointList(proxy->m_handle, proxy->m_listState, proxy->m_list[0]);
    proxy = 0;
}

void CNavDeviceWPNavigationCtrl::handleWaypointDetail(const SNCUpdate &)
{
    const CMostHandle &handle = m_proxy->m_handle;
    CWaypointDetailProperty &property = m_fblock->waypointDetail();
    property.setIndex(m_proxy->detailIndex());
    property.setId(m_proxy->detailId());
    property.setType(m_proxy->detailType());
    property.setDistance(m_proxy->detailDistance());
    property.setDirection(m_proxy->detailDirection());
    if (property.setTime(m_proxy->detailTime())) {
        CSNCNavWPNavigationProxy *proxy = m_proxy;
        sendResponse(property, handle);
        proxy = 0;
    }
}

void CNavDeviceWPNavigationCtrl::handleWaypointSearch(const SNCUpdate &)
{
    const CMostHandle &handle = m_proxy->m_handle;
    CWaypointSearchProperty &property = m_fblock->waypointSearch();
    if (property.setResult(m_proxy->searchResult())) {
        CSNCNavWPNavigationProxy *proxy = m_proxy;
        sendResponse(property, handle);
        proxy = 0;
    }
}

void CNavDeviceWPNavigationCtrl::handleWaypointImport(const SNCUpdate &)
{
    const CMostHandle &handle = m_proxy->m_handle;
    CWaypointImport import(m_proxy->m_import);
    CWaypointImportProperty &property = m_fblock->waypointImport();
    property.setSession(import.m_session);
    property.setImported(import.m_imported);
    property.setRejected(import.m_rejected);
    property.setTotal(import.m_total);
    property.setState(import.m_state);
    CMostPayload text;
    if (property.setText(text))
        sendResponse(property, handle);
}

void CNavDeviceWPNavigationCtrl::handleWaypointExport(const SNCUpdate &)
{
    const CMostHandle &handle = m_proxy->m_handle;
    unsigned short session = m_proxy->exportSession();
    CWaypointExportProperty &property = m_fblock->waypointExport();
    if (property.setSession(session)) {
        CSNCNavWPNavigationProxy *proxy = m_proxy;
        sendResponse(property, handle);
        proxy = 0;
    }
}

void CNavDeviceWPNavigationCtrl::sendMOSTError(const CMostHandle &handle, unsigned id, int code, int info)
{
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000009:
        property = &m_fblock->waypointExport();
        break;
    case 0x80000007:
        property = &m_fblock->waypointImport();
        break;
    case 0x80000008:
        property = &m_fblock->waypointImportCancel();
        break;
    case 0x8000000a:
        property = &m_fblock->waypointExportCancel();
        break;
    case 0x80000002:
        property = &m_fblock->waypointSearch();
        break;
    case 0x80000000:
        property = &m_fblock->waypointList();
        break;
    case 0x80000004:
        property = &m_fblock->waypointDetail();
        break;
    case 0x80000006:
        property = &m_fblock->waypointRename();
        break;
    case 0x80000003:
        property = &m_fblock->waypointStore();
        break;
    case 0x80000005:
        property = &m_fblock->waypointDelete();
        break;
    case 0x80000001:
        property = &m_fblock->waypointCount();
        break;
    }
    if (property)
        property->sendError(handle, code, data);
}

void CNavDeviceWPNavigationCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&handleErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    sendMOSTError(handle, id, code, info);
    trace.info(handleErrorText, id, code, info);
}

void CNavDeviceWPNavigationCtrl::sendMOSTParamError(const CMostHandle &handle, unsigned id)
{
    CHBTrace trace(&paramErrorTrace);
    sendMOSTError(handle, id, 6, 1);
    trace.info(paramErrorText, id, 6, 1);
}

void CNavDeviceWPNavigationCtrl::requestDestination(const CMostHandle &handle)
{
    unsigned short session = 0;
    CSelectionCriteria criteria;
    if (m_device.requestDestination(handle, session, criteria))
        m_proxy->destination(handle, session, criteria);
    else
        sendMOSTParamError(handle, 0x80000009);
}

void CNavDeviceWPNavigationCtrl::requestWaypointStore(const CMostHandle &handle)
{
    int position = 0;
    int id = 0;
    unsigned short fields = 0;
    int type = 0;
    CWaypointFilter filter;
    if (m_device.requestWaypointStore(handle, position, id, fields, type, filter)) {
        unsigned storedType = type;
        m_proxy->waypointStore(handle, position, id, fields, storedType, filter);
    } else
        sendMOSTParamError(handle, 0x80000006);
}

void CNavDeviceWPNavigationCtrl::requestWaypointSearch(const CMostHandle &handle)
{
    CWaypointSearchProperty &property = m_fblock->waypointSearch();
    int position = property.position();
    int count = property.count();
    unsigned short fields = property.fields();
    CWaypointFilter filter;
    if (filter.parse(property.filter()))
        m_proxy->waypointSearch(handle, position, count, fields, filter);
    else
        sendMOSTParamError(handle, 0x80000002);
}

void CNavDeviceWPNavigationCtrl::requestWaypointList(const CMostHandle &handle)
{
    CWaypointListProperty &property = m_fblock->waypointList();
    int position = property.position();
    int count = property.count();
    unsigned short fields = property.fields();
    CWaypointFilter filter;
    if (filter.parse(property.filter()))
        m_proxy->waypointList(handle, position, count, fields, filter);
    else
        sendMOSTParamError(handle, 0x80000000);
}
