#ifndef CSPHNAVAUDING3IMPL_H
#define CSPHNAVAUDING3IMPL_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"
#include "CLocation.h"
#include "CLocationElement.h"
#include "CNavStateContainer.h"
#include "CSPHNavLanguage.h"

struct CManeuverDistance {
    int m_0[4];
};

struct CManeuverDistanceData {
    void read(CManeuverDistance &distance) const __asm__("FUN_085ccf24");
    CManeuverDistanceData &operator=(const CManeuverDistanceData &other) __asm__("FUN_08345608");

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
    CRouteOptionsDescription();
    void convertFrom(const CNavRouteOptions &options) __asm__("FUN_085cee48");
    void read(CNavRouteOptions &options) const __asm__("FUN_085cee14");
    CHBString toString() const __asm__("FUN_085cee7c");

private:
    int m_0[2];
};

class CNavDevListener {
public:
    virtual void onNavDevUpdate();

private:
    char m_4[12];
};

class CNavVoiceListener {
public:
    virtual void onVoiceUpdate();

private:
    char m_4[120];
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

class CNavPosition {
public:
    CNavPosition();
    ~CNavPosition();
    CNavPosition &operator=(const CNavPosition &other) __asm__("FUN_08340678");
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");

private:
    int m_0[2];
};

class CRouteDestination {
public:
    const CLocation &location() const __asm__("FUN_0811e52c");
    const CLocation &detail() const __asm__("FUN_0811e53c");
    const CLocation &guidable() const __asm__("FUN_081270ee");
    void setLocation(const CLocation &location) __asm__("FUN_08344ad4");
    void setDetail(const CLocation &detail) __asm__("FUN_0810f558");
    void setGuidable(const CLocation &guidable) __asm__("FUN_0810f570");
    CHBString toString() const __asm__("FUN_0833f418");
};

class CRoute {
public:
    CRoute();
    ~CRoute();
    int count() const __asm__("FUN_08127124");
    const CRouteDestination &at(int index) const __asm__("FUN_08135994");
    CRouteDestination &at(int index) __asm__("FUN_08135994");
    const CRouteDestination &location(int index) const __asm__("FUN_0812fcb0");

    CRoute &operator=(const CRoute &other) __asm__("FUN_0833f170");

private:
    int m_0[34];
};

class CDestination {
public:
    CDestination();
    CDestination(const CLocation &location, const CHBString &title);
    ~CDestination();
    CHBString toString() const __asm__("FUN_08344cbc");

private:
    int m_0[25];
};

class CDestinationDescription {
public:
    void read(CDestination &destination) const __asm__("FUN_085cff28");
};

class CTurn {
public:
    CHBString toString() const __asm__("FUN_085ce5d8");
};

struct CTurnList {
    CTurnList();
    ~CTurnList();
    const CTurn &at(int index) const __asm__("FUN_08574d0c");
    int count() const { return m_count; }

    int m_count;
    int m_4[13];
};

class CCalculatedRoute {
public:
    CHBString toString() const __asm__("FUN_085cc9a8");
};

struct CCalculatedRouteList {
    const CCalculatedRoute &at(int index) const __asm__("FUN_08563d6c");
    int count() const { return m_count; }

    int m_count;
};

struct CLocationDescription {
    void read(CLocation &location) const __asm__("FUN_085cd264");
    int isValid() const { return m_isValid; }

    int m_isValid;
    int m_4[7];
};

struct CLocationDescriptions {
    char m_0[8];
    CLocationDescription m_location;
    CLocationDescription m_detail;
    CLocationDescription m_guidable;
};

struct CTransformDescription {
    void read(CLocation &location) const __asm__("FUN_085d06c8");

    int m_0[8];
};

struct CTransformDescriptions {
    CTransformDescriptions();
    ~CTransformDescriptions();
    CTransformDescriptions &operator=(const CTransformDescriptions &other) __asm__("FUN_085655c4");
    void convertFrom(const CDestination &destination) __asm__("FUN_085d0308");
    CHBString toString() const __asm__("FUN_085cfb5c");

    char m_0[8];
    CTransformDescription m_location;
    CTransformDescription m_detail;
    CTransformDescription m_guidable;
};

struct CRouteStation {
    CHBString toString() const __asm__("FUN_085cf844");

    char m_0[72];
    CLocationDescription m_location;
    CRouteOptionsDescription m_options;
};

class CRouteDescription {
public:
    CRouteDescription();
    CRouteDescription(const CRouteDescription &other);
    ~CRouteDescription();
    CRouteDescription &operator=(const CRouteDescription &other) __asm__("FUN_0856acd0");
    CRouteStation &at(int index) __asm__("FUN_0856a1e0");
    const CRouteStation &at(int index) const __asm__("FUN_08574eec");
    const int &count() const { return m_count; }
    int size() const { return m_count; }
    void remove(int index, int isKept) __asm__("FUN_08577a74");
    void read(CRoute &route) const __asm__("FUN_085cf08c");
    void write(const CRoute &route) __asm__("FUN_085cf6d4");

    int m_count;
    int m_4[33];
    int m_current;
};

class CPoiValue {
public:
    CHBString toString() const __asm__("FUN_085cebc4");

    char m_0[48];
    int m_category;
};

struct CPoiValueList {
    CPoiValueList();
    ~CPoiValueList();
    CPoiValueList &operator=(const CPoiValueList &other) __asm__("FUN_08578aac");
    CPoiValue &at(int index) __asm__("FUN_08574cd4");
    const CPoiValue &at(int index) const __asm__("FUN_08574cd4");
    int count() const { return m_count; }

    int m_count;
    int m_4[19];
};

class CSelectionCriterionList {
public:
    CSelectionCriterionList();
    ~CSelectionCriterionList();
    CSelectionCriterionList &operator=(const CSelectionCriterionList &other) __asm__("FUN_080d6bd4");
    const int &at(int index) const __asm__("FUN_0806baf8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CHmiCriterionList {
public:
    CHmiCriterionList();
    ~CHmiCriterionList();

private:
    int m_0[4];
};

class CSpellerValueList {
public:
    CSpellerValueList();
    ~CSpellerValueList();
    CSpellerValueList &operator=(const CSpellerValueList &other) __asm__("FUN_08140ab4");
    void read(CPoiValueList &values) const __asm__("FUN_085ce2dc");

private:
    int m_0[22];
};

class CCardAddress {
public:
    CCardAddress();
    ~CCardAddress();
    const CHBString &street() const __asm__("FUN_085bf7a4");
    const CHBString &town() const __asm__("FUN_085bf7d0");
    const CHBString &country() const __asm__("FUN_085bf7fc");
    const CHBString &zipCode() const __asm__("FUN_085bf880");

private:
    int m_0[12];
};

class CCardPosition {
public:
    CCardPosition();
    ~CCardPosition();
    const CHBString &text() const __asm__("FUN_085bd350");

private:
    int m_0[5];
};

class CAddressCard {
public:
    int address(CCardAddress &address, const int &index) const __asm__("FUN_085bdf78");
    int position(CCardPosition &position, const int &index) const __asm__("FUN_085be058");
    const int &addressCount() const { return m_addressCount; }

private:
    char m_0[88];
    int m_addressCount;
};

struct CNavSegmentKey {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

class CNavSegmentKeyList {
public:
    CNavSegmentKeyList();
    ~CNavSegmentKeyList();
    void append(const CNavSegmentKey &key) __asm__("FUN_08576a88");

private:
    int m_0[7];
};

struct CRouteSegmentKey {
    void read(CNavSegmentKey &key) const __asm__("FUN_085ccf44");

    int m_0[4];
};

class CRoadInfoData;

class CRoadInfo {
public:
    int kind() const __asm__("FUN_08337270");
    int itemType() const __asm__("FUN_08337404");
    int junctionType() const __asm__("FUN_08337308");
    int hasAttribute(int attribute) const __asm__("FUN_08336f4c");
    const CHBString &name(int type) const __asm__("FUN_08336fa8");
    const CHBString &number() const __asm__("FUN_08337080");
};

class CRoadInfoList {
public:
    CRoadInfoList(const CRoadInfoData &data);
    ~CRoadInfoList();
    void sort() __asm__("FUN_08337d54");
    int count() const __asm__("FUN_08336c18");
    const CRoadInfo &at(int index) const __asm__("FUN_08336ec4");

private:
    int m_0[13];
};

struct CRouteCostSection {
    const CRoadInfoData &roads() const { return reinterpret_cast<const CRoadInfoData &>(m_roads); }

    CHBString toString() const __asm__("FUN_0833af28");
    int segmentationStatus() const __asm__("FUN_0833ac5c");

    int m_0;
    int m_state;
    int m_8;
    CRouteSegmentKey m_key;
    char m_28[28];
    int m_routeId;
    unsigned int m_60 : 5;
    unsigned int m_isTimeRestricted : 1;
    unsigned int m_66 : 4;
    unsigned int m_hasTunnel : 1;
    unsigned int m_71 : 3;
    unsigned int m_hasFerry : 1;
    unsigned int m_75 : 17;
    int m_64;
    int m_distance;
    int m_72;
    int m_time;
    char m_80[84];
    CNavPosition m_start;
    CNavPosition m_end;
    char m_180[8];
    CHBString m_intersection;
    char m_192[48];
    char m_roads[24];
    int m_motorway;
    int m_toll;
};

class CNavLocationList {
public:
    int count() const { return m_count; }
    CLocation &operator[](int index) __asm__("FUN_08149668");
    void remove(int first, int last) __asm__("FUN_081496e4");

private:
    int m_count;
    int m_4[4];
};

struct CRouteCostEntry : public CRouteCostSection {
    CRouteCostEntry();
    ~CRouteCostEntry();

    unsigned int m_272 : 3;
    unsigned int m_hasRestriction : 1;
    unsigned int m_hasTimeRestriction : 1;
    unsigned int m_isTimeDependent : 1;
    unsigned int m_278 : 4;
    unsigned int m_isTunnel : 1;
    unsigned int m_283 : 2;
    unsigned int m_isCarTrain : 1;
    unsigned int m_isFerry : 1;
    unsigned int m_287 : 17;
    CNavLocationList m_pois;
    int m_296[18];
};

struct CRouteListElement {
    CRouteListElement();

    int m_startDistance;
    int m_endDistance;
    int m_startEta;
    CHBString m_name;
    int m_hasInterchange;
};

class CRouteListElements {
public:
    CRouteListElements();
    ~CRouteListElements();
    void append(const CRouteListElement &element) __asm__("FUN_0857855c");

private:
    int m_0[8];
};

struct CRouteCostList {
    CRouteCostList();
    CRouteCostList(const CRouteCostList &other);
    ~CRouteCostList();
    CRouteCostList &operator=(const CRouteCostList &other) __asm__("FUN_08100aec");
    int size() const { return m_count; }
    CRouteCostSection &at(int index) __asm__("FUN_08162d44");
    const CRouteCostSection &at(int index) const __asm__("FUN_08132548");
    const int &count() const { return m_count; }

    int m_count;
    char m_4[376];
};

struct CCalculatedRouteCosts {
    CCalculatedRouteCosts();

    int m_distance;
    int m_time;
    int m_motorway;
    int m_toll;
    int m_hasTunnel;
    int m_hasFerry;
    int m_isTimeRestricted;
    int m_isTimeDependent;
    int m_hasTimeRestriction;
    int m_hasRestriction;
    unsigned int m_calculationState;
    CNavSegmentKeyList m_segments;
};

class CCalculatedCostsList {
public:
    CCalculatedCostsList();
    ~CCalculatedCostsList();
    void append(const CCalculatedRouteCosts &costs) __asm__("FUN_0857b3c8");

private:
    int m_0[21];
};

class CCalculationStates {
public:
    unsigned int &operator[](int index) __asm__("FUN_0813cdb4");

private:
    int m_0[38];
};

struct CCalculatedRouteEntry {
    unsigned int state(int index) { return m_states[index]; }

    int m_0;
    CCalculationStates m_states;
    CRouteCostList m_sections;
};

class CCalculatedRouteEntries {
public:
    CCalculatedRouteEntries(const CCalculatedRouteEntries &other);
    ~CCalculatedRouteEntries();
    const int &count() const { return m_count; }
    CCalculatedRouteEntry &operator[](int index) __asm__("FUN_0813be04");

private:
    int m_count;
    int m_4[136];
};

struct CRouteCosts {
    int m_distance;
    int m_time;
    int m_motorway;
    int m_toll;
    int m_hasTunnel;
    int m_hasFerry;
    int m_isTimeRestricted;
    int m_28[11];
};

struct CRouteCostChange {
    CRouteCostChange();
    ~CRouteCostChange();
    CHBString toString() const __asm__("FUN_085cc5ec");

    CRouteCosts m_changed;
    CRouteCosts m_original;
    int m_distance;
    int m_startLongitude;
    int m_endLongitude;
    int m_startLatitude;
    int m_endLatitude;
};

class CRouteCostChangeInfo;

class CRouteCostDistance {
public:
    CRouteCostDistance &operator=(const CRouteCostChangeInfo &other) __asm__("FUN_08339140");
    int value() const __asm__("FUN_0856f780");

private:
    int m_0[7];
};

class CHBStringQueue {
public:
    void append(const CHBString &value) __asm__("FUN_08064d54");
    const CHBString &at(int index) const __asm__("FUN_080643b4");
    const int &count() const { return m_count; }

    void remove(int index, int isKept) __asm__("FUN_080b4860");

    int m_count;
    int m_4[3];
};

class CNavTravelTime {
public:
    CNavTravelTime(const CNavTravelTime &other);
    int seconds() const __asm__("FUN_0856f770");

private:
    int m_0[4];
};

class CNavTitle {
public:
    CHBString toString() const __asm__("FUN_0833a4f8");
};

class CNavTitleList {
public:
    int count() const { return m_count; }
    const CNavTitle &at(int index) const __asm__("FUN_081311ac");

private:
    int m_count;
    int m_4[5];
};

class CHmiLaneInfoList;

class CNavLaneInfo {
public:
    CHBString toString() const __asm__("FUN_085cc1b4");
};

class CNavLaneInfoList {
public:
    CNavLaneInfoList();
    ~CNavLaneInfoList();
    int count() const { return m_count; }
    const CNavLaneInfo &at(int index) const __asm__("FUN_08574b18");

private:
    int m_count;
    int m_4[15];
};

class CHmiManeuverElementList;

struct CNavManeuverElement {
    CHBString toString() const __asm__("FUN_085ceb54");

    int m_type;
};

class CNavManeuverElementList {
public:
    CNavManeuverElementList();
    ~CNavManeuverElementList();
    int count() const { return m_count; }
    const CNavManeuverElement &at(int index) const __asm__("FUN_08574b50");

private:
    int m_count;
    int m_4[4];
};

class CTransformDescriptionsList {
public:
    ~CTransformDescriptionsList();
    void append(const CTransformDescriptions &descriptions) __asm__("FUN_0856b2b8");

private:
    int m_0[29];
};

struct CNavManeuverPoi {
    CNavManeuverPoi();

    int m_distance;
    int m_time;
    CTransformDescriptionsList m_locations;
};

class CNavManeuverPois {
public:
    CNavManeuverPois();
    ~CNavManeuverPois();
    void append(const CNavManeuverPoi &poi) __asm__("FUN_08579130");

private:
    int m_0[34];
};

class CNavDevCtrl {
public:
    void requestRG_Stop() __asm__("FUN_08176c94");
    int addLastDestination(CNavDevListener *listener, const CDestination &destination,
                           const CHBString &title) __asm__("FUN_08175714");
    int replaceLastDestination(CNavDevListener *listener, int id, const CDestination &destination,
                               const CHBString &title) __asm__("FUN_081758cc");
    int addRecentRoute(CNavDevListener *listener, const CRoute &route, const CHBString &title)
        __asm__("FUN_08175954");
    int replaceRecentRoute(CNavDevListener *listener, int id, const CRoute &route,
                           const CHBString &title) __asm__("FUN_08175b10");
    void setDemute(int demute) __asm__("FUN_0817563c");
    void setListOptions(const int &listType, int enable, int minSegments, int maxSegments, int minDistance,
                        int maxDistance, int shrinkList) __asm__("FUN_08175d48");
    void setDefaultRouteOptions(const CNavRouteOptions &options) __asm__("FUN_08175c6c");
    int getLiState(CNavDevListener *listener, int a) __asm__("FUN_08175ddc");
    int getSpellerState(CNavDevListener *listener, int a) __asm__("FUN_08176814");
    void setRouteOptions(const CNavRouteOptions &options) __asm__("FUN_08176c04");
    void startGuidance(const CRoute &route) __asm__("FUN_08176c4c");
    int getCurrentRoute(CRoute &route) const
    {
        int status = m_currentRouteStatus;
        route = m_currentRoute;
        return status;
    }
    int calculateNextRoute(CNavDevListener *listener) __asm__("FUN_08176fa8");
    int calculateRoute(CNavDevListener *listener, const CRoute &route) __asm__("FUN_08177108");

    bool getPoiValues(CSpellerValueList &values) const
    {
        int status = m_poiValuesStatus;
        values = m_poiValues;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiCount(int &count) const
    {
        int status = m_poiCountStatus;
        count = m_poiCount;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispReturnCode(int &returnCode) const
    {
        int status = m_lispReturnCodeStatus;
        returnCode = m_lispReturnCode;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiReturnCode(int &returnCode) const
    {
        int status = m_poiReturnCodeStatus;
        returnCode = m_poiReturnCode;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispInput(CHBString &value) const
    {
        int status = m_lispInputStatus;
        value = m_lispInput;
        if (status == 2)
            return true;
        return false;
    }
    bool getCriterion(int &value) const
    {
        int status = m_criterionStatus;
        value = m_criterion;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispFullMatch(int &value) const
    {
        int status = m_lispFullMatchStatus;
        value = m_isLispFullMatch;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispUndoAvailable(int &value) const
    {
        int status = m_lispUndoStatus;
        value = m_isLispUndoAvailable;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispValidCharacters(CHBString &value) const
    {
        int status = m_lispValidCharactersStatus;
        value = m_lispValidCharacters;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispFirstCriterion(int &value) const
    {
        int status = m_lispFirstCriterionStatus;
        value = m_lispFirstCriterion;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispSecondCriterion(int &value) const
    {
        int status = m_lispSecondCriterionStatus;
        value = m_lispSecondCriterion;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispActive(int &value) const
    {
        int status = m_lispActiveStatus;
        value = m_isLispActive;
        if (status == 2)
            return true;
        return false;
    }
    bool getLispAmbiguous(int &value) const
    {
        int status = m_lispAmbiguousStatus;
        value = m_isLispAmbiguous;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiInput(CHBString &value) const
    {
        int status = m_poiInputStatus;
        value = m_poiInput;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiCriterion(int &value) const
    {
        int status = m_poiCriterionStatus;
        value = m_poiCriterion;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiFullMatch(int &value) const
    {
        int status = m_poiFullMatchStatus;
        value = m_isPoiFullMatch;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiUndoAvailable(int &value) const
    {
        int status = m_poiUndoStatus;
        value = m_isPoiUndoAvailable;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiValidCharacters(CHBString &value) const
    {
        int status = m_poiValidCharactersStatus;
        value = m_poiValidCharacters;
        if (status == 2)
            return true;
        return false;
    }
    bool getRefinementRequired(int &value) const
    {
        int status = m_refinementStatus;
        value = m_isRefinementRequired;
        if (status == 2)
            return true;
        return false;
    }
    bool getLocation(CLocation &value) const
    {
        int status = m_locationStatus;
        value = m_location;
        if (status == 2)
            return true;
        return false;
    }
    bool getValidDestination(int &value) const
    {
        int status = m_validDestinationStatus;
        value = m_isValidDestination;
        if (status == 2)
            return true;
        return false;
    }
    bool getStreetListAvailable(int &value) const
    {
        int status = m_streetListStatus;
        value = m_isStreetListAvailable;
        if (status == 2)
            return true;
        return false;
    }
    bool getTownListAvailable(int &value) const
    {
        int status = m_townListStatus;
        value = m_isTownListAvailable;
        if (status == 2)
            return true;
        return false;
    }
    bool getCriteria(CSelectionCriterionList &value) const
    {
        int status = m_criteriaStatus;
        value = m_criteria;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiContext(CLocation &value) const
    {
        int status = m_poiContextStatus;
        value = m_poiContext;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiDetail(CLocation &value) const
    {
        int status = m_poiDetailStatus;
        value = m_poiDetail;
        if (status == 2)
            return true;
        return false;
    }
    bool getPoiValidDestination(int &value) const
    {
        int status = m_poiValidDestinationStatus;
        value = m_isPoiValidDestination;
        if (status == 2)
            return true;
        return false;
    }
    int lispActiveStatus() const { return m_lispActiveStatus; }
    int isLispActive() const { return m_isLispActive; }
    int lispValuesStatus() const { return m_lispValuesStatus; }
    const CSpellerValueList &lispValues() const { return m_lispValues; }
    int lispCountStatus() const { return m_lispCountStatus; }
    int lispCount() const { return m_lispCount; }
    int poiValuesStatus() const { return m_poiValuesStatus; }
    const CSpellerValueList &poiValues() const { return m_poiValues; }
    int poiCountStatus() const { return m_poiCountStatus; }
    int poiCount() const { return m_poiCount; }
    int poiContextStatus() const { return m_poiContextStatus; }
    const CLocation &poiContext() const { return m_poiContext; }
    int locationStatus() const { return m_locationStatus; }
    const CLocation &location() const { return m_location; }
    int criterionStatus() const { return m_criterionStatus; }
    int criterion() const { return m_criterion; }
    int liStateStatus() const { return m_liStateStatus; }
    const CNavStateContainer &liState() const { return m_liState; }
    int poiStateStatus() const { return m_poiStateStatus; }
    const CNavStateContainer &poiState() const { return m_poiState; }

    int recentRoutesStatus() const { return m_recentRoutesStatus; }
    const int &isAdrSpeaking(int &status) const
    {
        status = m_adrSpeakingStatus;
        return m_isAdrSpeaking;
    }
    const int &adrMode(int &status) const
    {
        status = m_adrModeStatus;
        return m_adrMode;
    }
    const int &isAccessingDisk(int &status) const
    {
        status = m_accessingDiskStatus;
        return m_isAccessingDisk;
    }
    const CNavTitleList &lastDestinations(int &status) const
    {
        status = m_lastDestinationsStatus;
        return m_lastDestinations;
    }
    const CNavTitleList &recentRoutes(int &status) const
    {
        status = m_recentRoutesStatus;
        return m_recentRoutes;
    }
    const int &isDemoModeEnabled(int &status) const
    {
        status = m_demoModeStatus;
        return m_isDemoModeEnabled;
    }
    const int &metricSystem(int &status) const
    {
        status = m_metricSystemStatus;
        return m_metricSystem;
    }
    const int &isStreetNameFirst(int &status) const
    {
        status = m_streetNameFirstStatus;
        return m_isStreetNameFirst;
    }
    const int &isStreetNameInCity(int &status) const
    {
        status = m_streetNameInCityStatus;
        return m_isStreetNameInCity;
    }
    const int &isSpellerActive(int &status) const
    {
        status = m_spellerActiveStatus;
        return m_isSpellerActive;
    }
    const int &sortOrder(int &status) const
    {
        status = m_sortOrderStatus;
        return m_sortOrder;
    }
    const CHBString &currentStreet(int &status) const
    {
        status = m_currentStreetStatus;
        return m_currentStreet;
    }
    const int &isRgActive(int &status) const
    {
        status = m_rgActiveStatus;
        return m_isRgActive;
    }
    const int &isRgStopped(int &status) const
    {
        status = m_rgStoppedStatus;
        return m_isRgStopped;
    }
    const CNavTravelTime &travelTime(int &status) const
    {
        status = m_travelTimeStatus;
        return m_travelTime;
    }
    const CHmiLaneInfoList &lanes(int &status) const
    {
        status = m_lanesStatus;
        return reinterpret_cast<const CHmiLaneInfoList &>(m_lanes);
    }
    const CRouteCostList &majorRoads(int &status) const
    {
        status = m_majorRoadsStatus;
        return m_majorRoads;
    }
    const CRouteCostList &motorwayExits(int &status) const
    {
        status = m_motorwayExitsStatus;
        return m_motorwayExits;
    }
    const int &airDistance(int &status) const
    {
        status = m_airDistanceStatus;
        return m_airDistance;
    }
    const unsigned char &direction(int &status) const
    {
        status = m_directionStatus;
        return m_direction;
    }
    const int &distance(int &status) const
    {
        status = m_distanceStatus;
        return m_distance;
    }
    const CManeuverDistanceData &maneuverDistance(int &status) const
    {
        status = m_maneuverDistanceStatus;
        return m_maneuverDistance;
    }
    const CHmiManeuverElementList &maneuverElements(int &status) const
    {
        status = m_maneuverElementsStatus;
        return reinterpret_cast<const CHmiManeuverElementList &>(m_maneuverElements);
    }
    const int &reachedDestinations(int &status) const
    {
        status = m_reachedDestinationsStatus;
        return m_reachedDestinations;
    }
    const CRouteCostList &poisOnRoute(int &status) const
    {
        status = m_poisOnRouteStatus;
        return m_poisOnRoute;
    }
    const CHBString &turnToStreet(int &status) const
    {
        status = m_turnToStreetStatus;
        return m_turnToStreet;
    }
    const CNavRouteOptions &unfulfilledOptions(int &status) const
    {
        status = m_unfulfilledOptionsStatus;
        return m_unfulfilledOptions;
    }
    const CNavRouteOptions &routeOptions(int &status) const
    {
        status = m_routeOptionsStatus;
        return m_routeOptions;
    }
    const int &calculationStatus(int &status) const
    {
        status = m_calculationStatusStatus;
        return m_calculationStatus;
    }
    const CCalculatedRouteEntries &calculatedRoutes(int &status) const
    {
        status = m_calculatedRoutesStatus;
        return m_calculatedRoutes;
    }
    const CDestination &lastDestination(int &status) const
    {
        status = m_lastDestinationStatus;
        return m_lastDestination;
    }
    const CRoute &recentRoute(int &status) const
    {
        status = m_recentRouteStatus;
        return m_recentRoute;
    }
    const int &itemId(int &status) const
    {
        status = m_itemIdStatus;
        return m_itemId;
    }
    const CDestination &poiDetails(int &status) const
    {
        status = m_poiDetailsStatus;
        return m_poiDetails;
    }
    const int &returnCode(int &status) const
    {
        status = m_poiReturnCodeStatus;
        return m_poiReturnCode;
    }
    const int &responseCode(int &status) const
    {
        status = m_lispReturnCodeStatus;
        return m_lispReturnCode;
    }
    const CLocation &location(int &status) const
    {
        status = m_locationStatus;
        return m_location;
    }
    const CLocation &poiDetail(int &status) const
    {
        status = m_poiDetailStatus;
        return m_poiDetail;
    }
    const int &isPoiValidDestination(int &status) const
    {
        status = m_poiValidDestinationStatus;
        return m_isPoiValidDestination;
    }
    const int &isValidDestination(int &status) const
    {
        status = m_validDestinationStatus;
        return m_isValidDestination;
    }
    const int &isZipCodeStreetListAvailable(int &status) const
    {
        status = m_streetListStatus;
        return m_isStreetListAvailable;
    }

private:
    char m_0[100];
    int m_isAdrSpeaking;
    int m_adrMode;
    int m_isAccessingDisk;
    CNavTitleList m_lastDestinations;
    CNavTitleList m_recentRoutes;
    char m_160[12];
    int m_isDemoModeEnabled;
    char m_176[16];
    int m_metricSystem;
    char m_196[4];
    CSelectionCriterionList m_criteria;
    CLocation m_location;
    char m_248[4];
    int m_isRefinementRequired;
    int m_isStreetNameFirst;
    int m_isStreetNameInCity;
    int m_isValidDestination;
    int m_isStreetListAvailable;
    int m_isTownListAvailable;
    CHBString m_lispInput;
    int m_criterion;
    char m_284[8];
    int m_isSpellerActive;
    int m_isLispFullMatch;
    int m_isLispUndoAvailable;
    int m_lispFirstCriterion;
    int m_lispSecondCriterion;
    int m_isLispActive;
    int m_isLispAmbiguous;
    CHBString m_lispValidCharacters;
    CSpellerValueList m_lispValues;
    int m_lispCount;
    char m_416[148];
    CHBString m_poiInput;
    CLocation m_poiContext;
    int m_poiCriterion;
    CLocation m_poiDetail;
    char m_636[8];
    int m_isPoiFullMatch;
    char m_648[4];
    int m_isPoiUndoAvailable;
    int m_isPoiValidDestination;
    char m_660[104];
    int m_sortOrder;
    CHBString m_poiValidCharacters;
    CSpellerValueList m_poiValues;
    int m_poiCount;
    CRoute m_currentRoute;
    CHBString m_currentStreet;
    char m_1004[404];
    int m_isRgActive;
    int m_isRgStopped;
    CNavTravelTime m_travelTime;
    char m_lanes[64];
    CRouteCostList m_majorRoads;
    char m_1876[84];
    CRouteCostList m_motorwayExits;
    int m_airDistance;
    unsigned char m_direction;
    char m_2345[3];
    int m_distance;
    char m_2352[8];
    CManeuverDistanceData m_maneuverDistance;
    char m_maneuverElements[48];
    int m_reachedDestinations;
    CRouteCostList m_poisOnRoute;
    char m_2808[540];
    CHBString m_turnToStreet;
    CNavRouteOptions m_unfulfilledOptions;
    char m_3364[120];
    CNavRouteOptions m_routeOptions;
    char m_3496[8];
    int m_calculationStatus;
    CCalculatedRouteEntries m_calculatedRoutes;
    char m_4056[256];
    int m_rgActiveStatus;
    int m_rgStoppedStatus;
    int m_turnToStreetStatus;
    int m_currentStreetStatus;
    int m_maneuverDistanceStatus;
    int m_maneuverElementsStatus;
    int m_recentRoutesStatus;
    char m_4340[4];
    int m_currentRouteStatus;
    int m_directionStatus;
    int m_airDistanceStatus;
    int m_lanesStatus;
    int m_unfulfilledOptionsStatus;
    char m_4364[4];
    int m_distanceStatus;
    int m_locationStatus;
    int m_lispValidCharactersStatus;
    int m_validDestinationStatus;
    int m_criteriaStatus;
    int m_spellerActiveStatus;
    int m_lispValuesStatus;
    int m_criterionStatus;
    int m_lispInputStatus;
    char m_4404[4];
    int m_refinementStatus;
    int m_lispCountStatus;
    int m_lispFullMatchStatus;
    char m_4420[8];
    int m_lispUndoStatus;
    int m_demoModeStatus;
    int m_townListStatus;
    int m_streetListStatus;
    int m_accessingDiskStatus;
    int m_adrSpeakingStatus;
    int m_adrModeStatus;
    int m_lispActiveStatus;
    int m_lispFirstCriterionStatus;
    int m_lispSecondCriterionStatus;
    int m_lispAmbiguousStatus;
    char m_4472[4];
    int m_metricSystemStatus;
    char m_4480[12];
    int m_lastDestinationsStatus;
    char m_4496[4];
    int m_poiUndoStatus;
    int m_poiInputStatus;
    char m_4508[4];
    int m_poiContextStatus;
    int m_poiValidDestinationStatus;
    int m_poiFullMatchStatus;
    int m_poiValidCharactersStatus;
    int m_poiCountStatus;
    int m_poiValuesStatus;
    int m_sortOrderStatus;
    char m_4540[8];
    int m_poiCriterionStatus;
    int m_poiDetailStatus;
    char m_4556[4];
    int m_routeOptionsStatus;
    char m_4564[4];
    int m_reachedDestinationsStatus;
    char m_4572[40];
    int m_calculationStatusStatus;
    char m_4616[4];
    int m_calculatedRoutesStatus;
    char m_4624[4];
    int m_streetNameFirstStatus;
    int m_streetNameInCityStatus;
    char m_4636[16];
    int m_travelTimeStatus;
    int m_poisOnRouteStatus;
    char m_4660[12];
    int m_majorRoadsStatus;
    char m_4676[4];
    int m_motorwayExitsStatus;
    int m_recentRouteStatus;
    int m_lispReturnCodeStatus;
    int m_liStateStatus;
    char m_4696[4];
    int m_itemIdStatus;
    int m_lastDestinationStatus;
    int m_poiStateStatus;
    int m_poiDetailsStatus;
    char m_4716[4];
    int m_poiReturnCodeStatus;
    char m_4724[16];
    int m_poiReturnCode;
    char m_4744[116];
    CDestination m_lastDestination;
    char m_4960[152];
    CRoute m_recentRoute;
    char m_5248[4];
    int m_itemId;
    CDestination m_poiDetails;
    char m_5356[4];
    CNavStateContainer m_liState;
    int m_lispReturnCode;
    CNavStateContainer m_poiState;
};

class CNavManeuvers;

class CNavByteArray {
public:
    const unsigned char *data() const __asm__("FUN_0807d964");
    const unsigned char &operator[](int index) const __asm__("FUN_08085ec0");
    const int &count() const { return m_count; }
    unsigned int size() const { return m_size; }

private:
    int m_count;
    int m_4[3];
    unsigned int m_size;
};

class CNavByteList {
public:
    CNavByteList();
    ~CNavByteList();
    CNavByteList &operator=(const CNavByteArray &other) __asm__("FUN_08086194");
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct CNavTestRoute {
    int m_0;
};

struct CNavManeuverData {
    int m_0;
};

class CRouteCostChangeInfo {
public:
    CHBString toString() const __asm__("FUN_08338c9c");

private:
    int m_0[7];
};

struct CRouteBlocks {
    int m_count;
};

struct CNavMatchResult {
    CNavMatchResult();
    ~CNavMatchResult();

    int m_0[2];
    CTransformDescription m_location;
    int m_40[16];
    CNavByteList m_states;
};

class CNavVoiceCtrl {
public:
    void trigger(const CHBString &command, int priority) __asm__("FUN_08105d9c");
    int matchAddress(CNavVoiceListener *listener, const CLocation &location, unsigned char cardId)
        __asm__("FUN_08106448");
    int send(CNavVoiceListener *listener, const CHBString &command) __asm__("FUN_08105fb0");
    void skipRrdAnnouncement() __asm__("FUN_08106968");
    int routeStatus() const { return m_routeStatus; }
    const int &guidanceState(int &status) const
    {
        status = m_guidanceStateStatus;
        return m_guidanceState;
    }
    const unsigned int &timeToDestination(int &status) const
    {
        status = m_timeToDestinationStatus;
        return m_timeToDestination;
    }
    const CLocation &details(int &status) const
    {
        status = m_detailsStatus;
        return m_details;
    }
    const int &isRrdActive(int &status) const
    {
        status = m_rrdActiveStatus;
        return m_isRrdActive;
    }
    const int &isBlockActive(int &status) const
    {
        status = m_blockActiveStatus;
        return m_isBlockActive;
    }
    const int &testCommand(int &status) const
    {
        status = m_testCommandStatus;
        return m_testCommand;
    }
    const CNavTestRoute &testRoute(int &status) const
    {
        status = m_testRouteStatus;
        return m_testRoute;
    }
    const CNavByteArray &maneuverDescriptor(int &status) const
    {
        status = m_maneuverDescriptorStatus;
        return m_maneuverDescriptor;
    }
    const int &audioRequest(int &status) const
    {
        status = m_audioRequestStatus;
        return m_audioRequest;
    }
    const CNavSpeakerList &speakers(int &status) const
    {
        status = m_speakersStatus;
        return m_speakers;
    }
    const unsigned char &speakerId(int &status) const
    {
        status = m_speakerIdStatus;
        return m_speakerId;
    }
    const CNavManeuvers &maneuvers(int &status) const
    {
        status = m_maneuversStatus;
        return reinterpret_cast<const CNavManeuvers &>(m_maneuvers);
    }
    const int &languageLoadProgress(int &status) const
    {
        status = m_languageLoadProgressStatus;
        return m_languageLoadProgress;
    }
    const int &languageLoadState(int &status) const
    {
        status = m_languageLoadStateStatus;
        return m_languageLoadState;
    }
    const CRouteCostList &calculatedRoute(int &status) const
    {
        status = m_routeStatus;
        return m_calculatedRoute;
    }
    const CRouteCostList &previousRoute(int &status) const
    {
        status = m_previousRouteStatus;
        return m_previousRoute;
    }
    const CRouteCostChangeInfo &rerouteInformation(int &status) const
    {
        status = m_rerouteStatus;
        return m_rerouteInformation;
    }
    const CRouteBlocks &blocks(int &status) const
    {
        status = m_blocksStatus;
        return m_blocks;
    }
    int testPositionStatus() const { return m_testPositionStatus; }
    int abbreviationStatus() const { return m_abbreviationStatus; }
    int responseStatus() const { return m_responseStatus; }
    int countryCode() const { return m_countryCode; }
    const CHBString &abbreviation() const { return m_abbreviation; }
    int matchLocationStatus() const { return m_matchLocationStatus; }
    int matchCardStatus() const { return m_matchCardStatus; }
    int matchStatesStatus() const { return m_matchStatesStatus; }
    unsigned char matchCardId() const { return m_matchCardId; }
    const CLocation &matchLocation() const { return m_matchLocation; }
    const CNavByteArray &matchStates() const { return m_matchStates; }

private:
    char m_0[104];
    int m_audioRequest;
    char m_108[32];
    int m_testCommand;
    CNavTestRoute m_testRoute;
    char m_148[164];
    CNavSpeakerList m_speakers;
    char m_356[4];
    unsigned char m_speakerId;
    char m_361[3];
    int m_languageLoadState;
    int m_languageLoadProgress;
    char m_372[40];
    int m_isBlockActive;
    char m_416[152];
    CNavManeuverData m_maneuvers;
    char m_572[68];
    CNavByteArray m_maneuverDescriptor;
    char m_660[4];
    CRouteCostChangeInfo m_rerouteInformation;
    char m_692[4];
    int m_guidanceState;
    char m_700[32];
    unsigned int m_timeToDestination;
    char m_736[16];
    int m_isRrdActive;
    char m_756[1568];
    CRouteBlocks m_blocks;
    char m_2328[756];
    CRouteCostList m_previousRoute;
    CRouteCostList m_calculatedRoute;
    char m_3844[956];
    int m_guidanceStateStatus;
    char m_4804[32];
    int m_audioRequestStatus;
    char m_4840[16];
    int m_blockActiveStatus;
    char m_4860[60];
    int m_languageLoadProgressStatus;
    int m_languageLoadStateStatus;
    char m_4928[8];
    int m_rrdActiveStatus;
    char m_4940[16];
    int m_testCommandStatus;
    int m_testPositionStatus;
    int m_testRouteStatus;
    int m_speakerIdStatus;
    char m_4972[20];
    int m_rerouteStatus;
    int m_maneuverDescriptorStatus;
    char m_5000[8];
    int m_routeStatus;
    char m_5012[4];
    int m_blocksStatus;
    char m_5020[12];
    int m_speakersStatus;
    char m_5036[4];
    int m_previousRouteStatus;
    char m_5044[24];
    int m_timeToDestinationStatus;
    char m_5072[4];
    int m_maneuversStatus;
    char m_5080[56];
    int m_detailsStatus;
    char m_5140[60];
    int m_abbreviationStatus;
    char m_5204[8];
    int m_responseStatus;
    char m_5216[16];
    int m_matchLocationStatus;
    int m_matchCardStatus;
    int m_matchStatesStatus;
    char m_5244[40];
    int m_countryCode;
    char m_5288[4];
    CHBString m_abbreviation;
    char m_5296[144];
    CLocation m_details;
    char m_5472[268];
    unsigned char m_matchCardId;
    char m_5741[3];
    CLocation m_matchLocation;
    CNavByteArray m_matchStates;
};

struct CNavSpellerQuery {
    int m_0[12];
    int m_state;
};

class CNavSpeller {
public:
    const int &isLiUpdated() const { return m_isLiUpdated; }
    void setLocation(const CLocation &location) { m_location = location; }
    void setLanguage(const CLocation &language) { m_language = language; }
    void setGuidable(const CLocation &guidable) { m_guidable = guidable; }
    void setZipCodeExpanded(int isExpanded) { m_isZipCodeExpanded = isExpanded; }
    void setTransformNeeded(int isNeeded) { m_isTransformNeeded = isNeeded; }
    void setInternalDataContained(int isContained) { m_containsInternalData = isContained; }
    void setGeoPositionContained(int isContained) { m_containsGeoPosition = isContained; }
    void startInput() __asm__("FUN_085a64b0");
    void setText(const CHBString &text) { m_text = text; }
    void setContext() __asm__("FUN_085a5de8");
    void startCriterion(const int &criterion) __asm__("FUN_085a687c");
    void startCriteria() __asm__("FUN_085a6e78");
    void startSpeller() __asm__("FUN_085a6fa0");
    void transform() __asm__("FUN_085a70c8");
    void requestDetails() __asm__("FUN_085a8304");
    void showLanguageCharacters() __asm__("FUN_085a4cf4");
    void sort() __asm__("FUN_085a5088");
    void start(const int &category) __asm__("FUN_085a51b0");
    void cancel() __asm__("FUN_085a6244");
    void requestValueList() __asm__("FUN_085a6aac");
    void stop() __asm__("FUN_085a8448");
    void reset() __asm__("FUN_085a8570");
    void liRestoreStateCalled() __asm__("FUN_085a7318");
    void poiRestoreStateCalled() __asm__("FUN_085a4e38");
    void trigger() __asm__("FUN_085a71f0");
    void onLocationTransformed() __asm__("FUN_085a7440");
    void onDetails() __asm__("FUN_085a763c");
    void onAbbreviation() __asm__("FUN_085a6054");
    void liResultReceived() __asm__("FUN_085a7960");
    void poiResultReceived() __asm__("FUN_085a52ec");
    void setQueryState(int state) { m_query.m_state = state; }
    int &queryState() { return m_query.m_state; }
    void setCurrentDetail(const CLocation &detail) { m_currentDetail = detail; }

    char m_0[188];
    CNavSpellerQuery m_query;
    int m_isLiUpdated;
    int m_isZipCodeExpanded;
    int m_isAbbreviationMissing;
    CHBString m_country;
    CHBString m_countryAbbreviation;
    int m_260;
    CHBString m_requestedAbbreviation;
    unsigned short m_countryCode;
    int m_isTransformNeeded;
    CHBString m_town;
    int m_corridor;
    int m_length;
    CNavStateContainer m_state;
    CHBString m_input;
    int m_316;
    int m_isInputAutoSelected;
    CHBString m_anchorItem;
    int m_isNextPage;
    int m_sortOrder;
    char m_336[4];
    int m_isPoiValidDestination;
    int m_isLiValidDestination;
    CLocation m_language;
    CLocation m_contextDetail;
    CLocation m_guidable;
    CLocation m_transformLocation;
    int m_hasPosition;
    CNavPosition m_position;
    CLocation m_transformDetail;
    CLocation m_transformedLocation;
    char m_552[32];
    CLocation m_detailsLocation;
    int m_containsInternalData;
    int m_hasInternalData;
    CLocationElement m_internalData;
    int m_containsGeoPosition;
    int m_hasGeoPosition;
    CLocationElement m_geoPosition;
    CLocation m_poiDetail;
    CLocation m_currentDetail;
    CLocation m_location;
    int m_criterion;
    int m_secondCriterion;
    CHBString m_text;
    int m_removeTown;
    int m_removeZipCode;
    int m_removeStreet;
    char m_792[32];
    int m_contextState;
};

class CNavSpellerTask;

class CNavSdsCtrl {
public:
    int requestSetCurrentLD(CNavSpellerTask *listener, const CLocation &location, int flags) __asm__("FUN_08dcfbe4");
};

class CNavSpellerTask {
public:
    void stop() __asm__("FUN_0859796c");

private:
    int m_0;
};

class CNavPoiNotifier {
public:
    void onValueList() __asm__("FUN_08592f28");
    void startQueuedRequest(int state) __asm__("FUN_08592b78");
    void updateCalculatedInfo() __asm__("FUN_085930f0");

private:
    int m_0;
};

class CNavJob;

class CNavJobQueue;

class CSPHNavigation {
public:
    void sendError(unsigned int id) __asm__("FUN_0870a0f0");
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void updateAdrMode(const int &mode);
    virtual void updateAfaSpeaking(int isSpeaking);
    virtual void updateDiskDatabaseAccess(int isAccessing);
    virtual void updateDemoModeState(int isEnabled);
    virtual void updateLanguageLoadProgress(int progress);
    virtual void updateLanguageLoadState(const int &state);
    virtual void updateEtcMetricSystem(const int &metricSystem);
    virtual void updateDmLastDestinations(const CNavTitleList &destinations);
    virtual void updateDmRecentRoutes(const CNavTitleList &routes);
    virtual void updateLispIsSpellerActive(int isActive);
    virtual void updateRgActive(int isActive);
    virtual void updateAirDistanceToNextDestination(int distance);
    virtual void updateCurrentRoute(const CRouteDescription &route);
    virtual void updateRgCurrentRouteOptions(const CRouteOptionsDescription &options);
    virtual void updateRgCurrentStreet(const CHBString &street);
    virtual void updateRgDirectionToNextDestination(int direction);
    virtual void updateDistanceToNextDestination(int distance);
    virtual void updateRgLaneRecommendation(const CNavLaneInfoList &lanes);
    virtual void updateRgStopped(int isStopped);
    virtual void updateTimeToNextDestination(int seconds);
    virtual void updateRgTurnToStreet(const CHBString &street);
    virtual void updateRgUnfulfilledRouteOptions(const CRouteOptionsDescription &options);
    virtual void updateRouteList(const CRouteListElements &elements);
    virtual void updateRgMajorRoadList(const CRouteListElements &roads);
    virtual void updateManeuverPois(const CNavManeuverPois &pois);
    virtual void updateNextManeuverDescriptor(const CNavManeuverElementList &elements);
    virtual void setRgBlockActive(int isActive);
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void updateRgiString(const CNavByteList &bytes);
    virtual void requestAudio(int request);
    virtual void updateRgMotorwayExitList(const CRouteListElements &exits);
    virtual void vfa4();
    virtual void setRgTimeAfaToDestination(int seconds);
    virtual void vfac();
    virtual void startTestGuidance(int isStarted);
    virtual void updateCalculatedRoutes(const CCalculatedRouteList &routes);
    virtual void updateRouteCostChange(const CRouteCostChange &change);
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void updateRicStatus(const int &status);
    virtual void updateIsStreetNameFirstAvailable(int isAvailable);
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void updateIsStreetNameInCityAvailable(int isAvailable);
    virtual void updateTurnList(const CTurnList &turns);
    virtual void updateDistanceToManeuver(const CManeuverDistance &distance);
    virtual void vff4();
    virtual void updateRouteSegments(const CNavSegmentKeyList &segments);
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16c();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17c();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18c();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19c();
    virtual void vf1a0();
    virtual void vf1a4();
    virtual void vf1a8();
    virtual void vf1ac();
    virtual void vf1b0();
    virtual void vf1b4();
    virtual void vf1b8();
    virtual void vf1bc();
    virtual void vf1c0();
    virtual void vf1c4();
    virtual void vf1c8();
    virtual void vf1cc();
    virtual void vf1d0();
    virtual void vf1d4();
    virtual void vf1d8();
    virtual void vf1dc();
    virtual void vf1e0();
    virtual void vf1e4();
    virtual void vf1e8();
    virtual void vf1ec();
    virtual void vf1f0();
    virtual void vf1f4();
    virtual void vf1f8();
    virtual void vf1fc();
    virtual void vf200();
    virtual void vf204();
    virtual void vf208();
    virtual void vf20c();
    virtual void vf210();
    virtual void vf214();
    virtual void vf218();
    virtual void vf21c();
    virtual void vf220();
    virtual void vf224();
    virtual void vf228();
    virtual void vf22c();
    virtual void vf230();
    virtual void vf234();
    virtual void vf238();
    virtual void vf23c();
    virtual void vf240();
    virtual void vf244();
    virtual void vf248();
    virtual void vf24c();
    virtual void vf250();
    virtual void vf254();
    virtual void vf258();
    virtual void vf25c();
    virtual void vf260();
    virtual void vf264();
    virtual void responseDmLastDestinationsGetResult(const int &returnCode, const CTransformDescriptions &destination);
    virtual void responseDmRecentRoutesGetResult(const int &returnCode, const CRouteDescription &route);
    virtual void responseDmResult(const int &returnCode, const int &itemId);
    virtual void responseLiGetState(const CNavStateBytes &state);
    virtual void responseLiResult(const int &returnCode);
    virtual void updateLispSpeller(const CHBString &input, const int &criterion, const int &isFullMatch,
                                   const int &isUndoAvailable, const CHBString &validCharacters,
                                   const int &firstCriterion, const int &secondCriterion, const int &isActive,
                                   const int &isAmbiguous, const int &returnCode);
    virtual void updateLiCurrentState(const int &isRefinementRequired, const CTransformDescriptions &descriptions,
                                      const int &isValidDestination, const int &isStreetListAvailable,
                                      const int &isTownListAvailable, const CHmiCriterionList &criteria,
                                      const int &returnCode);
    virtual void updateLispValues(const CPoiValueList &values, const int &count);
    virtual void requestPoiDetails(const CLocationDescriptions &descriptions);
    virtual void updatePoiValues(const CPoiValueList &values, const int &count);
    virtual void vf290();
    virtual void vf294();
    virtual void vf298();
    virtual void vf29c();
    virtual void vf2a0();
    virtual void vf2a4();
    virtual void vf2a8();
    virtual void vf2ac();
    virtual void vf2b0();
    virtual void responseLiTryBestMatch(const unsigned char &cardId, const CNavMatchResult &result);
    virtual void vf2b8();
    virtual void vf2bc();
    virtual void vf2c0();
    virtual void vf2c4();
    virtual void vf2c8();
    virtual void vf2cc();
    virtual void vf2d0();
    virtual void vf2d4();
    virtual void vf2d8();
    virtual void vf2dc();
    virtual void vf2e0();
    virtual void vf2e4();
    virtual void vf2e8();
    virtual void vf2ec();
    virtual void vf2f0();
    virtual void updateRouteGuidanceMode();
    virtual void vf2f8();
    virtual void vf2fc();
    virtual void vf300();
    virtual void cancelRouteCalculation();

private:
    char m_4[1896];
};

class CNavAppEvent;
struct CNavSignEntry;
template <class T> class CHBList;

class CSPHNavAudiNG3Impl : public CSPHNavigation,
                            public CNavDevListener,
                            public CNavVoiceListener,
                            public CNavDiagnoseResponse {
public:
    void requestGetMwb6E() __asm__("FUN_0856fb04");
    void setSatellitesUsed(unsigned int count, unsigned int previousCount) __asm__("FUN_0856fbd4");
    void sendAirDistanceToNextDestination() __asm__("FUN_0856fce0");
    void sendDistToNextDestination() __asm__("FUN_0856fd70");
    void sendTimeToNextDestination() __asm__("FUN_0856fe00");
    void sendDistToManeuver() __asm__("FUN_0856fe90");
    void sendManeuverList(const CNavManeuvers &maneuvers) __asm__("FUN_08579414");
    void updateSigns(const CHBList<CNavSignEntry> &signs) __asm__("FUN_08574d44");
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
    void requestDmRecentRoutesReplace(const int &routeId, const CRouteDescription &description,
                                      const CHBString &title) __asm__("FUN_08572390");
    void requestDmRecentRoutesAdd(const CRouteDescription &description, const CHBString &title)
        __asm__("FUN_085724c8");
    void requestLiGetLocationDescriptionTransform(const CTransformDescriptions &descriptions)
        __asm__("FUN_08572f0c");
    void requestGetDetailsForLD(const CLocationDescriptions &descriptions) __asm__("FUN_085730e8");
    void requestPoiSetContext(const CLocationDescriptions &descriptions) __asm__("FUN_0857336c");
    void requestLiStartSpeller(const int &selectionCriterion, const int &removeZipCode,
                               const int &removeTown, const int &removeStreet) __asm__("FUN_085734f8");
    void requestLiStartMultiCriteriaSpeller(const int &criterion1, const int &criterion2,
                                            const int &removeZipCode, const int &removeTown,
                                            const int &removeStreet) __asm__("FUN_08573690");
    void requestDmLastDestinationsReplace(const int &destinationId,
                                          const CDestinationDescription &description,
                                          const CHBString &title) __asm__("FUN_08573e28");
    void requestDmLastDestinationsAdd(const CDestinationDescription &description,
                                      const CHBString &title) __asm__("FUN_08573f18");
    void processEventNavDevCtrl(const CNavAppEvent &event) __asm__("FUN_08579d7c");
    void processEventNavAppCtrl(const CNavAppEvent &event) __asm__("FUN_0857b728");
    void onTestRoute(const CNavTestRoute &route, const int &status) __asm__("FUN_08574580");
    int requestTimeUpdate(int &isSent) __asm__("FUN_0856ff20");
    void sendAclineFromQueue() __asm__("FUN_08574a08");
    void onTurnListChange(const CTurnList &turns) __asm__("FUN_08574d44");
    void sendSetRgCalculatedRoutes(const CCalculatedRouteList &routes) __asm__("FUN_08574e28");
    void requestLiTryBestMatch(const unsigned char &cardId, const CAddressCard &card,
                               const unsigned char &addressIndex) __asm__("FUN_085726c8");
    void requestLispSetInput(const CHBString &input, const int &isAutoSelected)
        __asm__("FUN_085737f4");
    void responsePoiValueList() __asm__("FUN_085753ac");
    void resetRouteCosts(CRouteCosts &costs) __asm__("FUN_08576ba0");
    void sendCurrentRoute(int reachedDestinations) __asm__("FUN_08575028");
    void processEvent(const CNavTimerEvent &event) __asm__("FUN_08575284");
    void requestRgSetPosition(const CLocationDescriptions &descriptions) __asm__("FUN_08577220");
    void checkRouteData(const CRouteDescription &description, CRoute &route) __asm__("FUN_08577e4c");
    void requestRgCalculateRoute(const CRouteDescription &description, const int &routeCount)
        __asm__("FUN_08577f60");
    void requestRgStartGuidanceRoute(const CRouteDescription &description) __asm__("FUN_08578124");
    void updateDestination(const CRouteDescription &route) __asm__("FUN_08574f24");
    void readRouteCosts(const CRouteCostList &list, CRouteCosts &costs) __asm__("FUN_08576bec");
    void sendRouteCostChangeInformation() __asm__("FUN_08576d68");
    void sendRouteListToHmi(CCalculatedRouteEntries &routes) __asm__("FUN_0857b3e4");
    void sendCalculatedCosts(const CCalculatedCostsList &costs) __asm__("FUN_08574e28");
    void resetCosts(CCalculatedRouteCosts &costs) __asm__("FUN_08576ba0");
    void onRouteUpdate(const CRouteCostList &route) __asm__("FUN_08578578");
    void buildRouteListElement(CRouteListElement &element, const CRouteCostSection &section, int hasIntersection)
        __asm__("FUN_08571790");
    void checkRCCI() __asm__("FUN_08576ec4");
    void sendAclineCommand(const CHBString &command) __asm__("FUN_08576f58");
    void requestRgSetRouteGuidanceMode(const int &mode) __asm__("FUN_0857706c");
    void sendLiState(int speller, int isChanged, const CHBString &town, int isInitial,
                     const CLocation &initialDetail, const CLocation &initialLocation, const CLocation &guidable) __asm__("FUN_08577400");
    void requestLiSetCurrentLD(const CTransformDescriptions &descriptions) __asm__("FUN_08577aec");
    void requestLiGetCurrentState() __asm__("FUN_085779a4");
    void responseLiGetStateResult() __asm__("FUN_08572970");
    void requestLiRestoreState(const CNavStateBytes &state) __asm__("FUN_085739c8");
    void sendLispState(int speller) __asm__("FUN_085710cc");
    void sendLispValueList(int speller) __asm__("FUN_08578ae0");
    void sendSpellerUpdates(int speller, int isStateChanged, int isLocationChanged, int isListChanged,
                            int isChanged) __asm__("FUN_08578dec");

private:
    char m_2044[280];
    CNavDevCtrl *m_device;
    CNavVoiceCtrl *m_voice;
    char m_2332[20];
    CSPHNavLanguage m_language;
    unsigned int m_indexOfStartedDestination;
    CRouteDescription m_route;
    CHBString m_currentStreet;
    int m_isInputAutoSelected;
    int m_hasReturnCode;
    char m_2700[8];
    CNavSpeller *m_speller;
    CNavSpellerTask m_spellerTask;
    char m_2716[44];
    CNavSdsCtrl *m_sds;
    char m_2764[432];
    CNavPoiNotifier m_poiNotifier;
    char m_3200[524];
    CRouteCostList m_originalCosts;
    CRouteCostList m_changedCosts;
    int m_reachedDestination;
    int m_4488;
    int m_latitude;
    int m_longitude;
    int m_routeCount;
    CRoute m_requestedRoute;
    int m_4640;
    CTransformDescriptions m_currentDescription;
    CLocation m_detail;
    int m_sortOrder;
    CRouteCostDistance m_costDistance;
    int m_isCostListChanged;
    int m_isCostPositionChanged;
    int m_isCostDistanceChanged;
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
    int m_signCount;
    int m_isStreetNameInCity;
    int m_isZipCodeStreetList;
    int m_isRgActive;
    CNavJobQueue *m_jobQueue;
    unsigned int m_maximumSatelliteTime;
    int m_satelliteTime;
    char m_4928[1120];
    int m_guidanceMode;
    CHBString m_routeOptions;
    int m_isRouteRequested;
    char m_6060[184];
    int m_isPoiListEnabled;
    int m_isPoiListDisabled;
    int m_6252;
    unsigned int m_routeOptionsState;
    int m_selectionCriterion;
    CHBStringQueue m_aclineQueue;
    CHBTimer m_aclineTimer;
    int m_isAclineBusy;
};

#endif
