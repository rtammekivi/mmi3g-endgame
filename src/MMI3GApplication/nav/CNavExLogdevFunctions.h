#ifndef CNAVEXLOGDEVFUNCTIONS_H
#define CNAVEXLOGDEVFUNCTIONS_H

#pragma interface

#include "CNavExLogdev.h"

class CNavExTrackpointDataLogdevFunction : public CNavExLogdevFunction {
public:
    int setStart(int start) __asm__("FUN_08e26f2c");
    int setCount(int count) __asm__("FUN_08e26f84");
    int setFields(unsigned short fields) __asm__("FUN_08e26fdc");
    int setFilter(const CNavDataBuffer &filter) __asm__("FUN_08e27034");
    int prepare() __asm__("FUN_0819a5a8");
    const CNavExLogdevParameter &resultState() const { return parameter(0x23c); }
    const CNavExLogdevParameter &resultList() const { return parameter(0x254); }
};

class CNavExAddTrackLogdevFunction : public CNavExLogdevFunction {
public:
    int setPosition(unsigned short position) __asm__("FUN_08e273a4");
    int setCount(unsigned short count) __asm__("FUN_08e273fc");
    int setTrack(const CNavDataBuffer &track) __asm__("FUN_08e27454");
    int prepare() __asm__("FUN_0819e6a0");
};

class CNavExWaypointInfoLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &name() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &description() const { return parameter(0x1d8); }
};

class CNavExTrackpointDataCleanLogdevFunction : public CNavExLogdevFunction {
public:
    int setStart(int start) __asm__("FUN_08e2708c");
    int setCount(int count) __asm__("FUN_08e270e4");
    int setFields(unsigned short fields) __asm__("FUN_08e2713c");
    int setFilter(const CNavDataBuffer &filter) __asm__("FUN_08e27194");
    int prepare() __asm__("FUN_0819ac2c");
};

class CNavExTrackpointNavigationDataLogdevFunction : public CNavExLogdevFunction {
public:
    int setStart(int start) __asm__("FUN_08e271ec");
    int setCount(int count) __asm__("FUN_08e27244");
    int setFields(unsigned short fields) __asm__("FUN_08e2729c");
    int setSorting(int sorting) __asm__("FUN_08e272f4");
    int setFilter(const CNavDataBuffer &filter) __asm__("FUN_08e2734c");
    int prepare() __asm__("FUN_0819bb54");
    const CNavExLogdevParameter &resultState() const { return parameter(0x254); }
    const CNavExLogdevParameter &resultList() const { return parameter(0x26c); }
};

class CNavExAddWaypointLogdevFunction : public CNavExLogdevFunction {
public:
    int setPosition(unsigned short position) __asm__("FUN_08e274ac");
    int setWaypoint(const CNavDataBuffer &waypoint) __asm__("FUN_08e27504");
    int prepare() __asm__("FUN_0819e9ec");
};

class CNavExTrackpointGuidanceDataLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &resultState() const { return parameter(0x1f8); }
    const CNavExLogdevParameter &resultList() const { return parameter(0x210); }
};

class CNavExTrailStoreLogdevFunction : public CNavExLogdevFunction {
public:
    int setStart(int start) __asm__("FUN_08e282f0");
    int setCount(int count) __asm__("FUN_08e28348");
    int setFields(unsigned short fields) __asm__("FUN_08e283a0");
    int setTrail(const CNavDataBuffer &trail) __asm__("FUN_08e283f8");
    int prepare() __asm__("FUN_0819f360");
};

class CNavExTrailStoreMetaInfoLogdevFunction : public CNavExLogdevFunction {
public:
    int setTrail(const CNavDataBuffer &trail) __asm__("FUN_08e28450");
    int prepare() __asm__("FUN_0819f650");
};

class CNavExTrailVisibilityLogdevFunction : public CNavExLogdevFunction {
public:
    int setVisible(int visible) __asm__("FUN_08e28500");
    int setSegment(const CNavDataBuffer &segment) __asm__("FUN_08e284a8");
    int prepare() __asm__("FUN_0819f960");
};

class CNavExTrailDeleteLogdevFunction : public CNavExLogdevFunction {
public:
    int setSegment(const CNavDataBuffer &segment) __asm__("FUN_08e28558");
    int prepare() __asm__("FUN_0819fc18");
};

class CNavExUserInterfaceLanguageLogdevFunction : public CNavExLogdevFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08e28fdc");
    int setRegion(unsigned char region) __asm__("FUN_08e2901c");
    int setVariant(unsigned short variant) __asm__("FUN_08e2905c");
    const CNavExLogdevParameter &language() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &region() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &variant() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &state() const { return parameter(0x1f0); }
};

class CNavExDatabaseLanguageLogdevFunction : public CNavExLogdevFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08d77210");
    int setRegion(unsigned char region) __asm__("FUN_08d77250");
    int setVariant(unsigned short variant) __asm__("FUN_08d77290");
    const CNavExLogdevParameter &language() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &region() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &variant() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &state() const { return parameter(0x1f0); }
};

class CNavExDateTimeLogdevFunction : public CNavExLogdevFunction {
public:
    int setMask(unsigned short mask) __asm__("FUN_08e290dc");
    int setYear(unsigned short year) __asm__("FUN_08e2911c");
    int setMonth(unsigned char month) __asm__("FUN_08e2915c");
    int setDay(unsigned char day) __asm__("FUN_08e2919c");
    int setHour(unsigned char hour) __asm__("FUN_08e291dc");
    int setMinute(unsigned char minute) __asm__("FUN_08e2921c");
    int setSecond(unsigned char second) __asm__("FUN_08e2925c");
    int setZoneHours(signed char hours) __asm__("FUN_08e2929c");
    int setZoneMinutes(signed char minutes) __asm__("FUN_08e292dc");
    int setDstHours(signed char hours) __asm__("FUN_08e2931c");
    int setDstMinutes(signed char minutes) __asm__("FUN_08e2935c");
    int setOffsetHours(signed char hours) __asm__("FUN_08e2939c");
    int setOffsetMinutes(signed char minutes) __asm__("FUN_08e293dc");
    int setSource(unsigned char source) __asm__("FUN_08e2941c");
    int prepare() __asm__("FUN_08189768");
    const CNavExLogdevParameter &mask() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &year() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &month() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &day() const { return parameter(0x1f0); }
    const CNavExLogdevParameter &hour() const { return parameter(0x208); }
    const CNavExLogdevParameter &minute() const { return parameter(0x220); }
    const CNavExLogdevParameter &second() const { return parameter(0x238); }
    const CNavExLogdevParameter &zoneHours() const { return parameter(0x250); }
    const CNavExLogdevParameter &zoneMinutes() const { return parameter(0x268); }
    const CNavExLogdevParameter &dstHours() const { return parameter(0x280); }
    const CNavExLogdevParameter &dstMinutes() const { return parameter(0x298); }
    const CNavExLogdevParameter &offsetHours() const { return parameter(0x2b0); }
    const CNavExLogdevParameter &offsetMinutes() const { return parameter(0x2c8); }
    const CNavExLogdevParameter &source() const { return parameter(0x2e0); }
};

class CNavExVersionInfoLogdevFunction : public CNavExLogdevFunction {
public:
    int setVersions(const CNavDataBuffer &versions) __asm__("FUN_08e294b4");
    int prepare() __asm__("FUN_0819fe68");
    const CNavExLogdevParameter &versions() const { return parameter(0x1ec); }
};

class CNavExPreloadDatabaseLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(const CNavDataBuffer &criteria) __asm__("FUN_08e2945c");
    int prepare() __asm__("FUN_0818e834");
};

class CNavExDiagnosisLogdevFunction : public CNavExLogdevFunction {
public:
    int setCommand(unsigned session, const CHBString &command) __asm__("FUN_081a0f34");
};

class CNavExDiskInfoLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &id() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &text() const { return parameter(0x1c0); }
};

class CNavExSpeechLanguageLogdevFunction : public CNavExLogdevFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08da05e4");
    int setRegion(unsigned char region) __asm__("FUN_08da0624");
    int setVariant(unsigned short variant) __asm__("FUN_08da0664");
    int prepare() __asm__("FUN_08196018");
    const CNavExLogdevParameter &language() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &region() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &variant() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &state() const { return parameter(0x1f0); }
};

class CNavExSpeechSpeakersLogdevFunction : public CNavExLogdevFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08e2a990");
    int setRegion(unsigned char region) __asm__("FUN_08e2a9d0");
    int setVariant(unsigned short variant) __asm__("FUN_08e2aa10");
    int prepare() __asm__("FUN_08196340");
    const CNavExLogdevParameter &language() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &region() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &variant() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &speakers() const { return parameter(0x1f0); }
};

class CNavExSignPostDescriptionLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &routeHandle() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &signPost() const { return parameter(0x1c0); }
};

class CNavExLaneDescriptionLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &routeHandle() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &state() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &lanes() const { return parameter(0x1d8); }
};

class CNavExNewTripLogdevFunction : public CNavExLogdevFunction {
public:
    int setTrip(const CNavDataBuffer &trip) __asm__("FUN_08e2ba28");
    int prepare() __asm__("FUN_0818f16c");
};

class CNavExTripVisibilityLogdevFunction : public CNavExLogdevFunction {
public:
    int setVisible(int visible) __asm__("FUN_08e2bbe0");
    int setSegment(const CNavDataBuffer &segment) __asm__("FUN_08e2bb88");
    int prepare() __asm__("FUN_081a7590");
};

class CNavExRouteSectionsLogdevFunction : public CNavExLogdevFunction {
public:
    int routeHandle(unsigned session) __asm__("FUN_081a199c");
    int state(unsigned session) __asm__("FUN_081a19e4");
    const CMostPayload &sections(unsigned session) __asm__("FUN_081a1a2c");
    int setRouteHandle(unsigned session, unsigned short routeHandle) __asm__("FUN_081a17c0");
    int setCount(unsigned session, unsigned short count) __asm__("FUN_081a1838");
    int setMode(unsigned session, unsigned char mode) __asm__("FUN_081a18b0");
    int setSections(unsigned session, const CNavDataBuffer &sections) __asm__("FUN_081a1928");
};

class CNavExRouteSectionChangedLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &routeHandle() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &section() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &change() const { return parameter(0x204); }
};

class CNavExNextManeuverDescriptorLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &descriptor() const { return parameter(0x1a8); }
};

class CNavExNextManeuverDescriptorExLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &descriptor() const { return parameter(0x1a8); }
};

class CNavExActiveTripDefinitionLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &tripId() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &trip() const { return parameter(0x1c0); }
};

class CNavExDeviationCalculateLogdevFunction : public CNavExLogdevFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08e2ba80");
    int setDeviation(const CNavDataBuffer &deviation) __asm__("FUN_08e2bad8");
    int prepare() __asm__("FUN_081909c4");
};

class CNavExTripDeleteLogdevFunction : public CNavExLogdevFunction {
public:
    int setTrips(const CNavDataBuffer &trips) __asm__("FUN_08e2bb30");
    int prepare() __asm__("FUN_081a7280");
    const CNavExLogdevParameter &result() const { return parameter(0x1f4); }
};

class CNavExRouteOptionsLogdevFunction : public CNavExLogdevFunction {
public:
    int setRouteHandle(unsigned session, int routeHandle) __asm__("FUN_0818f6d8");
    int setMode(unsigned session, int mode) __asm__("FUN_0818f750");
    int setName(unsigned session, const CHBString &name) __asm__("FUN_0818f7c8");
    int setOptions(unsigned session, const CNavDataBuffer &options) __asm__("FUN_0818f83c");
};

class CNavExPositionSettingLogdevFunction : public CNavExLogdevFunction {
public:
    int setMask(unsigned short mask) __asm__("FUN_08e2d13c");
    int setLongitude(int longitude) __asm__("FUN_08e2d17c");
    int setLatitude(int latitude) __asm__("FUN_08e2d1bc");
    int setDirection(unsigned char direction) __asm__("FUN_08e2d1fc");
    int setHeight(short height) __asm__("FUN_08e2d23c");
    int prepare() __asm__("FUN_0818b008");
    const CNavExLogdevParameter &mask() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &longitude() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &latitude() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &direction() const { return parameter(0x1f0); }
    const CNavExLogdevParameter &height() const { return parameter(0x208); }
};

class CNavExPositionInfoLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &longitude() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &latitude() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &state() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &direction() const { return parameter(0x1f0); }
    const CNavExLogdevParameter &quality() const { return parameter(0x208); }
    const CNavExLogdevParameter &height() const { return parameter(0x220); }
    const CNavExLogdevParameter &satellites() const { return parameter(0x238); }
    const CNavExLogdevParameter &slope() const { return parameter(0x250); }
    const CNavExLogdevParameter &speed() const { return parameter(0x268); }
    const CNavExLogdevParameter &zone() const { return parameter(0x280); }
    const CNavExLogdevParameter &zoneLetter() const { return parameter(0x298); }
    const CNavExLogdevParameter &fix() const { return parameter(0x2b0); }
    const CNavExLogdevParameter &source() const { return parameter(0x2c8); }
    const CNavExLogdevParameter &accuracy() const { return parameter(0x2e0); }
};

class CNavExVicinityDescriptionLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &description() const { return parameter(0x1f4); }
};

class CNavExMapRouteSegmentsLogdevFunction : public CNavExLogdevFunction {
public:
    int state(unsigned session) __asm__("FUN_081a34dc");
    const CMostPayload &segments(unsigned session) __asm__("FUN_081a3524");
    int setFrom(unsigned session, const CNavDataBuffer &from) __asm__("FUN_081a328c");
    int setRouteHandle(unsigned session, int routeHandle) __asm__("FUN_081a3300");
    int setCount(unsigned session, int count) __asm__("FUN_081a3378");
    int setMode(unsigned session, unsigned char mode) __asm__("FUN_081a33f0");
    int setTypes(unsigned session, const CNavDataBuffer &types) __asm__("FUN_081a3468");
};

class CNavExMapRouteSegmentChangedLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &segments() const { return parameter(0x1a8); }
};

class CNavExSelectionCriteriaLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_0818c660");
    const CMostPayload &criteria(unsigned session) __asm__("FUN_0818c6d4");
};

class CNavExLocationDescriptionTransformLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_0818cb3c");
    const CMostPayload &criteria(unsigned session) __asm__("FUN_0818cbb0");
};

class CNavExValueCountLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_0818d110");
    int count(unsigned session) __asm__("FUN_0818d184");
    int state(unsigned session) __asm__("FUN_0818d1cc");
};

class CNavExValueListLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_0818d78c");
    unsigned char state(unsigned session) __asm__("FUN_0818d800");
    int start(unsigned session) __asm__("FUN_0818d848");
    const CMostPayload &values(unsigned session) __asm__("FUN_0818d890");
};

class CNavExValueSpellLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_0818decc");
    const CHBString &spelling(unsigned session) __asm__("FUN_0818df40");
    const CHBString &characters(unsigned session) __asm__("FUN_0818df8c");
    int count(unsigned session) __asm__("FUN_0818dfd8");
};

class CNavExValueDetailLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_0818e4a4");
    const CMostPayload &detail(unsigned session) __asm__("FUN_0818e518");
};

class CNavExBestMatchLogdevFunction : public CNavExLogdevFunction {
public:
    int setMode(unsigned session, unsigned char mode) __asm__("FUN_08197518");
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_08197590");
    unsigned char state(unsigned session) __asm__("FUN_08197604");
    const CMostPayload &location(unsigned session) __asm__("FUN_0819764c");
};

class CNavExBestMatchPlusLogdevFunction : public CNavExLogdevFunction {
public:
    int setStart(unsigned session, int start) __asm__("FUN_08197edc");
    int setCount(unsigned session, int count) __asm__("FUN_08197f54");
    int setTotal(unsigned session, int total) __asm__("FUN_08197fcc");
    int setMode(unsigned session, unsigned char mode) __asm__("FUN_08198044");
    int setSorting(unsigned session, unsigned char sorting) __asm__("FUN_081980bc");
    int setFlags(unsigned session, int flags) __asm__("FUN_08198134");
    int setCriteria(unsigned session, const CNavDataBuffer &criteria) __asm__("FUN_081981ac");
    int start(unsigned session) __asm__("FUN_08198220");
    int count(unsigned session) __asm__("FUN_08198268");
    int total(unsigned session) __asm__("FUN_081982b0");
    int type(unsigned session) __asm__("FUN_081982f8");
    unsigned char state(unsigned session) __asm__("FUN_08198340");
    const CMostPayload &matches(unsigned session) __asm__("FUN_08198388");
};

class CNavExSpeechPrepareListLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(const CNavDataBuffer &criteria) __asm__("FUN_08e2e168");
    int prepare() __asm__("FUN_081a2324");
};

class CNavExSpeechListInfoLogdevFunction : public CNavExLogdevFunction {
public:
    int setCriteria(const CNavDataBuffer &criteria) __asm__("FUN_08e2e1c0");
    int prepare() __asm__("FUN_081a299c");
    const CNavExLogdevParameter &result() const { return parameter(0x1f4); }
};

class CNavExSpeechTranslateListLogdevFunction : public CNavExLogdevFunction {
public:
    int setEntries(const CNavDataBuffer &entries) __asm__("FUN_08e2e218");
    int prepare() __asm__("FUN_081a2c90");
    const CNavExLogdevParameter &result() const { return parameter(0x1f4); }
};

class CNavExSelectionCriteriaDescriptionLogdevFunction : public CNavExLogdevFunction {
public:
    const CHBString &description(unsigned session) __asm__("FUN_0818c190");
};

class CNavExValueListStatusLogdevFunction : public CNavExLogdevFunction {
public:
    const CNavExLogdevParameter &state() const { return parameter(0x1a8); }
    const CNavExLogdevParameter &type() const { return parameter(0x1c0); }
    const CNavExLogdevParameter &start() const { return parameter(0x1d8); }
    const CNavExLogdevParameter &count() const { return parameter(0x1f0); }
    const CNavExLogdevParameter &entries() const { return parameter(0x208); }
};

class CNavExLogicalDevice {
public:
    static CNavExLogicalDevice *create(int instance, void *client, int options) __asm__("FUN_080b45e8");
    CNavExTrackpointDataLogdevFunction &trackpointData() __asm__("FUN_081a912c");
    CNavExAddTrackLogdevFunction &addTrack() __asm__("FUN_081a92f4");
    CNavExWaypointInfoLogdevFunction &waypointInfo() __asm__("FUN_081a9294");
    CNavExTrackpointDataCleanLogdevFunction &trackpointDataClean() __asm__("FUN_081a915c");
    CNavExTrackpointNavigationDataLogdevFunction &trackpointNavigationData() __asm__("FUN_081a91a4");
    CNavExAddWaypointLogdevFunction &addWaypoint() __asm__("FUN_081a930c");
    CNavExTrackpointGuidanceDataLogdevFunction &trackpointGuidanceData() __asm__("FUN_081a91bc");
    CNavExTrailStoreLogdevFunction &trailStore() __asm__("FUN_081a933c");
    CNavExTrailStoreMetaInfoLogdevFunction &trailStoreMetaInfo() __asm__("FUN_081a9354");
    CNavExTrailVisibilityLogdevFunction &trailVisibility() __asm__("FUN_081a936c");
    CNavExTrailDeleteLogdevFunction &trailDelete() __asm__("FUN_081a9384");
    CNavExUserInterfaceLanguageLogdevFunction &userInterfaceLanguage() __asm__("FUN_081a8a74");
    CNavExDatabaseLanguageLogdevFunction &databaseLanguage() __asm__("FUN_081a8a9c");
    CNavExDateTimeLogdevFunction &dateTime() __asm__("FUN_081a8b78");
    CNavExVersionInfoLogdevFunction &versionInfo() __asm__("FUN_081a939c");
    CNavExPreloadDatabaseLogdevFunction &preloadDatabase() __asm__("FUN_081a8ce0");
    CNavExDiagnosisLogdevFunction &diagnosis() __asm__("FUN_081a93fc");
    CNavExDiskInfoLogdevFunction &diskInfo() __asm__("FUN_081a8b28");
    CNavExSpeechLanguageLogdevFunction &speechLanguage() __asm__("FUN_081a8f94");
    CNavExSpeechSpeakersLogdevFunction &speechSpeakers() __asm__("FUN_081a8fac");
    CNavExSignPostDescriptionLogdevFunction &signPostDescription() __asm__("FUN_081a90e4");
    CNavExLaneDescriptionLogdevFunction &laneDescription() __asm__("FUN_081a954c");
    CNavExNewTripLogdevFunction &newTrip() __asm__("FUN_081a8d08");
    CNavExTripVisibilityLogdevFunction &tripVisibility() __asm__("FUN_081a960c");
    CNavExRouteSectionsLogdevFunction &routeSections() __asm__("FUN_081a9414");
    CNavExRouteSectionChangedLogdevFunction &routeSectionChanged() __asm__("FUN_081a9444");
    CNavExNextManeuverDescriptorLogdevFunction &nextManeuverDescriptor() __asm__("FUN_081a8f1c");
    CNavExNextManeuverDescriptorExLogdevFunction &nextManeuverDescriptorEx() __asm__("FUN_081a8f34");
    CNavExActiveTripDefinitionLogdevFunction &activeTripDefinition() __asm__("FUN_081a9594");
    CNavExDeviationCalculateLogdevFunction &deviationCalculate() __asm__("FUN_081a8d6c");
    CNavExTripDeleteLogdevFunction &tripDelete() __asm__("FUN_081a95f4");
    CNavExRouteOptionsLogdevFunction &routeOptions() __asm__("FUN_081a8d1c");
    CNavExPositionSettingLogdevFunction &positionSetting() __asm__("FUN_081a8bf0");
    CNavExPositionInfoLogdevFunction &positionInfo() __asm__("FUN_081a8b8c");
    CNavExVicinityDescriptionLogdevFunction &vicinityDescription() __asm__("FUN_081a8c18");
    CNavExMapRouteSegmentsLogdevFunction &mapRouteSegments() __asm__("FUN_081a94bc");
    CNavExMapRouteSegmentChangedLogdevFunction &mapRouteSegmentChanged() __asm__("FUN_081a94d4");
    CNavExSelectionCriteriaLogdevFunction &selectionCriteria() __asm__("FUN_081a8c68");
    CNavExLocationDescriptionTransformLogdevFunction &locationDescriptionTransform() __asm__("FUN_081a8c7c");
    CNavExValueCountLogdevFunction &valueCount() __asm__("FUN_081a8c90");
    CNavExValueListLogdevFunction &valueList() __asm__("FUN_081a8ca4");
    CNavExValueSpellLogdevFunction &valueSpell() __asm__("FUN_081a8cb8");
    CNavExValueDetailLogdevFunction &valueDetail() __asm__("FUN_081a8ccc");
    CNavExBestMatchLogdevFunction &bestMatch() __asm__("FUN_081a9054");
    CNavExBestMatchPlusLogdevFunction &bestMatchPlus() __asm__("FUN_081a906c");
    CNavExSpeechPrepareListLogdevFunction &speechPrepareList() __asm__("FUN_081a945c");
    CNavExSpeechListInfoLogdevFunction &speechListInfo() __asm__("FUN_081a948c");
    CNavExSpeechTranslateListLogdevFunction &speechTranslateList() __asm__("FUN_081a94a4");
    CNavExSelectionCriteriaDescriptionLogdevFunction &selectionCriteriaDescription() __asm__("FUN_081a8c54");
    CNavExValueListStatusLogdevFunction &valueListStatus() __asm__("FUN_081a8cf4");
};

#endif
