#ifndef CGNAVDEVWPSM_H
#define CGNAVDEVWPSM_H

#pragma interface

#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"

class CGNavDevWPSM : public CGNavDevMachine {
public:
    enum State {
        STATE_STORING_TRAIL,
        STATE_STORING_META_INFO,
        STATE_SHOWING_TRAIL,
        STATE_DELETING_TRAIL,
        STATE_CLEANING_DATA,
        STATE_STARTING_RECORDING,
        STATE_RECORDING,
        STATE_STOPPING_RECORDING,
        STATE_GETTING_MEMORY_UTILIZATION,
        STATE_CREATING_WAYPOINT,
        STATE_SETTING_OPERATING_MODE
    };

    explicit CGNavDevWPSM(CGNavDevCtrl *controller);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d8ebbc");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d8f8b0");
    virtual CHBString stateText() const __asm__("FUN_08d8ffa8");
    virtual ~CGNavDevWPSM();
    virtual void startRecording(int mode) __asm__("FUN_08d90144");
    virtual void stopRecording() __asm__("FUN_08d902c0");
    virtual void storeTrail(const CGNavDevSegmentId &segmentId, int minimumTime, int maximumTime, unsigned short maximumNumber) __asm__("FUN_08d90390");
    virtual void setTrailMetaInfo(const CGNavDevSegmentId &segmentId, const CHBMemoryStream &metaInfo) __asm__("FUN_08d904c8");
    virtual void setTrailVisibility(const CGNavDevSegmentId &segmentId, int visibility) __asm__("FUN_08d905e4");
    virtual void removeTrail(const CGNavDevSegmentId &segmentId) __asm__("FUN_08d9070c");
    virtual void removeAllTrails();
    virtual void createWaypoint() __asm__("FUN_08d9093c");
    virtual void clearRecordingMemory() __asm__("FUN_08d909e8");
    virtual void setTrackpointMode(const int &mode, const int &parameter1, const int &parameter2) __asm__("FUN_08d90a74");
    virtual void cleanData(int first, int last, int options, const CGNavDevTrackpointFilter &filter) __asm__("FUN_08d90884");

private:
    int isInState(State flag) const { return ((unsigned)state() >> flag) & 1; }

    int m_startTimestamp;
    int m_stopTimestamp;
    int m_latestTrackpoint;
};

#endif
