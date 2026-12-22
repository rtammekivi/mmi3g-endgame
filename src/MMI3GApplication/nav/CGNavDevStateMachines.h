#ifndef CGNAVDEVSTATEMACHINES_H
#define CGNAVDEVSTATEMACHINES_H

#pragma interface

#include "CGNavDevTypes.h"

class CGNavDevMachine {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual CHBString name() const;
    virtual CHBString stateText() const;
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual int version() const;
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
};

class CGNavDevOnOff : public CGNavDevMachine {
};

class CGNavDevRG : public CGNavDevMachine {
public:
    virtual void startGuidance(const CNavRoute &route);
    virtual void stopGuidance();
    virtual void restartGuidance(const int &routeHandle);
    virtual void restartGuidanceAfterReboot(const CNavRoute &route, const int &routeHandle);
    virtual void setStartPosition(const CNavLocation &location);
    virtual void clearStartPosition();
    virtual void calculate(const CNavRoute &route, const int &isExclusive, const int &options);
    virtual void startCalculatedGuidance(const int &routeHandle);
    virtual void removeWay(const int &routeHandle);
    virtual void removeAllWays(const int &routeHandle);
    virtual void setBlock(int length);
    virtual void setBlock(const CGSegmentId &from, const CGSegmentId &to, const int &flags);
    virtual void clearBlock();
    virtual void clearBlock(const CGSegmentId &segmentId);
    virtual void slot31();
    virtual void deleteTours(const CGNavDevIntList &handles);
    virtual void setTourVisibility(const CGNavDevSegmentId &segmentId, const unsigned &visibility);
    virtual void importTours();
    virtual void changeRouteOptions(const int &routeHandle, const unsigned char &destination, const CHBString &node, const CNavRouteOption &options);
};

class CGNavDevLI : public CGNavDevMachine {
public:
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
    virtual void getVicinityDescription(const CNavLocation &location, const int &useSignpost, const int &options, int requestHandle);
};

class CGNavDevRT : public CGNavDevMachine {
public:
    virtual void getStreetSegmentList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance);
    virtual void getSpecialList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance);
    virtual void getSegmentation(const CGRouteSegment &segment, int type, const int &maximumSegments, const int &maximumDistance, const int &options, const int &requestHandle);
};

class CGNavDevCommandQueue : public CGNavDevMachine {
public:
    virtual void processNext();
};

class CGNavDevZip : public CGNavDevMachine {
public:
    virtual void expandZipCode(const CNavLocation &location);
};

class CGNavDevDISK : public CGNavDevMachine {
public:
    virtual void cancelRequest();
};

class CGNavDevSDS : public CGNavDevMachine {
public:
    virtual void getListInfo(const CNavLocation &location, const CHBString &infoId, const CHBString &options);
    virtual void prepareListFile(const CNavLocation &location, const CHBString &path);
    virtual void releaseListFile(const CHBString &fileName);
    virtual void translateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options);
};

class CGNavDevLANG : public CGNavDevMachine {
public:
    virtual void loadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId);
};

class CGNavDevPrepareRoute : public CGNavDevMachine {
public:
    virtual void prepareRoute(const CNavRoute &route);
};

class CGNavDevLastDescriptor : public CGNavDevMachine {
public:
    virtual void checkLastLocationDescriptor(const CNavLocation &location);
};

class CGNavDevRRD : public CGNavDevMachine {
public:
    virtual void startCalculation(const CNavRoute &route);
    virtual void stopCalculation();
};

class CGNavDevIntersection : public CGNavDevMachine {
public:
    virtual void getIntersectionDescription(const int &messageId, const int &command, const int &type, const int &flags, const CNavGeoPos &corner1, const CNavGeoPos &corner2, const CNavGeoPos &corner3, const CNavGeoPos &corner4);
};

class CGNavDevWP : public CGNavDevMachine {
public:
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
