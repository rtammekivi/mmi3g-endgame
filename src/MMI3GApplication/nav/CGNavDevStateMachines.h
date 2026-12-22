#ifndef CGNAVDEVSTATEMACHINES_H
#define CGNAVDEVSTATEMACHINES_H

#pragma interface

#include "CGNavDevTypes.h"

class CGNavDevCtrl;
class CGNavDevEventBroker;

class CGNavDevEvent {
public:
    explicit CGNavDevEvent(int type);
    int type() const __asm__("FUN_08d7b992");
    void setActive(int isActive) __asm__("FUN_08d7b9a2");
    int isActive() const __asm__("FUN_08d7b9b2");
    void setState(int state) __asm__("FUN_08d7b9c2");
    int state() const __asm__("FUN_08d7b9d2");

private:
    int m_type;
    int m_isActive;
    int m_state;
};

class CGNavDevMessage {
public:
    const unsigned short &functionId() const { return m_functionId; }

private:
    int m_0[6];
    unsigned short m_24;
    unsigned short m_functionId;
};

class CGNavDevCommand;

class CGNavDevMachine {
public:
    CGNavDevMachine(const CHBString &name, CGNavDevCtrl *controller);
    virtual void onConnected();
    virtual void processEvent(const CGNavDevEvent &event) __asm__("FUN_08d84a14");
    virtual void processMessage(const CGNavDevMessage &message);
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d84944");
    virtual CHBString name() const;
    virtual CHBString stateText() const;
    virtual int state() const;
    virtual void setStateText(const CHBString &text);
    virtual ~CGNavDevMachine();
    virtual int version() const;
    virtual void reset() __asm__("FUN_08d848f8");
    virtual void onConnectionLost();
    virtual void onError();
    virtual void onDisconnected();
    virtual void setState(int state);
    virtual void sendEvent(const CGNavDevEvent &event);

protected:
    int observe(unsigned short functionId, int isOnce) __asm__("FUN_08d68860");
    int removeObservation(unsigned short functionId, int unused, int flags) __asm__("FUN_08d68880");
    CGNavDevCtrl *controller() const __asm__("FUN_08d6889c");

    CHBString m_name;
    CGNavDevCtrl *m_controller;
    CGNavDevEventBroker *m_broker;
    unsigned short m_state;
};

class CGNavDevOnOff : public CGNavDevMachine {
public:
    CGNavDevOnOff(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
};

class CGNavDevRG : public CGNavDevMachine {
public:
    CGNavDevRG(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void startGuidance(const CNavRoute &route);
    virtual void stopGuidance();
    virtual void restartGuidance(const int &routeHandle);
    virtual void restartGuidanceAfterReboot(const CNavRoute &route, const int &routeHandle);
    virtual void setStartPosition(const CNavLocation &location);
    virtual void clearStartPosition();
    virtual void calculate(const CNavRoute &route, const int &isExclusive, const unsigned short &options);
    virtual void startCalculatedGuidance(const int &routeHandle);
    virtual void removeWay(const int &routeHandle);
    virtual void removeAllWays(const int &routeHandle);
    virtual void setBlock(int length);
    virtual void setBlock(const CGSegmentId &from, const CGSegmentId &to, const int &flags);
    virtual void clearBlock();
    virtual void clearBlock(const CGSegmentId &segmentId);
    virtual void clearRoute();
    virtual void deleteTours(const CGNavDevIntList &handles);
    virtual void setTourVisibility(const CGNavDevSegmentId &segmentId, const unsigned &visibility);
    virtual void importTours();
    virtual void changeRouteOptions(const int &routeHandle, const unsigned char &destination, const CHBString &node, const CNavRouteOption &options);
};

class CGNavDevLI : public CGNavDevMachine {
public:
    CGNavDevLI(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void getValueList(const CNavLocation &location, const int &nextPage, const int &sortOrder, const int &additionalInfo, const int &matchForReduction, const CHBString &details, const int &maximum, int requestHandle);
    virtual void getValueCount(const CNavLocation &location, int requestHandle);
    virtual void getSpellerData(const CNavLocation &location, int requestHandle);
    virtual void getAvailableSelectionCriteria(const CNavLocation &location, int requestHandle);
    virtual void getDetails(const CNavLocation &location, int requestHandle);
    virtual void transformLocation(const CNavLocation &location, int requestHandle);
    virtual void tryBestMatch(unsigned char id, const CNavLocation &location);
    virtual void tryBestMatchPlus(int maximumHits, int startIndex, int count, unsigned char options, unsigned char method, int resultOptions, const CNavLocation &location);
};

class CGNavDevAFA : public CGNavDevMachine {
public:
    CGNavDevAFA(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void triggerVoiceOutput(const CHBString &announcement, const int &priority);
    virtual void triggerVoiceOutput(const unsigned short &requestHandle, const unsigned short &command, const CHBString &utterance);
    virtual void mute(int isOn);
    virtual void acknowledgeAudioChannel(int isApproved);
};

class CGNavDevETC : public CGNavDevMachine {
public:
    CGNavDevETC(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void translateCriteria(const CGNavDevIntList &criteria, const int &isSorted);

    void triggerCommand(const unsigned short &command, const unsigned short &parameter, const CHBString &text) __asm__("FUN_08d9ca80");
    void setACLineCommand(const CHBString &command) __asm__("FUN_08d9cea4");
    void setMetricSystem(const int &metricSystem) __asm__("FUN_08d9c9d0");
    void setDemoMode(int isOn, int useSpeechOutput) __asm__("FUN_08d9cf18");
    void getCountrySetAbbreviation(const CHBString &country, int requestHandle) __asm__("FUN_08d9ed2c");
    void getCountryAbbreviation(const CHBString &country, int requestHandle) __asm__("FUN_08d9edd8");
};

class CGNavDevSO : public CGNavDevMachine {
public:
    CGNavDevSO(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void getVicinityDescription(const CNavLocation &location, const int &useSignpost, const int &options, int requestHandle);
};

class CGNavDevRT : public CGNavDevMachine {
public:
    CGNavDevRT(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void getStreetSegmentList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance);
    virtual void getSpecialList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance);
    virtual void getSegmentation(const CGRouteSegment &segment, int type, const int &maximumSegments, const int &maximumDistance, const int &options, const int &requestHandle);
};

class CGNavDevCommandQueue : public CGNavDevMachine {
public:
    CGNavDevCommandQueue(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void addCommand(CGNavDevCommand &command);
};

class CGNavDevZip : public CGNavDevMachine {
public:
    CGNavDevZip(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void expandZipCode(const CNavLocation &location);
};

class CGNavDevDISK : public CGNavDevMachine {
public:
    CGNavDevDISK(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void cancelRequest();
};

class CGNavDevSDS : public CGNavDevMachine {
public:
    CGNavDevSDS(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void getListInfo(const CNavLocation &location, const CHBString &infoId, const CHBString &options);
    virtual void prepareListFile(const CNavLocation &location, const CHBString &path);
    virtual void releaseListFile(const CHBString &fileName);
    virtual void translateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options);
};

class CGNavDevLANG : public CGNavDevMachine {
public:
    CGNavDevLANG(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void loadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId);
};

class CGNavDevPrepareRoute : public CGNavDevMachine {
public:
    CGNavDevPrepareRoute(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void prepareRoute(const CNavRoute &route);
};

class CGNavDevLastDescriptor : public CGNavDevMachine {
public:
    CGNavDevLastDescriptor(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void checkLastLocationDescriptor(const CNavLocation &location);
};

class CGNavDevRRD : public CGNavDevMachine {
public:
    CGNavDevRRD(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void startCalculation(const CNavRoute &route);
    virtual void stopCalculation();
};

class CGNavDevIntersection : public CGNavDevMachine {
public:
    CGNavDevIntersection(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void getIntersectionDescription(const int &messageId, const int &command, const int &type, const int &flags, const CNavGeoPos &corner1, const CNavGeoPos &corner2, const CNavGeoPos &corner3, const CNavGeoPos &corner4);
};

class CGNavDevWP : public CGNavDevMachine {
public:
    CGNavDevWP(const CHBString &name, CGNavDevCtrl *controller) : CGNavDevMachine(name, controller) {}
    virtual void startRecording(int mode);
    virtual void stopRecording();
    virtual void storeTrail(const CGNavDevSegmentId &segmentId, int minimumTime, int maximumTime, unsigned short maximumNumber);
    virtual void setTrailMetaInfo(const CGNavDevSegmentId &segmentId, const CHBMemoryStream &metaInfo);
    virtual void setTrailVisibility(const CGNavDevSegmentId &segmentId, int visibility);
    virtual void removeTrail(const CGNavDevSegmentId &segmentId);
    virtual void removeAllTrails();
    virtual void createWaypoint();
    virtual void clearRecordingMemory();
    virtual void setTrackpointMode(const int &mode, const int &parameter1, const int &parameter2);
};

#endif
