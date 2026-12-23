#ifndef CNAVIGATIONREMOTEDEVICE_H
#define CNAVIGATIONREMOTEDEVICE_H

#pragma interface

#include "CNavLocationFunctions.h"
#include "CNavRouteInfoFunctions.h"
#include "CNavRouteListFunctions.h"
#include "CNavRouteRequestFunctions.h"
#include "CNavSpeechFunctions.h"
#include "CNavStatusFunctions.h"
#include "CNavTrailFunctions.h"
#include "CNavTripFunctions.h"
#include "CNavValueFunctions.h"
#include "CNavWaypointRequestFunctions.h"
#include "CNavWaypointStatusFunctions.h"
#include "CNavZoomFunctions.h"

class CMostRemoteBlock {
public:
    CMostRemoteBlock(unsigned char id, int instance, int client, void *bus, int isRemote);
    virtual ~CMostRemoteBlock();

    void setVersion(unsigned char major, unsigned char minor, unsigned char build)
    {
        m_majorVersion = major;
        m_minorVersion = minor;
        m_buildVersion = build;
    }
    int setRegistered(int isRegistered) __asm__("FUN_0808fa64");
    void registerProperty(CMostPropertyBase *property) __asm__("FUN_08091478");

protected:
    unsigned char m_id;
    int m_8[41];
    unsigned char m_majorVersion;
    unsigned char m_minorVersion;
    unsigned char m_buildVersion;
    int m_b0[1221];
};

class CNavFunction103 : public CMostPropertyBase {
public:
    CNavFunction103();
    ~CNavFunction103();

private:
    int m_data[66];
};

class CNavFunction116 : public CMostPropertyBase {
public:
    CNavFunction116();
    ~CNavFunction116();

private:
    int m_data[60];
};

class CNavFunction430 : public CMostPropertyBase {
public:
    CNavFunction430();
    ~CNavFunction430();

private:
    int m_data[65];
};

class CNavFunction231 : public CMostPropertyBase {
public:
    CNavFunction231();
    ~CNavFunction231();

private:
    int m_data[72];
};

class CNavFunction432 : public CMostPropertyBase {
public:
    CNavFunction432();
    ~CNavFunction432();

private:
    int m_data[65];
};

class CNavFunction433 : public CMostPropertyBase {
public:
    CNavFunction433();
    ~CNavFunction433();

private:
    int m_data[72];
};

class CNavFunction434 : public CMostPropertyBase {
public:
    CNavFunction434();
    ~CNavFunction434();

private:
    int m_data[65];
};

class CNavFunction235 : public CMostPropertyBase {
public:
    CNavFunction235();
    ~CNavFunction235();

private:
    int m_data[54];
};

class CNavFunction436 : public CMostPropertyBase {
public:
    CNavFunction436();
    ~CNavFunction436();

private:
    int m_data[65];
};

class CNavFunction237 : public CMostPropertyBase {
public:
    CNavFunction237();
    ~CNavFunction237();

private:
    int m_data[54];
};

class CNavFunction238 : public CMostPropertyBase {
public:
    CNavFunction238();
    ~CNavFunction238();

private:
    int m_data[72];
};

class CNavFunction439 : public CMostPropertyBase {
public:
    CNavFunction439();
    ~CNavFunction439();

private:
    int m_data[54];
};

class CNavFunction43a : public CMostPropertyBase {
public:
    CNavFunction43a();
    ~CNavFunction43a();

private:
    int m_data[71];
};

class CNavFunction43b : public CMostPropertyBase {
public:
    CNavFunction43b();
    ~CNavFunction43b();

private:
    int m_data[54];
};

class CNavFunction23c : public CMostPropertyBase {
public:
    CNavFunction23c();
    ~CNavFunction23c();

private:
    int m_data[34];
};

class CNavFunction23d : public CMostPropertyBase {
public:
    CNavFunction23d();
    ~CNavFunction23d();

private:
    int m_data[60];
};

class CNavFunction43f : public CMostPropertyBase {
public:
    CNavFunction43f();
    ~CNavFunction43f();

private:
    int m_data[132];
};

class CNavFunctionf30 : public CMostPropertyBase {
public:
    CNavFunctionf30();
    ~CNavFunctionf30();

private:
    int m_data[84];
};

class CNavFunctionf31 : public CMostPropertyBase {
public:
    CNavFunctionf31();
    ~CNavFunctionf31();

private:
    int m_data[60];
};

class CNavFunction440 : public CMostPropertyBase {
public:
    CNavFunction440();
    ~CNavFunction440();

private:
    int m_data[132];
};

class CNavFunctiond18 : public CMostPropertyBase {
public:
    CNavFunctiond18();
    ~CNavFunctiond18();

private:
    int m_data[72];
};

class CNavFunction242 : public CMostPropertyBase {
public:
    CNavFunction242();
    ~CNavFunction242();

private:
    int m_data[54];
};

class CNavFunctionc42 : public CMostPropertyBase {
public:
    CNavFunctionc42();
    ~CNavFunctionc42();

private:
    int m_data[114];
};

class CNavFunctionc43 : public CMostPropertyBase {
public:
    CNavFunctionc43();
    ~CNavFunctionc43();

private:
    int m_data[54];
};

class CNavFunction243 : public CMostPropertyBase {
public:
    CNavFunction243();
    ~CNavFunction243();

private:
    int m_data[78];
};

class CNavFunction444 : public CMostPropertyBase {
public:
    CNavFunction444();
    ~CNavFunction444();

private:
    int m_data[71];
};

class CNavFunctionf45 : public CMostPropertyBase {
public:
    CNavFunctionf45();
    ~CNavFunctionf45();

private:
    int m_data[88];
};

class CNavFunctionf46 : public CMostPropertyBase {
public:
    CNavFunctionf46();
    ~CNavFunctionf46();

private:
    int m_data[118];
};

class CNavFunctionf47 : public CMostPropertyBase {
public:
    CNavFunctionf47();
    ~CNavFunctionf47();

private:
    int m_data[54];
};

class CNavFunction450 : public CMostPropertyBase {
public:
    CNavFunction450();
    ~CNavFunction450();

private:
    int m_data[78];
};

class CNavFunction251 : public CMostPropertyBase {
public:
    CNavFunction251();
    ~CNavFunction251();

private:
    int m_data[94];
};

class CNavFunction452 : public CMostPropertyBase {
public:
    CNavFunction452();
    ~CNavFunction452();

private:
    int m_data[77];
};

class CNavFunction253 : public CMostPropertyBase {
public:
    CNavFunction253();
    ~CNavFunction253();

private:
    int m_data[88];
};

class CNavFunction254 : public CMostPropertyBase {
public:
    CNavFunction254();
    ~CNavFunction254();

private:
    int m_data[106];
};

class CNavFunction255 : public CMostPropertyBase {
public:
    CNavFunction255();
    ~CNavFunction255();

private:
    int m_data[106];
};

class CNavFunction456 : public CMostPropertyBase {
public:
    CNavFunction456();
    ~CNavFunction456();

private:
    int m_data[94];
};

class CNavFunctionf52 : public CMostPropertyBase {
public:
    CNavFunctionf52();
    ~CNavFunctionf52();

private:
    int m_data[76];
};

class CNavFunctionf55 : public CMostPropertyBase {
public:
    CNavFunctionf55();
    ~CNavFunctionf55();

private:
    int m_data[34];
};

class CNavFunctionf56 : public CMostPropertyBase {
public:
    CNavFunctionf56();
    ~CNavFunctionf56();

private:
    int m_data[89];
};

class CNavFunction260 : public CMostPropertyBase {
public:
    CNavFunction260();
    ~CNavFunction260();

private:
    int m_data[83];
};

class CNavFunctionf60 : public CMostPropertyBase {
public:
    CNavFunctionf60();
    ~CNavFunctionf60();

private:
    int m_data[107];
};

class CNavFunction264 : public CMostPropertyBase {
public:
    CNavFunction264();
    ~CNavFunction264();

private:
    int m_data[63];
};

class CNavFunction473 : public CMostPropertyBase {
public:
    CNavFunction473();
    ~CNavFunction473();

private:
    int m_data[63];
};

class CNavFunction477 : public CMostPropertyBase {
public:
    CNavFunction477();
    ~CNavFunction477();

private:
    int m_data[54];
};

class CNavFunction478 : public CMostPropertyBase {
public:
    CNavFunction478();
    ~CNavFunction478();

private:
    int m_data[54];
};

class CNavFunction479 : public CMostPropertyBase {
public:
    CNavFunction479();
    ~CNavFunction479();

private:
    int m_data[54];
};

class CNavFunction27b : public CMostPropertyBase {
public:
    CNavFunction27b();
    ~CNavFunction27b();

private:
    int m_data[40];
};

class CNavFunction47b : public CMostPropertyBase {
public:
    CNavFunction47b();
    ~CNavFunction47b();

private:
    int m_data[40];
};

class CNavFunction27c : public CMostPropertyBase {
public:
    CNavFunction27c();
    ~CNavFunction27c();

private:
    int m_data[40];
};

class CNavFunction47d : public CMostPropertyBase {
public:
    CNavFunction47d();
    ~CNavFunction47d();

private:
    int m_data[40];
};

class CNavFunction47f : public CMostPropertyBase {
public:
    CNavFunction47f();
    ~CNavFunction47f();

private:
    int m_data[65];
};

class CNavFunctiond7e : public CMostPropertyBase {
public:
    CNavFunctiond7e();
    ~CNavFunctiond7e();

private:
    int m_data[65];
};

class CNavFunction448 : public CMostPropertyBase {
public:
    CNavFunction448();
    ~CNavFunction448();

private:
    int m_data[65];
};

class CNavFunction44d : public CMostPropertyBase {
public:
    CNavFunction44d();
    ~CNavFunction44d();

private:
    int m_data[34];
};

class CNavFunctione20 : public CMostPropertyBase {
public:
    CNavFunctione20();
    ~CNavFunctione20();

private:
    int m_data[65];
};

class CNavFunctiond7b : public CMostPropertyBase {
public:
    CNavFunctiond7b();
    ~CNavFunctiond7b();

private:
    int m_data[65];
};

class CNavFunctionf8d : public CMostPropertyBase {
public:
    CNavFunctionf8d();
    ~CNavFunctionf8d();

private:
    int m_data[60];
};

class CNavFunctionf95 : public CMostPropertyBase {
public:
    CNavFunctionf95();
    ~CNavFunctionf95();

private:
    int m_data[65];
};

class CNavFunctionf9a : public CMostPropertyBase {
public:
    CNavFunctionf9a();
    ~CNavFunctionf9a();

private:
    int m_data[77];
};

class CNavFunctionf9b : public CMostPropertyBase {
public:
    CNavFunctionf9b();
    ~CNavFunctionf9b();

private:
    int m_data[77];
};

class CNavFunctiond3d : public CMostPropertyBase {
public:
    CNavFunctiond3d();
    ~CNavFunctiond3d();

private:
    int m_data[108];
};

class CNavFunctiond39 : public CMostPropertyBase {
public:
    CNavFunctiond39();
    ~CNavFunctiond39();

private:
    int m_data[54];
};

class CNavFunctionf7c : public CMostPropertyBase {
public:
    CNavFunctionf7c();
    ~CNavFunctionf7c();

private:
    int m_data[65];
};

class CNavFunction745 : public CMostPropertyBase {
public:
    CNavFunction745();
    ~CNavFunction745();

private:
    int m_data[54];
};

class CNavFunctionf4d : public CMostPropertyBase {
public:
    CNavFunctionf4d();
    ~CNavFunctionf4d();

private:
    int m_data[78];
};

class CNavigationRemoteDevice : public CMostRemoteBlock {
public:
    CNavigationRemoteDevice(unsigned char id, int instance, int client, void *bus, void *existing);
    virtual ~CNavigationRemoteDevice();

    void registerProperties(unsigned char id, void *existing) __asm__("FUN_08e1b124");

private:
    CNavFunction103 m_function103;
    CNavFunction116 m_function116;
    CNavFunction430 m_function430;
    CNavFunction231 m_function231;
    CNavFunction432 m_function432;
    CNavFunction433 m_function433;
    CNavFunction434 m_function434;
    CNavFunction235 m_function235;
    CNavFunction436 m_function436;
    CNavFunction237 m_function237;
    CNavFunction238 m_function238;
    CNavFunction439 m_function439;
    CNavFunction43a m_function43a;
    CNavFunction43b m_function43b;
    CNavFunction23c m_function23c;
    CNavFunction23d m_function23d;
    CNavFunction43f m_function43f;
    CNavFunctionf30 m_functionf30;
    CNavFunctionf31 m_functionf31;
    CNavFunction440 m_function440;
    CNavFunctiond18 m_functiond18;
    CNavFunction242 m_function242;
    CNavFunctionc42 m_functionc42;
    CNavFunctionc43 m_functionc43;
    CNavFunction243 m_function243;
    CNavFunction444 m_function444;
    CNavFunctionf45 m_functionf45;
    CNavFunctionf46 m_functionf46;
    CNavFunctionf47 m_functionf47;
    CNavFunction450 m_function450;
    CNavFunction251 m_function251;
    CNavFunction452 m_function452;
    CNavFunction253 m_function253;
    CNavFunction254 m_function254;
    CNavFunction255 m_function255;
    CNavFunction456 m_function456;
    CNavFunctionf52 m_functionf52;
    CNavFunctionf55 m_functionf55;
    CNavFunctionf56 m_functionf56;
    CNavFunction260 m_function260;
    CNavFunctionf60 m_functionf60;
    CNavRouteSwitchFunction m_routeSwitch;
    CNavFunction462 m_function462;
    CNavRouteDeleteFunction m_routeDelete;
    CNavFunction264 m_function264;
    CNavRouteActivationFunction m_routeActivation;
    CNavTripStoreFunction m_tripStore;
    CNavDeviationCalculateFunction m_deviationCalculate;
    CNavFunctiond66 m_functiond66;
    CNavRouteInfoFunction m_routeInfo;
    CNavRouteInfoExFunction m_routeInfoEx;
    CNavFunctiond67 m_functiond67;
    CNavDestinationInfoFunction m_destinationInfo;
    CNavWaypointInfoFunction m_waypointInfo;
    CNavFunction46a m_function46a;
    CNavFunction46b m_function46b;
    CNavFunction46c m_function46c;
    CNavFunction46d m_function46d;
    CNavFunction46e m_function46e;
    CNavRouteSectionsFunction m_routeSections;
    CNavFunction471 m_function471;
    CNavFunction472 m_function472;
    CNavFunction473 m_function473;
    CNavRouteCriteriaFunction m_routeCriteria;
    CNavRouteStopFunction m_routeStop;
    CNavRouteCancelFunction m_routeCancel;
    CNavFunction475 m_function475;
    CNavRouteCountFunction m_routeCount;
    CNavFunction477 m_function477;
    CNavFunction478 m_function478;
    CNavFunction479 m_function479;
    CNavFunction27a m_function27a;
    CNavFunction47a m_function47a;
    CNavFunction27b m_function27b;
    CNavFunction47b m_function47b;
    CNavFunction27c m_function27c;
    CNavFunction47d m_function47d;
    CNavFunction47f m_function47f;
    CNavFunctiond7e m_functiond7e;
    CNavLaneInfoFunction m_laneInfo;
    CNavFunction47e m_function47e;
    CNavFunctionf7f m_functionf7f;
    CNavFunction448 m_function448;
    CNavSpeechLanguageFunction m_speechLanguage;
    CNavFunction44a m_function44a;
    CNavSpeechStatusFunction m_speechStatus;
    CNavSpeechVolumeFunction m_speechVolume;
    CNavFunction44d m_function44d;
    CNavFunctiond11 m_functiond11;
    CNavFunctiond12 m_functiond12;
    CNavFunctiond13 m_functiond13;
    CNavFunctiondf2 m_functiondf2;
    CNavFunctiondf3 m_functiondf3;
    CNavZoomStartFunction m_zoomStart;
    CNavFunctione20 m_functione20;
    CNavFunctione21 m_functione21;
    CNavZoomStopFunction m_zoomStop;
    CNavZoomImageFunction m_zoomImage;
    CNavFunctiond7b m_functiond7b;
    CNavTurnListFunction m_turnList;
    CNavFunctionf8c m_functionf8c;
    CNavFunctionf8d m_functionf8d;
    CNavFunctionfcf m_functionfcf;
    CNavWaypointListFunction m_waypointList;
    CNavWaypointCountFunction m_waypointCount;
    CNavWaypointSearchFunction m_waypointSearch;
    CNavWaypointImportCancelFunction m_waypointImportCancel;
    CNavWaypointExportFunction m_waypointExport;
    CNavWaypointExportCancelFunction m_waypointExportCancel;
    CNavWaypointStoreFunction m_waypointStore;
    CNavFunctionfa6 m_functionfa6;
    CNavWaypointGuidanceStatusFunction m_waypointGuidanceStatus;
    CNavWaypointStatusFunction m_waypointStatus;
    CNavFunctionf95 m_functionf95;
    CNavNextWaypointFunction m_nextWaypoint;
    CNavWaypointCompassFunction m_waypointCompass;
    CNavWaypointArrivalFunction m_waypointArrival;
    CNavWaypointSpeedFunction m_waypointSpeed;
    CNavWaypointAltitudeFunction m_waypointAltitude;
    CNavFunctionf9a m_functionf9a;
    CNavFunctionf9b m_functionf9b;
    CNavWaypointPositionFunction m_waypointPosition;
    CNavWaypointTrackFunction m_waypointTrack;
    CNavWaypointGuidanceFunction m_waypointGuidance;
    CNavWaypointImportFunction m_waypointImport;
    CNavFunctionfa1 m_functionfa1;
    CNavDestinationExportFunction m_destinationExport;
    CNavWaypointRenameFunction m_waypointRename;
    CNavTrailRecordingFunction m_trailRecording;
    CNavTrailListFunction m_trailList;
    CNavTrailDeleteFunction m_trailDelete;
    CNavTrailRenameFunction m_trailRename;
    CNavTrailExportFunction m_trailExport;
    CNavVersionFunction m_version;
    CNavFunctiond3d m_functiond3d;
    CNavFunctiond3f m_functiond3f;
    CNavFunctiond39 m_functiond39;
    CNavFunctionc3c m_functionc3c;
    CNavFunctionf01 m_functionf01;
    CNavDiagnosisFunction m_diagnosis;
    CNavFunctionfce m_functionfce;
    CNavRouteSegmentsFunction m_routeSegments;
    CNavSegmentsCancelFunction m_segmentsCancel;
    CNavDeviationInfoFunction m_deviationInfo;
    CNavSpeechListFunction m_speechList;
    CNavFunctionf21 m_functionf21;
    CNavFunctionf22 m_functionf22;
    CNavFunctionf23 m_functionf23;
    CNavFunctionf7a m_functionf7a;
    CNavFunctionf7c m_functionf7c;
    CNavRouteListFunction m_routeList;
    CNavRouteStatusFunction m_routeStatus;
    CNavGpsInfoFunction m_gpsInfo;
    CNavGuidanceVersionFunction m_guidanceVersion;
    CNavFunctionfb2 m_functionfb2;
    CNavFunctionc00 m_functionc00;
    CNavFunctionc01 m_functionc01;
    CNavFunction722 m_function722;
    CNavFunction723 m_function723;
    CNavFunction741 m_function741;
    CNavFunction742 m_function742;
    CNavFunction745 m_function745;
    CNavFunctionf80 m_functionf80;
    CNavDatabaseUpdateFunction m_databaseUpdate;
    CNavActiveTripFunction m_activeTrip;
    CNavDatabaseActivationFunction m_databaseActivation;
    CNavSpeechTestFunction m_speechTest;
    CNavFunctionf4d m_functionf4d;
    CNavTripImportFunction m_tripImport;
    CNavTripExportFunction m_tripExport;
    CNavTripListFunction m_tripList;
    CNavFunctionfb1 m_functionfb1;
    CNavFunctionfb0 m_functionfb0;
    CNavFunctionfb3 m_functionfb3;
    CNavFunctionfb4 m_functionfb4;
    CNavFunctionfb5 m_functionfb5;
    CNavFunctionfb6 m_functionfb6;
    CNavFunctionfb7 m_functionfb7;
    CNavFunctionf7e m_functionf7e;
};

#endif
