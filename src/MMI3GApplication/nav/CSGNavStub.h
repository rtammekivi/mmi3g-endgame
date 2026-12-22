#ifndef CSGNAVSTUB_H
#define CSGNAVSTUB_H

#pragma interface

#include "CSGNavAppData.h"

class CHBStubBase {
public:
    CHBStubBase(const char *interface, int major);
    virtual ~CHBStubBase();

private:
    char m_4[104];
};

class CSGNavStub : public CHBStubBase {
public:
    CSGNavStub();
    virtual ~CSGNavStub();

private:
    unsigned m_0;
    unsigned m_4;
    unsigned m_8;
    unsigned m_12;
    ENavStatus m_status;
    ENavGuidanceStatus m_guidanceStatus;
    ENavStreamStatus m_streamStatus;
    unsigned m_28;
    ENavDemoMode m_demoMode;
    ENavPositionStatus m_positionStatus;
    ENavRouteStatus m_routeStatus;
    CNavRoute m_route;
    CNavLocation m_location;
    CNavLocationInput m_locationInput;
    ENavSpellerStatus m_spellerStatus;
    bool m_260;
    ENavSortOrder m_sortOrder;
    long m_268;
    long m_272;
    CNavRouteInfo m_routeInfo;
    int m_308;
    unsigned m_312;
    CHBString m_316;
    bool m_320;
    int m_324;
    CNavVoiceList m_voiceList;
    CNavDistanceInfo m_distanceInfo;
    CNavArrivalInfo m_arrivalInfo;
    CNavSpellerInfo m_spellerInfo;
    CHBByteStream m_byteStream;
    CHBByteStream m_byteStream2;
    CNavManeuverList m_maneuverList;
    CNavManeuverList m_maneuverList2;
    CHBByteStream m_byteStream3;
    CNavMessageInfo m_messageInfo;
    ENavTrailMode m_trailMode;
    ENavTrailStatus m_trailStatus;
    long m_600;
    CNavAdditionalData m_additionalData;
    int m_628;
    int m_632;
    CHBString m_636;
    CNavRouteOption m_routeOption;
    unsigned m_652;
    CNavPoiInfo m_poiInfo;
    long m_692;
    long m_696;
    long m_700;
    long m_704;
    long m_708;
    CNavLocationElements m_locationElements;
    long m_1092;
    CNavLocationElements m_locationElements2;
    CNavLocationElements m_locationElements3;
    CNavRequestLocation m_requestLocation;
    CNavLocationElements m_locationElements4;
    CNavLocationElements m_locationElements5;
    CNavLocationElements m_locationElements6;
    CNavLocationElements m_locationElements7;
    CNavLocationElements m_locationElements8;
    CNavPosition m_position;
    CNavMapState m_mapState;
    CNavLocation m_location2;
    CNavCountry m_country;
    CNavTextInfo m_textInfo;
    CNavTimeInfo m_timeInfo;
    CNavZoomInfo m_zoomInfo;
    ENavMediumStatus m_mediumStatus;
    CNavLocationElements m_locationElements9;
    CNavConfiguration m_configuration;
    int m_0_state;
    int m_4_state;
    int m_8_state;
    int m_12_state;
    int m_statusState;
    int m_guidanceStatusState;
    int m_streamStatusState;
    int m_28_state;
    int m_demoModeState;
    int m_positionStatusState;
    int m_routeStatusState;
    int m_routeState;
    int m_locationState;
    int m_locationInputState;
    int m_spellerStatusState;
    int m_260_state;
    int m_sortOrderState;
    int m_268_state;
    int m_272_state;
    int m_routeInfoState;
    int m_308_state;
    int m_312_state;
    int m_316_state;
    int m_320_state;
    int m_324_state;
    int m_voiceListState;
    int m_distanceInfoState;
    int m_arrivalInfoState;
    int m_spellerInfoState;
    int m_byteStreamState;
    int m_byteStream2State;
    int m_maneuverListState;
    int m_maneuverList2State;
    int m_byteStream3State;
    int m_messageInfoState;
    int m_trailModeState;
    int m_trailStatusState;
    int m_600_state;
    int m_additionalDataState;
    int m_628_state;
    int m_632_state;
    int m_636_state;
    int m_routeOptionState;
    int m_652_state;
    int m_poiInfoState;
    int m_692_state;
    int m_696_state;
    int m_700_state;
    int m_704_state;
    int m_708_state;
    int m_locationElementsState;
    int m_1092_state;
    int m_locationElements2State;
    int m_locationElements3State;
    int m_requestLocationState;
    int m_locationElements4State;
    int m_locationElements5State;
    int m_locationElements6State;
    int m_locationElements7State;
    int m_locationElements8State;
    int m_positionState;
    int m_mapStateState;
    int m_location2State;
    int m_countryState;
    int m_textInfoState;
    int m_timeInfoState;
    int m_zoomInfoState;
    int m_mediumStatusState;
    int m_locationElements9State;
    int m_configurationState;
};

#endif
