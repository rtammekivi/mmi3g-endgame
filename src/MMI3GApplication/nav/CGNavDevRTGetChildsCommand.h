#ifndef CGNAVDEVRTGETCHILDSCOMMAND_H
#define CGNAVDEVRTGETCHILDSCOMMAND_H

#pragma interface

#include "CGNavDevCommand.h"

class CGNavDevRTGetChildsCommand;

class CGNavDevRTGetChildsListener {
public:
    virtual void onChilds(CGNavDevRTGetChildsCommand *command) = 0;
    virtual void onChildsError(CGNavDevRTGetChildsCommand *command) = 0;
};

class CGNavDevRTGetChildsCommand : public CGNavDevCommand {
public:
    CGNavDevRTGetChildsCommand();
    explicit CGNavDevRTGetChildsCommand(CGNavDevRTGetChildsListener *listener);
    virtual void execute(CGNavDevMachine *machine);
    virtual int processMessage(const CGNavDevMessage &message);
    virtual int processError(const CGNavDevMessage &message);
    virtual int requestHandle() const;
    virtual void setRequestHandle(int requestHandle);
    virtual void abort();
    virtual CHBString toString() const;
    virtual ~CGNavDevRTGetChildsCommand();
    virtual void setMaximum(int segments, int distance);
    virtual void set(int detailLevel, const CGSegmentId &segmentId, const CGNavDevByteList &infoIds, int isRecursive);
    virtual const CGSegmentId &segmentId() const;
    virtual int detailLevel() const;
    virtual int isLimited() const;
    virtual const CGNavDevSegments &segments() const;
    virtual void notify();
    virtual void notifyError();
    virtual int limitDistance();
    virtual int limitCount();

private:
    int length();

    CGSegmentId m_segmentId;
    CGNavDevByteList m_infoIds;
    int m_detailLevel;
    int m_isRecursive;
    int m_maximumSegments;
    int m_maximumDistance;
    CGNavDevMachine *m_machine;
    CGNavDevRTGetChildsListener *m_listener;
    int m_senderHandle;
    int m_isLimited;
    CGNavDevSegments m_segments;
    int m_requestHandle;
    int m_isActive;
};

#endif
