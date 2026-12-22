#ifndef CSPHNAVAUDING3IMPL_H
#define CSPHNAVAUDING3IMPL_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"
#include "CLocation.h"

struct CManeuverDistance {
    int m_0[4];
};

struct CManeuverDistanceData {
    void read(CManeuverDistance &distance) const __asm__("FUN_085ccf24");

    int m_maneuver;
    int m_distance;
    int m_isBargraphShown;
    int m_bargraph;
};

class CNavRouteOptions {
public:
    CNavRouteOptions();
    ~CNavRouteOptions();
    CHBString toString() const __asm__("FUN_0833e0d8");

private:
    int m_0[3];
};

class CRouteOptionsDescription {
public:
    void read(CNavRouteOptions &options) const __asm__("FUN_085cee14");
};

struct CNavRouteRequest {
    int m_0;
};

class CNavDevListener {
public:
    virtual void onNavDevUpdate();

private:
    char m_4[136];
};

class CNavDiagnoseResponse {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void responseGetMwb6E(const unsigned int &duration);
};

class CNavDevCtrl {
public:
    void setDemute(int demute) __asm__("FUN_0817563c");
    void setDefaultRouteOptions(const CNavRouteOptions &options) __asm__("FUN_08175c6c");
    int getLiState(CNavDevListener *listener, int a) __asm__("FUN_08175ddc");
    int getSpellerState(CNavDevListener *listener, int a) __asm__("FUN_08176814");
    void setRouteOptions(const CNavRouteOptions &options) __asm__("FUN_08176c04");
    int calculateNextRoute(CNavDevListener *listener) __asm__("FUN_08176fa8");
    int calculateRoute(CNavDevListener *listener, const CNavRouteRequest &request) __asm__("FUN_08177108");
};

class CNavVoiceCtrl {
public:
    void trigger(const CHBString &command, int priority) __asm__("FUN_08105d9c");
};

struct CNavSpellerQuery {
    int m_0[12];
    int m_state;
};

class CNavSpeller {
public:
    const int &isLiUpdated() const { return m_isLiUpdated; }
    void setLocation(const CLocation &location) { m_location = location; }
    void showLanguageCharacters() __asm__("FUN_085a4cf4");
    void sort() __asm__("FUN_085a5088");
    void start(const int &category) __asm__("FUN_085a51b0");
    void cancel() __asm__("FUN_085a6244");
    void requestValueList() __asm__("FUN_085a6aac");
    void stop() __asm__("FUN_085a8448");
    void reset() __asm__("FUN_085a8570");

    char m_0[188];
    CNavSpellerQuery m_query;
    int m_isLiUpdated;
    char m_244[36];
    int m_corridor;
    int m_length;
    char m_288[36];
    CHBString m_anchorItem;
    int m_isNextPage;
    int m_sortOrder;
    char m_336[12];
    CLocation m_language;
    char m_380[356];
    CLocation m_location;
};

class CNavSpellerTask {
public:
    void stop() __asm__("FUN_0859796c");

private:
    int m_0;
};

class CNavJob;

class CNavJobQueue;

class CSPHNavigation {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void updateAirDistanceToNextDestination(int distance);
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void updateDistanceToNextDestination(int distance);
    virtual void vf54();
    virtual void vf58();
    virtual void updateTimeToNextDestination(int seconds);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void startTestGuidance(int isStarted);
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void vfec();
    virtual void updateDistanceToManeuver(const CManeuverDistance &distance);

private:
    char m_4[1896];
};

class CSPHNavAudiNG3Impl : public CSPHNavigation, public CNavDevListener, public CNavDiagnoseResponse {
public:
    void requestGetMwb6E() __asm__("FUN_0856fb04");
    void setSatellitesUsed(unsigned int count, unsigned int previousCount) __asm__("FUN_0856fbd4");
    void sendAirDistanceToNextDestination() __asm__("FUN_0856fce0");
    void sendDistToNextDestination() __asm__("FUN_0856fd70");
    void sendTimeToNextDestination() __asm__("FUN_0856fe00");
    void sendDistToManeuver() __asm__("FUN_0856fe90");
    void onETC_TestCommandUpdate(const int &command, const int &status) __asm__("FUN_0856ff3c");
    void requestAfaRepeat(const int &demute, const int &source) __asm__("FUN_085700ec");
    void requestLiGetState() __asm__("FUN_085705c0");
    void setUpdateLiCurrentState(int isUpdated) __asm__("FUN_08570654");
    void requestLispCancelSpeller() __asm__("FUN_08570780");
    void requestLispRequestValueList(const CHBString &anchorItem, const int &isNextPage) __asm__("FUN_08570860");
    void requestRgSetDefaultRouteOptions(const CRouteOptionsDescription &description) __asm__("FUN_08570a2c");
    void requestRgSetRouteOptions(const CRouteOptionsDescription &description) __asm__("FUN_08570adc");
    void stopSpellerTask() __asm__("FUN_08570dfc");
    void requestPoiSetSortOrder(const int &sortOrder) __asm__("FUN_08571510");
    void requestPoiSetSortCriterion(const int &sortOrder) __asm__("FUN_08571594");
    void startRouteCalculationNow() __asm__("FUN_085722f0");
    void requestLanguageSpellableCharacters(const CHBString &country) __asm__("FUN_085725f0");
    void requestPoiStartSpellerAlongRoute(const unsigned int &category, const int &corridor, const int &length)
        __asm__("FUN_08573280");

private:
    char m_2044[280];
    CNavDevCtrl *m_device;
    CNavVoiceCtrl *m_voice;
    char m_2332[376];
    CNavSpeller *m_speller;
    CNavSpellerTask m_spellerTask;
    char m_2716[1784];
    int m_routeCount;
    CNavRouteRequest m_routeRequest;
    char m_4508[316];
    int m_previousLiUpdate;
    int m_isDistanceSent;
    int m_isTimeSent;
    int m_isAirDistanceSent;
    CHBTimer m_distanceTimer;
    CHBTimer m_airDistanceTimer;
    CManeuverDistanceData m_maneuverDistance;
    int m_distanceToDestination;
    int m_timeToDestination;
    int m_airDistanceToDestination;
    char m_4900[16];
    CNavJobQueue *m_jobQueue;
    unsigned int m_maximumSatelliteTime;
    int m_satelliteTime;
    char m_4928[1124];
    CHBString m_routeOptions;
    char m_6056[200];
    int m_routeOptionsState;
};

#endif
