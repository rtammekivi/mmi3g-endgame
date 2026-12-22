#ifndef CNAVEXDEVICEFUNCTIONS_H
#define CNAVEXDEVICEFUNCTIONS_H

#pragma interface

#include "CNavExDevice.h"

class CNavExWaypointListFunction : public CNavExFunction {
public:
    int start() __asm__("FUN_08e0bc20");
    int count() __asm__("FUN_08e0bc3c");
    int sorting() __asm__("FUN_08e0bc58");
    const CMostPayload &filter() __asm__("FUN_08e0bc74");
    int setState(unsigned char state) __asm__("FUN_08e0bc90");
    int setWaypoints(const CNavDataBuffer &waypoints) __asm__("FUN_08e0bcec");
};

class CNavExWaypointNavigationFunction : public CNavExFunction {
public:
    int start() __asm__("FUN_08e0d370");
    int count() __asm__("FUN_08e0d38c");
    unsigned short fields() __asm__("FUN_08e0d3a8");
    int sorting() __asm__("FUN_08e0d3c4");
    const CMostPayload &filter() __asm__("FUN_08e0d3e0");
    int setState(unsigned char state) __asm__("FUN_08e0d3fc");
    int setWaypoints(const CNavDataBuffer &waypoints) __asm__("FUN_08e0d458");
};

class CNavExWaypointImportFunction : public CNavExFunction {
public:
    unsigned short position() __asm__("FUN_08e10a74");
    unsigned short count() __asm__("FUN_08e10a90");
    const CMostPayload &track() __asm__("FUN_08e10aac");
};

class CNavExWaypointExportFunction : public CNavExFunction {
public:
    unsigned short position() __asm__("FUN_08e10d78");
    const CMostPayload &location() __asm__("FUN_08e10d94");
};

class CNavExWaypointDestinationFunction : public CNavExFunction {
public:
    int setDestination(const CNavDataBuffer &destination) __asm__("FUN_08e0df54");
};

class CNavExWaypointInfoFunction : public CNavExFunction {
public:
    int setName(const CHBString &name) __asm__("FUN_08e0f13c");
    int setDescription(const CNavDataBuffer &description) __asm__("FUN_08e0f194");
};

class CNavExWaypointSearchFunction : public CNavExFunction {
public:
    int start() __asm__("FUN_08e0c2d4");
    int count() __asm__("FUN_08e0c2f0");
    int sorting() __asm__("FUN_08e0c30c");
    const CMostPayload &filter() __asm__("FUN_08e0c328");
};

class CNavExWaypointGuidanceDataFunction : public CNavExFunction {
public:
    int setState(unsigned char state) __asm__("FUN_08e0d7dc");
    int setWaypoints(const CNavDataBuffer &waypoints) __asm__("FUN_08e0d838");
};

class CNavExNextWaypointInfoFunction : public CNavExFunction {
public:
    int setName(const CHBString &name) __asm__("FUN_08e0f3d0");
    int setDescription(const CNavDataBuffer &description) __asm__("FUN_08e0f428");
};

class CNavExTrailStoreFunction : public CNavExFunction {
public:
    int start() __asm__("FUN_08e116a4");
    int count() __asm__("FUN_08e116c0");
    unsigned short fields() __asm__("FUN_08e116dc");
    const CMostPayload &filter() __asm__("FUN_08e116f8");
};

class CNavExTrailStoreMetaInfoFunction : public CNavExFunction {
public:
    const CMostPayload &trail() __asm__("FUN_08e119c8");
};

class CNavExTrailVisibilityFunction : public CNavExFunction {
public:
    int visible() __asm__("FUN_08e11ccc");
    const CMostPayload &segment() __asm__("FUN_08e11cb0");
};

class CNavExTrailDeleteFunction : public CNavExFunction {
public:
    const CMostPayload &segment() __asm__("FUN_08e11f5c");
};

class CNavExDateTimeFunction : public CNavExFunction {
public:
    unsigned short mask() __asm__("FUN_08df90dc");
    unsigned short year() __asm__("FUN_08df90f8");
    unsigned char month() __asm__("FUN_08df9114");
    unsigned char day() __asm__("FUN_08df9130");
    unsigned char hour() __asm__("FUN_08df914c");
    unsigned char minute() __asm__("FUN_08df9168");
    unsigned char second() __asm__("FUN_08df9184");
    signed char zoneHours() __asm__("FUN_08df91a0");
    signed char zoneMinutes() __asm__("FUN_08df91bc");
    signed char dstHours() __asm__("FUN_08df91d8");
    signed char dstMinutes() __asm__("FUN_08df91f4");
    signed char offsetHours() __asm__("FUN_08df9210");
    signed char offsetMinutes() __asm__("FUN_08df922c");
    unsigned char source() __asm__("FUN_08df9248");
    int setMask(unsigned short mask) __asm__("FUN_08df9264");
    int setYear(unsigned short year) __asm__("FUN_08df92bc");
    int setMonth(unsigned char month) __asm__("FUN_08df9314");
    int setDay(unsigned char day) __asm__("FUN_08df936c");
    int setHour(unsigned char hour) __asm__("FUN_08df93c4");
    int setMinute(unsigned char minute) __asm__("FUN_08df941c");
    int setSecond(unsigned char second) __asm__("FUN_08df9474");
    int setZoneHours(signed char hours) __asm__("FUN_08df94cc");
    int setZoneMinutes(signed char minutes) __asm__("FUN_08df9524");
    int setDstHours(signed char hours) __asm__("FUN_08df957c");
    int setDstMinutes(signed char minutes) __asm__("FUN_08df95d4");
    int setOffsetHours(signed char hours) __asm__("FUN_08df962c");
    int setOffsetMinutes(signed char minutes) __asm__("FUN_08df9684");
    int setSource(unsigned char source) __asm__("FUN_08df96dc");
};

class CNavExVersionInfoFunction : public CNavExFunction {
public:
    const CMostPayload &version() __asm__("FUN_08e12184");
};

class CNavExPreloadDatabaseFunction : public CNavExFunction {
public:
    const CMostPayload &criteria() __asm__("FUN_08dff1e4");
};

class CNavExUserInterfaceLanguageFunction : public CNavExFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08df7030");
    int setRegion(unsigned char region) __asm__("FUN_08df7088");
    int setVariant(unsigned short variant) __asm__("FUN_08df70e0");
    int setState(int state) __asm__("FUN_08df7138");
};

class CNavExDatabaseLanguageFunction : public CNavExFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08df75e4");
    int setRegion(unsigned char region) __asm__("FUN_08df763c");
    int setVariant(unsigned short variant) __asm__("FUN_08df7694");
    int setState(int state) __asm__("FUN_08df76ec");
};

class CNavExSpeechLanguageFunction : public CNavExFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08e06f40");
    int setRegion(unsigned char region) __asm__("FUN_08e06f98");
    int setVariant(unsigned short variant) __asm__("FUN_08e06ff0");
    int setState(int state) __asm__("FUN_08e07048");
};

class CNavExSpeechSpeakersFunction : public CNavExFunction {
public:
    int setLanguage(unsigned char language) __asm__("FUN_08e07340");
    int setRegion(unsigned char region) __asm__("FUN_08e07398");
    int setVariant(unsigned short variant) __asm__("FUN_08e073f0");
    int setSpeakers(const CNavDataBuffer &speakers) __asm__("FUN_08e07448");
};

class CNavExLaneDescriptionFunction : public CNavExFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08e170e8");
    int setState(unsigned char state) __asm__("FUN_08e17140");
    int setLanes(const CNavDataBuffer &lanes) __asm__("FUN_08e17198");
};

class CNavExPositionSettingFunction : public CNavExFunction {
public:
    unsigned short mask() __asm__("FUN_08dfb628");
    int longitude() __asm__("FUN_08dfb644");
    int latitude() __asm__("FUN_08dfb660");
    unsigned char direction() __asm__("FUN_08dfb67c");
    unsigned short height() __asm__("FUN_08dfb698");
};

class CNavExRouteSectionsFunction : public CNavExFunction {
public:
    int routeHandle(long long key) __asm__("FUN_08e13c48");
    int count(long long key) __asm__("FUN_08e13c88");
    int mode(long long key) __asm__("FUN_08e13cc8");
    const CMostPayload &sections(long long key) __asm__("FUN_08e13d08");
    int setRouteHandle(long long key, unsigned short routeHandle) __asm__("FUN_08e13d4c");
    int setState(long long key, unsigned char state) __asm__("FUN_08e13dfc");
    int setSections(long long key, const CNavDataBuffer &sections) __asm__("FUN_08e13eac");
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08e13b40");
    int setState(unsigned char state) __asm__("FUN_08e13b98");
    int setSections(const CNavDataBuffer &sections) __asm__("FUN_08e13bf0");
};

class CNavExRouteOptionsFunction : public CNavExFunction {
public:
    unsigned short routeHandle(long long key) __asm__("FUN_08e001cc");
    unsigned char mode(long long key) __asm__("FUN_08e0020c");
    const CHBString &name(long long key) __asm__("FUN_08e0024c");
    const CMostPayload &options(long long key) __asm__("FUN_08e00290");
    unsigned short routeHandle() __asm__("FUN_08e00104");
    unsigned char mode() __asm__("FUN_08e00120");
    const CHBString &name() __asm__("FUN_08e0013c");
    const CMostPayload &options() __asm__("FUN_08e00158");
};

class CNavExDeviationSegmentsFunction : public CNavExFunction {
public:
    int routeHandle() __asm__("FUN_08e01688");
    const CMostPayload &segments() __asm__("FUN_08e016a4");
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08e016c0");
    int setSegments(const CNavDataBuffer &segments) __asm__("FUN_08e01718");
};

class CNavExDeviationCalculateFunction : public CNavExFunction {
public:
    int routeHandle() __asm__("FUN_08e0137c");
    const CMostPayload &deviation() __asm__("FUN_08e01398");
};

class CNavExTripVisibilityFunction : public CNavExFunction {
public:
    int visible() __asm__("FUN_08e19ee0");
    const CMostPayload &segment() __asm__("FUN_08e19ec4");
};

class CNavExTripDefinitionFunction : public CNavExFunction {
public:
    int setTrip(const CNavDataBuffer &trip) __asm__("FUN_08e00610");
};

class CNavExRouteSectionChangedFunction : public CNavExFunction {
public:
    int setRouteHandle(unsigned short routeHandle) __asm__("FUN_08e144ac");
    int setSection(const CNavDataBuffer &section) __asm__("FUN_08e14504");
    int setChange(unsigned char change) __asm__("FUN_08e1455c");
};

class CNavExMapRouteSegmentsFunction : public CNavExFunction {
public:
    int routeHandle(long long key) __asm__("FUN_08e1566c");
    int count(long long key) __asm__("FUN_08e156ac");
    int mode(long long key) __asm__("FUN_08e156ec");
    const CMostPayload &from(long long key) __asm__("FUN_08e15628");
    const CMostPayload &segments(long long key) __asm__("FUN_08e1572c");
    int setState(long long key, unsigned char state) __asm__("FUN_08e15770");
    int setSegments(long long key, const CNavDataBuffer &segments) __asm__("FUN_08e15820");
};

class CNavExSelectionCriteriaDescriptionFunction : public CNavExFunction {
public:
    int language(long long key) __asm__("FUN_08dfcab4");
    int language() __asm__("FUN_08dfca40");
    int setDescription(long long key, int description) __asm__("FUN_08dfcaf4");
    int setDescription(int description) __asm__("FUN_08dfca5c");
};

class CNavExSelectionCriteriaFunction : public CNavExFunction {
public:
    const CMostPayload &criteria(long long key) __asm__("FUN_08dfcf64");
    const CMostPayload &criteria() __asm__("FUN_08dfcef0");
    int setCriteria(long long key, const CNavDataBuffer &criteria) __asm__("FUN_08dfcfa8");
    int setCriteria(const CNavDataBuffer &criteria) __asm__("FUN_08dfcf0c");
};

class CNavExLocationDescriptionTransformFunction : public CNavExFunction {
public:
    const CMostPayload &criteria(long long key) __asm__("FUN_08dfd3a4");
    const CMostPayload &criteria() __asm__("FUN_08dfd330");
    int setLocation(long long key, const CNavDataBuffer &location) __asm__("FUN_08dfd3e8");
    int setLocation(const CNavDataBuffer &location) __asm__("FUN_08dfd34c");
};

class CNavExValueSpellFunction : public CNavExFunction {
public:
    const CMostPayload &criteria(long long key) __asm__("FUN_08dfe87c");
    const CMostPayload &criteria() __asm__("FUN_08dfe758");
    int setSpelling(long long key, const CHBString &spelling) __asm__("FUN_08dfe8c0");
    int setCharacters(long long key, const CHBString &characters) __asm__("FUN_08dfe96c");
    int setCount(long long key, int count) __asm__("FUN_08dfea18");
    int setSpelling(const CHBString &spelling) __asm__("FUN_08dfe774");
    int setCharacters(const CHBString &characters) __asm__("FUN_08dfe7cc");
    int setCount(int count) __asm__("FUN_08dfe824");
};

class CNavExValueDetailFunction : public CNavExFunction {
public:
    const CMostPayload &criteria(long long key) __asm__("FUN_08dfee88");
    const CMostPayload &criteria() __asm__("FUN_08dfee14");
    int setDetail(long long key, const CNavDataBuffer &detail) __asm__("FUN_08dfeecc");
    int setDetail(const CNavDataBuffer &detail) __asm__("FUN_08dfee30");
};

class CNavExValueCountFunction : public CNavExFunction {
public:
    const CMostPayload &criteria(long long key) __asm__("FUN_08dfd944");
    const CMostPayload &criteria() __asm__("FUN_08dfd878");
    int setCount(long long key, int count) __asm__("FUN_08dfd988");
    int setState(long long key, int state) __asm__("FUN_08dfda38");
    int setCount(int count) __asm__("FUN_08dfd894");
    int setState(int state) __asm__("FUN_08dfd8ec");
};

class CNavExValueListFunction : public CNavExFunction {
public:
    const CMostPayload &criteria(long long key) __asm__("FUN_08dfe058");
    const CMostPayload &criteria() __asm__("FUN_08dfdf30");
};

class CNavExBestMatchFunction : public CNavExFunction {
public:
    unsigned char mode(long long key) __asm__("FUN_08e08428");
    const CMostPayload &criteria(long long key) __asm__("FUN_08e08468");
    unsigned char mode() __asm__("FUN_08e08340");
    const CMostPayload &criteria() __asm__("FUN_08e0835c");
    int setState(long long key, unsigned char state) __asm__("FUN_08e084ac");
    int setLocation(long long key, const CNavDataBuffer &location) __asm__("FUN_08e0855c");
    int setState(unsigned char state) __asm__("FUN_08e08378");
    int setLocation(const CNavDataBuffer &location) __asm__("FUN_08e083d0");
};

class CNavExBestMatchPlusFunction : public CNavExFunction {
public:
    int start(long long key) __asm__("FUN_08e08fc4");
    int count(long long key) __asm__("FUN_08e09004");
    int type(long long key) __asm__("FUN_08e09044");
    unsigned char mode(long long key) __asm__("FUN_08e09084");
    unsigned char sorting(long long key) __asm__("FUN_08e090c4");
    int flags(long long key) __asm__("FUN_08e09104");
    const CMostPayload &criteria(long long key) __asm__("FUN_08e09144");
    int start() __asm__("FUN_08e08d0c");
    int count() __asm__("FUN_08e08d28");
    int type() __asm__("FUN_08e08d44");
    unsigned char mode() __asm__("FUN_08e08d60");
    int flags() __asm__("FUN_08e08d7c");
    const CMostPayload &criteria() __asm__("FUN_08e08d98");
    int setStart(long long key, int start) __asm__("FUN_08e09188");
    int setCount(long long key, int count) __asm__("FUN_08e09238");
    int setTotal(long long key, int total) __asm__("FUN_08e092e8");
    int setType(long long key, int type) __asm__("FUN_08e09398");
    int setState(long long key, unsigned char state) __asm__("FUN_08e09448");
    int setMatches(long long key, const CNavDataBuffer &matches) __asm__("FUN_08e094f8");
    int setStart(int start) __asm__("FUN_08e08db4");
    int setCount(int count) __asm__("FUN_08e08e0c");
    int setTotal(int total) __asm__("FUN_08e08e64");
    int setType(int type) __asm__("FUN_08e08ebc");
    int setState(unsigned char state) __asm__("FUN_08e08f14");
    int setMatches(const CNavDataBuffer &matches) __asm__("FUN_08e08f6c");
};

class CNavExSpeechPrepareListFunction : public CNavExFunction {
public:
    const CMostPayload &criteria() __asm__("FUN_08e14848");
};

class CNavExSpeechListInfoFunction : public CNavExFunction {
public:
    const CMostPayload &criteria() __asm__("FUN_08e14d70");
    int setEntries(const CNavDataBuffer &entries) __asm__("FUN_08e14d8c");
};

class CNavExSpeechTranslateListFunction : public CNavExFunction {
public:
    const CMostPayload &entries() __asm__("FUN_08e15044");
    int setEntries(const CNavDataBuffer &entries) __asm__("FUN_08e15060");
};

class CNavExValueListStatusFunction : public CNavExFunction {
public:
    int setEntries(const CNavDataBuffer &entries) __asm__("FUN_08dff704");
    int setState(int state) __asm__("FUN_08dff5a4");
    int setType(int type) __asm__("FUN_08dff5fc");
    int setStart(int start) __asm__("FUN_08dff654");
    int setCount(int count) __asm__("FUN_08dff6ac");
};

class CNavExRemoteDevice {
public:
    static CNavExRemoteDevice *create(int instance, void *client, int options) __asm__("FUN_081bb6bc");
    CNavExWaypointListFunction &waypointList() { return *(CNavExWaypointListFunction *)(m_0 + 0xc27c); }
    CNavExWaypointNavigationFunction &waypointNavigation() { return *(CNavExWaypointNavigationFunction *)(m_0 + 0xcdf4); }
    CNavExWaypointImportFunction &waypointImport() { return *(CNavExWaypointImportFunction *)(m_0 + 0xea10); }
    CNavExWaypointExportFunction &waypointExport() { return *(CNavExWaypointExportFunction *)(m_0 + 0xec00); }
    CNavExWaypointDestinationFunction &waypointDestination() { return *(CNavExWaypointDestinationFunction *)(m_0 + 0xd570); }
    CNavExWaypointInfoFunction &waypointInfo() { return *(CNavExWaypointInfoFunction *)(m_0 + 0xdef4); }
    CNavExWaypointSearchFunction &waypointSearch() { return *(CNavExWaypointSearchFunction *)(m_0 + 0xc670); }
    CNavExWaypointGuidanceDataFunction &waypointGuidanceData() { return *(CNavExWaypointGuidanceDataFunction *)(m_0 + 0xd058); }
    CNavExNextWaypointInfoFunction &nextWaypointInfo() { return *(CNavExNextWaypointInfoFunction *)(m_0 + 0xe0b4); }
    CNavExTrailStoreFunction &trailStore() { return *(CNavExTrailStoreFunction *)(m_0 + 0xf100); }
    CNavExTrailStoreMetaInfoFunction &trailStoreMetaInfo() { return *(CNavExTrailStoreMetaInfoFunction *)(m_0 + 0xf334); }
    CNavExTrailVisibilityFunction &trailVisibility() { return *(CNavExTrailVisibilityFunction *)(m_0 + 0xf520); }
    CNavExTrailDeleteFunction &trailDelete() { return *(CNavExTrailDeleteFunction *)(m_0 + 0xf6e0); }
    CNavExDateTimeFunction &dateTime() { return *(CNavExDateTimeFunction *)(m_0 + 0x2be0); }
    CNavExVersionInfoFunction &versionInfo() { return *(CNavExVersionInfoFunction *)(m_0 + 0xf888); }
    CNavExPreloadDatabaseFunction &preloadDatabase() { return *(CNavExPreloadDatabaseFunction *)(m_0 + 0x5238); }
    CNavExUserInterfaceLanguageFunction &userInterfaceLanguage() { return *(CNavExUserInterfaceLanguageFunction *)(m_0 + 0x1864); }
    CNavExDatabaseLanguageFunction &databaseLanguage() { return *(CNavExDatabaseLanguageFunction *)(m_0 + 0x1ba0); }
    CNavExSpeechLanguageFunction &speechLanguage() { return *(CNavExSpeechLanguageFunction *)(m_0 + 0x9e38); }
    CNavExSpeechSpeakersFunction &speechSpeakers() { return *(CNavExSpeechSpeakersFunction *)(m_0 + 0x9fe4); }
    CNavExLaneDescriptionFunction &laneDescription() { return *(CNavExLaneDescriptionFunction *)(m_0 + 0x11fc4); }
    CNavExPositionSettingFunction &positionSetting() { return *(CNavExPositionSettingFunction *)(m_0 + 0x3b38); }
    CNavExRouteSectionsFunction &routeSections() { return *(CNavExRouteSectionsFunction *)(m_0 + 0x1063c); }
    CNavExRouteOptionsFunction &routeOptions() { return *(CNavExRouteOptionsFunction *)(m_0 + 0x58d0); }
    CNavExDeviationSegmentsFunction &deviationSegments() { return *(CNavExDeviationSegmentsFunction *)(m_0 + 0x665c); }
    CNavExDeviationCalculateFunction &deviationCalculate() { return *(CNavExDeviationCalculateFunction *)(m_0 + 0x649c); }
    CNavExTripVisibilityFunction &tripVisibility() { return *(CNavExTripVisibilityFunction *)(m_0 + 0x13b0c); }
    CNavExTripDefinitionFunction &tripDefinition() { return *(CNavExTripDefinitionFunction *)(m_0 + 0x5b08); }
    CNavExRouteSectionChangedFunction &routeSectionChanged() { return *(CNavExRouteSectionChangedFunction *)(m_0 + 0x10a34); }
    CNavExMapRouteSegmentsFunction &mapRouteSegments() { return *(CNavExMapRouteSegmentsFunction *)(m_0 + 0x11338); }
    CNavExSelectionCriteriaDescriptionFunction &selectionCriteriaDescription() { return *(CNavExSelectionCriteriaDescriptionFunction *)(m_0 + 0x4458); }
    CNavExSelectionCriteriaFunction &selectionCriteria() { return *(CNavExSelectionCriteriaFunction *)(m_0 + 0x461c); }
    CNavExLocationDescriptionTransformFunction &locationDescriptionTransform() { return *(CNavExLocationDescriptionTransformFunction *)(m_0 + 0x4820); }
    CNavExValueSpellFunction &valueSpell() { return *(CNavExValueSpellFunction *)(m_0 + 0x4e00); }
    CNavExValueDetailFunction &valueDetail() { return *(CNavExValueDetailFunction *)(m_0 + 0x5034); }
    CNavExValueCountFunction &valueCount() { return *(CNavExValueCountFunction *)(m_0 + 0x49e0); }
    CNavExValueListFunction &valueList() { return *(CNavExValueListFunction *)(m_0 + 0x4bcc); }
    CNavExBestMatchFunction &bestMatch() { return *(CNavExBestMatchFunction *)(m_0 + 0xaa78); }
    CNavExBestMatchPlusFunction &bestMatchPlus() { return *(CNavExBestMatchPlusFunction *)(m_0 + 0xacac); }
    CNavExSpeechPrepareListFunction &speechPrepareList() { return *(CNavExSpeechPrepareListFunction *)(m_0 + 0x10bf4); }
    CNavExSpeechListInfoFunction &speechListInfo() { return *(CNavExSpeechListInfoFunction *)(m_0 + 0x10f60); }
    CNavExSpeechTranslateListFunction &speechTranslateList() { return *(CNavExSpeechTranslateListFunction *)(m_0 + 0x1114c); }
    CNavExValueListStatusFunction &valueListStatus() { return *(CNavExValueListStatusFunction *)(m_0 + 0x5508); }
    CNavExFunction &routeCapabilities() { return *(CNavExFunction *)(m_0 + 0x108a0); }
    CNavExFunction &mapRouteSegmentChanged() { return *(CNavExFunction *)(m_0 + 0x115e0); }

private:
    char m_0[84880];
};

#endif
