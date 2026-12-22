/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CWaypointFilteraSERKS_=0x081dcfec _ZN18CSelectionCriteriaaSERKS_=0x08e3abb0 __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceWPNavigationCtrl.h"
#include "requestValue.h"

struct CSNCNavWPNavigationParameters {
    CMostHandle m_handle;
    int m_position;
    int m_count;
    unsigned short m_fields;
    CWaypointFilter m_listFilter;
    CWaypointFilter m_filter;
    unsigned m_detailType;
    int m_detailId;
    int m_detailIndex;
    int m_deleteId;
    unsigned short m_renameFields;
    unsigned m_storeType;
    unsigned short m_session;
    int m_importSource;
    CSelectionCriteria m_criteria;
    unsigned short m_exportCount;
};

struct CSNCNavWPNavigationMessage : public CHBRequestMessage {
    CSNCNavWPNavigationParameters m_parameters;
};

void CSNCNavWPNavigationProxy::waypointList(const CMostHandle &handle, const int position, const int count, const unsigned short fields, const CWaypointFilter &filter)
{
    CSNCNavWPNavigationMessage *message = createMessage(0);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_position = requestValue(position);
    parameters.m_count = requestValue(count);
    parameters.m_fields = requestValue(fields);
    parameters.m_listFilter = filter;
    post(message);
}

void CSNCNavWPNavigationProxy::waypointSearch(const CMostHandle &handle, const int position, const int count, const unsigned short fields, const CWaypointFilter &filter)
{
    CSNCNavWPNavigationMessage *message = createMessage(2);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_position = requestValue(position);
    parameters.m_count = requestValue(count);
    parameters.m_fields = requestValue(fields);
    parameters.m_filter = filter;
    post(message);
}

void CSNCNavWPNavigationProxy::waypointDetail(const CMostHandle &handle, const unsigned &type, const int id, const int index)
{
    CSNCNavWPNavigationMessage *message = createMessage(3);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_detailType = type;
    parameters.m_detailId = requestValue(id);
    parameters.m_detailIndex = requestValue(index);
    post(message);
}

void CSNCNavWPNavigationProxy::waypointDelete(const CMostHandle &handle, const int id)
{
    CSNCNavWPNavigationMessage *message = createMessage(4);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_deleteId = requestValue(id);
    post(message);
}

void CSNCNavWPNavigationProxy::waypointRename(const CMostHandle &handle, const int position, const int count, const unsigned short fields)
{
    CSNCNavWPNavigationMessage *message = createMessage(5);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_position = requestValue(position);
    parameters.m_count = requestValue(count);
    parameters.m_renameFields = requestValue(fields);
    post(message);
}

void CSNCNavWPNavigationProxy::waypointStore(const CMostHandle &handle, const int position, const int id, const unsigned short fields, const unsigned &type, const CWaypointFilter &filter)
{
    CSNCNavWPNavigationMessage *message = createMessage(6);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_position = requestValue(position);
    parameters.m_count = requestValue(id);
    parameters.m_fields = requestValue(fields);
    parameters.m_storeType = type;
    parameters.m_filter = filter;
    post(message);
}

void CSNCNavWPNavigationProxy::guidanceStatus(const unsigned short status)
{
    CSNCNavWPNavigationMessage *message = createMessage(7);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_session = requestValue(status);
    post(message);
}

void CSNCNavWPNavigationProxy::guidanceTrack(const unsigned short track)
{
    CSNCNavWPNavigationMessage *message = createMessage(8);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_session = requestValue(track);
    post(message);
}

void CSNCNavWPNavigationProxy::waypointImport(const CMostHandle &handle, const unsigned short session, const int source)
{
    CSNCNavWPNavigationMessage *message = createMessage(9);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_session = requestValue(session);
    parameters.m_importSource = requestValue(source);
    post(message);
}

void CSNCNavWPNavigationProxy::waypointImportCancel(const CMostHandle &handle, const unsigned short session)
{
    CSNCNavWPNavigationMessage *message = createMessage(10);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_session = requestValue(session);
    post(message);
}

void CSNCNavWPNavigationProxy::destination(const CMostHandle &handle, const unsigned short session, const CSelectionCriteria &criteria)
{
    CSNCNavWPNavigationMessage *message = createMessage(11);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_session = requestValue(session);
    parameters.m_criteria = criteria;
    post(message);
}

void CSNCNavWPNavigationProxy::waypointExport(const CMostHandle &handle, const unsigned short session, const unsigned short count)
{
    CSNCNavWPNavigationMessage *message = createMessage(12);
    CSNCNavWPNavigationParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_session = requestValue(session);
    parameters.m_exportCount = requestValue(count);
    post(message);
}
