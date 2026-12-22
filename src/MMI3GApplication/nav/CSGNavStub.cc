/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CSGNavStubC1Ev=0x0810136c _ZTV10CSGNavStub=0x093e8564 _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN17CNavLocationInputC1Ev=0x0810134c _ZN13CNavRouteInfoC1Ev=0x0833535c _ZN13CNavVoiceListC1Ev=0x08345548 _ZN16CNavDistanceInfoC1Ev=0x08335684 _ZN15CNavArrivalInfoC1Ev=0x0833a09c _ZN15CNavSpellerInfoC1Ev=0x080c1658 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN16CNavManeuverListC1Ev=0x0833fb94 _ZN15CNavMessageInfoC1Ev=0x08338c74 _ZN18CNavAdditionalDataC1Ev=0x08340e70 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN11CNavPoiInfoC1Ev=0x08339e90 _ZN20CNavLocationElementsC1Ev=0x080fe408 _ZN19CNavRequestLocationC1Ev=0x0833b408 _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CNavMapStateC1Ev=0x0833c740 _ZN11CNavCountryC1Ev=0x08339182 _ZN12CNavTextInfoC1Ev=0x0833922a _ZN12CNavTimeInfoC1Ev=0x08335b88 _ZN12CNavZoomInfoC1Ev=0x083393e4 _ZN17CNavConfigurationC1Ev=0x08336658 _ZN13CNavValueListC1Ev=0x08106ef0 _ZN14CNavStringListC1Ev=0x080642b0 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN11CNavIntListC1Ev=0x08073e7c _ZN12CNavByteListC1Ev=0x08085636 _ZN14CNavMemoryInfoC1Ev=0x083357c0 _ZN15CNavVersionInfoC1Ev=0x08339326 */
#include "CSGNavStub.h"

extern const char s_SGNav[] __asm__("s_093e8838");

CSGNavStub::CSGNavStub()
    : CHBStubBase(s_SGNav, 169)
{
    m_0_state = 0;
    m_4_state = 0;
    m_8_state = 0;
    m_12_state = 0;
    m_statusState = 0;
    m_guidanceStatusState = 0;
    m_streamStatusState = 0;
    m_28_state = 0;
    m_demoModeState = 0;
    m_positionStatusState = 0;
    m_routeStatusState = 0;
    m_routeState = 0;
    m_locationState = 0;
    m_locationInputState = 0;
    m_spellerStatusState = 0;
    m_260_state = 0;
    m_sortOrderState = 0;
    m_268_state = 0;
    m_272_state = 0;
    m_routeInfoState = 0;
    m_308_state = 0;
    m_312_state = 0;
    m_316_state = 0;
    m_320_state = 0;
    m_324_state = 0;
    m_voiceListState = 0;
    m_distanceInfoState = 0;
    m_arrivalInfoState = 0;
    m_spellerInfoState = 0;
    m_byteStreamState = 0;
    m_byteStream2State = 0;
    m_maneuverListState = 0;
    m_maneuverList2State = 0;
    m_byteStream3State = 0;
    m_messageInfoState = 0;
    m_trailModeState = 0;
    m_trailStatusState = 0;
    m_600_state = 0;
    m_additionalDataState = 0;
    m_628_state = 0;
    m_632_state = 0;
    m_636_state = 0;
    m_routeOptionState = 0;
    m_652_state = 0;
    m_poiInfoState = 0;
    m_692_state = 0;
    m_696_state = 0;
    m_700_state = 0;
    m_704_state = 0;
    m_708_state = 0;
    m_locationElementsState = 0;
    m_1092_state = 0;
    m_locationElements2State = 0;
    m_locationElements3State = 0;
    m_requestLocationState = 0;
    m_locationElements4State = 0;
    m_locationElements5State = 0;
    m_locationElements6State = 0;
    m_locationElements7State = 0;
    m_locationElements8State = 0;
    m_positionState = 0;
    m_mapStateState = 0;
    m_location2State = 0;
    m_countryState = 0;
    m_textInfoState = 0;
    m_timeInfoState = 0;
    m_zoomInfoState = 0;
    m_mediumStatusState = 0;
    m_locationElements9State = 0;
    m_configurationState = 0;
}
