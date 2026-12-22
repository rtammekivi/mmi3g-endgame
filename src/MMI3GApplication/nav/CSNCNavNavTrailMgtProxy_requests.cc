/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CNavSegmentListaSERKS_=0x081b03bc _ZN15CWaypointFilteraSERKS_=0x081dcfec _ZN10CTrailNameaSERKS_=0x08e3f0fc __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceNavTrailMgtCtrl.h"
#include "requestValue.h"

struct CSNCNavNavTrailMgtParameters {
    CMostHandle m_handle;
    int m_recording;
    int m_position;
    int m_count;
    unsigned short m_fields;
    CWaypointFilter m_filter;
    CTrailName m_name;
    CNavSegmentList m_trail;
    int m_renameMode;
};

struct CSNCNavNavTrailMgtMessage : public CHBRequestMessage {
    CSNCNavNavTrailMgtParameters m_parameters;
};

void CSNCNavNavTrailMgtProxy::trailRecording(const CMostHandle &handle, const int &mode)
{
    CSNCNavNavTrailMgtMessage *message = createMessage(0);
    CSNCNavNavTrailMgtParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_recording = mode;
    post(message);
}

void CSNCNavNavTrailMgtProxy::trailList(const CMostHandle &handle, const int position, const int count, const unsigned short fields, const CWaypointFilter &filter, const CTrailName &name, const CNavSegmentList &trail)
{
    CSNCNavNavTrailMgtMessage *message = createMessage(1);
    CSNCNavNavTrailMgtParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_position = requestValue(position);
    parameters.m_count = requestValue(count);
    parameters.m_fields = requestValue(fields);
    parameters.m_filter = filter;
    parameters.m_name = name;
    parameters.m_trail = trail;
    post(message);
}

void CSNCNavNavTrailMgtProxy::trailDelete(const CMostHandle &handle, const CNavSegmentList &trail, const CTrailName &name)
{
    CSNCNavNavTrailMgtMessage *message = createMessage(2);
    CSNCNavNavTrailMgtParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_trail = trail;
    parameters.m_name = name;
    post(message);
}

void CSNCNavNavTrailMgtProxy::trailRename(const CMostHandle &handle, const CNavSegmentList &trail, const int &mode)
{
    CSNCNavNavTrailMgtMessage *message = createMessage(3);
    CSNCNavNavTrailMgtParameters &parameters = message->m_parameters;
    parameters.m_handle = handle;
    parameters.m_trail = trail;
    parameters.m_renameMode = mode;
    post(message);
}
