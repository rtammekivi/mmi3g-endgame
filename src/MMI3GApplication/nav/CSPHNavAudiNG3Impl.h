#ifndef CSPHNAVAUDING3IMPL_H
#define CSPHNAVAUDING3IMPL_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"
#include "CLocation.h"
#include "CNavStateContainer.h"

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
    CHBString toString() const __asm__("FUN_085cee7c");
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
    int m_276[23];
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
    const int &count() const { return m_count; }
    CCalculatedRouteEntry &operator[](int index) __asm__("FUN_0813be04");

private:
    int m_count;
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

class CRouteCostDistance {
public:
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

class CNavDevCtrl {
public:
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

private:
    char m_0[200];
    CSelectionCriterionList m_criteria;
    CLocation m_location;
    char m_248[4];
    int m_isRefinementRequired;
    char m_256[8];
    int m_isValidDestination;
    int m_isStreetListAvailable;
    int m_isTownListAvailable;
    CHBString m_lispInput;
    int m_criterion;
    char m_284[12];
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
    char m_660[108];
    CHBString m_poiValidCharacters;
    CSpellerValueList m_poiValues;
    int m_poiCount;
    CRoute m_currentRoute;
    char m_1000[3344];
    int m_currentRouteStatus;
    char m_4348[24];
    int m_locationStatus;
    int m_lispValidCharactersStatus;
    int m_validDestinationStatus;
    int m_criteriaStatus;
    char m_4388[4];
    int m_lispValuesStatus;
    int m_criterionStatus;
    int m_lispInputStatus;
    char m_4404[4];
    int m_refinementStatus;
    int m_lispCountStatus;
    int m_lispFullMatchStatus;
    char m_4420[8];
    int m_lispUndoStatus;
    char m_4432[4];
    int m_townListStatus;
    int m_streetListStatus;
    char m_4444[12];
    int m_lispActiveStatus;
    int m_lispFirstCriterionStatus;
    int m_lispSecondCriterionStatus;
    int m_lispAmbiguousStatus;
    char m_4472[28];
    int m_poiUndoStatus;
    int m_poiInputStatus;
    char m_4508[4];
    int m_poiContextStatus;
    int m_poiValidDestinationStatus;
    int m_poiFullMatchStatus;
    int m_poiValidCharactersStatus;
    int m_poiCountStatus;
    int m_poiValuesStatus;
    char m_4536[12];
    int m_poiCriterionStatus;
    int m_poiDetailStatus;
    char m_4556[132];
    int m_lispReturnCodeStatus;
    int m_liStateStatus;
    char m_4696[12];
    int m_poiStateStatus;
    char m_4712[8];
    int m_poiReturnCodeStatus;
    char m_4724[16];
    int m_poiReturnCode;
    char m_4744[616];
    CNavStateContainer m_liState;
    int m_lispReturnCode;
    CNavStateContainer m_poiState;
};

class CNavVoiceCtrl {
public:
    void trigger(const CHBString &command, int priority) __asm__("FUN_08105d9c");
    int matchAddress(CNavVoiceListener *listener, const CLocation &location, unsigned char cardId)
        __asm__("FUN_08106448");
    int send(CNavVoiceListener *listener, const CHBString &command) __asm__("FUN_08105fb0");
    int routeStatus() const { return m_routeStatus; }

private:
    char m_0[5008];
    int m_routeStatus;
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
    void setQueryState(int state) { m_query.m_state = state; }
    int &queryState() { return m_query.m_state; }
    void setCurrentDetail(const CLocation &detail) { m_currentDetail = detail; }

    char m_0[188];
    CNavSpellerQuery m_query;
    int m_isLiUpdated;
    int m_isZipCodeExpanded;
    char m_248[24];
    int m_isTransformNeeded;
    int m_276;
    int m_corridor;
    int m_length;
    CNavStateContainer m_state;
    CHBString m_input;
    int m_316;
    int m_isInputAutoSelected;
    CHBString m_anchorItem;
    int m_isNextPage;
    int m_sortOrder;
    char m_336[12];
    CLocation m_language;
    CLocation m_contextDetail;
    CLocation m_guidable;
    CLocation m_transformLocation;
    int m_hasPosition;
    CNavPosition m_position;
    CLocation m_transformDetail;
    char m_520[184];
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

private:
    int m_0;
};

class CNavJob;

class CNavJobQueue;

class CNavManeuverPois;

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
    virtual void updateCurrentRoute(const CRouteDescription &route);
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void updateDistanceToNextDestination(int distance);
    virtual void vf54();
    virtual void vf58();
    virtual void updateTimeToNextDestination(int seconds);
    virtual void vf60();
    virtual void vf64();
    virtual void updateRouteList(const CRouteListElements &elements);
    virtual void vf6c();
    virtual void updateManeuverPois(const CNavManeuverPois &pois);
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
    virtual void updateCalculatedRoutes(const CCalculatedRouteList &routes);
    virtual void updateRouteCostChange(const CRouteCostChange &change);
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
    virtual void vf268();
    virtual void vf26c();
    virtual void vf270();
    virtual void responseLiGetState(const CNavStateBytes &state);
    virtual void vf278();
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
    virtual void vf2b4();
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

class CNavManeuvers;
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
    char m_2332[212];
    unsigned int m_indexOfStartedDestination;
    CRouteDescription m_route;
    int m_2688;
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
    char m_4904[12];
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
    int m_routeOptionsState;
    int m_selectionCriterion;
    CHBStringQueue m_aclineQueue;
    CHBTimer m_aclineTimer;
    int m_isAclineBusy;
};

#endif
