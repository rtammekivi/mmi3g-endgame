#ifndef CGNAVDEVRTUPDATENODECOMMAND_H
#define CGNAVDEVRTUPDATENODECOMMAND_H

#pragma interface

#include "CGNavDevCommand.h"

class CGNavDevRTUpdateNodeCommand;

class CGNavDevRTUpdateNodeListener {
public:
    virtual void onNodeUpdate(CGNavDevRTUpdateNodeCommand *command) = 0;
    virtual void onNodeUpdateError(CGNavDevRTUpdateNodeCommand *command) = 0;
};

class CGNavDevRTUpdateNodeCommand : public CGNavDevCommand {
public:
    CGNavDevRTUpdateNodeCommand();
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle);
    virtual void abort();
    virtual CHBString toString() const;
    virtual ~CGNavDevRTUpdateNodeCommand();
    virtual const CGRouteSegment &segment() const;
    virtual void set(const CGSegmentId &segmentId, const CGNavDevByteList &infoIds);
    virtual const CGSegmentId &segmentId() const;
    virtual void notify();
    virtual void notifyError();

private:
    CGSegmentId m_segmentId;
    CGNavDevByteList m_infoIds;
    CGNavDevMachine *m_machine;
    CGNavDevRTUpdateNodeListener *m_listener;
    int m_senderHandle;
    CGRouteSegment m_segment;
    int m_requestHandle;
    int m_isActive;
};

#endif
