#ifndef CWHEREAMI_H
#define CWHEREAMI_H

#pragma interface

#include "CNavCoordinate.h"
#include "CWhereAmICandidates.h"

extern char whereAmITrace[] __asm__("d_09b9e70c");
extern char whereAmIInfo[] __asm__("d_09b9e6fc");

struct SSearchPoint {
    int m_x;
    int m_y;
    int m_z;
};

class CNodeAddress {
public:
    CNodeAddress();

private:
    int m_nodeId;
    int m_type;
    int m_8;
};

class CAddressName {
public:
    CAddressName();

    void set(const CNodeAddress &node, int cityType, int streetType, int nameId, int countryId, int positionId)
        __asm__("FUN_082272d0");
    int cityType() const __asm__("FUN_082273b8");
    int streetType() const __asm__("FUN_082273ca");
    int cityId() const __asm__("FUN_082273dc");
    int streetId() const __asm__("FUN_082273ec");
    int isRoad() const __asm__("FUN_082273fc");
    int isJunction() const __asm__("FUN_0822740c");
    int isEmpty() const __asm__("FUN_08227438");
    int isNamed() const __asm__("FUN_08227454");
    int nameId() const __asm__("FUN_08227470");
    int countryId() const __asm__("FUN_08227480");
    int positionId() const __asm__("FUN_08227490");
    int isCountry() const __asm__("FUN_082274a0");
    int isDistrict() const __asm__("FUN_08227630");
    int isCity() const __asm__("FUN_08227664");
    int isResolved() const __asm__("FUN_08227698");

private:
    int m_data[12];
};

class CAddressList {
public:
    CAddressList();
    ~CAddressList();

    unsigned size() const __asm__("FUN_0820f234");
    const CAddressName *at(unsigned index) const __asm__("FUN_0820f244");

private:
    int m_data[97];
};

class CSignPostText {
public:
    CSignPostText();
    ~CSignPostText();

    int add(int id, const char *text) __asm__("FUN_08e9e688");
    int addFlag(int id) __asm__("FUN_08e9e750");

private:
    int m_data[255];
};

class CTextValue {
public:
    CTextValue(const char *text);

private:
    char m_text[264];
};

class CPositionValue {
public:
    CPositionValue(int longitude, int latitude);

private:
    int m_longitude;
    int m_latitude;
};

class CNumberValue {
public:
    CNumberValue(const int &value);

private:
    int m_value;
};

class CSideValue {
public:
    CSideValue(const char &value);

private:
    char m_value;
};

class CSelectionCriteria {
public:
    int add(const int &criterion, const CTextValue &value) __asm__("FUN_08ea10fc");
    int add(const int &criterion, const CPositionValue &value) __asm__("FUN_08ea135c");
    int add(const int &criterion, const CNumberValue &value) __asm__("FUN_08ea124c");
    int add(const int &criterion, const CSideValue &value) __asm__("FUN_08ea11bc");
};

class CNameList;

class CSearchFlags {
public:
    CSearchFlags();
    void set(int flag) __asm__("FUN_0820f26e");

private:
    short m_flags;
};

class CNameResult {
public:
    ~CNameResult();

private:
    int m_data[70];
};

class CDirectionSearch {
public:
    CDirectionSearch(int type, int direction, int limit, const CSearchFlags &flags);

    const SCandidate *candidate() const __asm__("FUN_0820e254");

private:
    int m_0[200];
    CNameResult m_result;
    int m_1080[18];
};

struct SPositionBlock {
    int m_0[3];
    SCandidate m_candidate;
};

struct SRoadSegment {
    int isSet(int flag) const { return m_attributes & flag; }

    int m_0[10];
    int m_attributes;
};

struct SHeading {
    unsigned char m_value;
};

class CVicinityDescription {
public:
    CVicinityDescription();

    void init() __asm__("FUN_0820e7f0");
    void set(const SSearchPoint &position, const SPositionBlock *block, int segment, const CAddressName *address,
             const CAddressList &list) __asm__("FUN_0820e6bc");
    void reset(const SSearchPoint &position) __asm__("FUN_0820e71c");

    int isValid() const __asm__("FUN_0820e806");
    int isRoadKnown() const __asm__("FUN_0820e84c");
    int isJunction() const __asm__("FUN_0820e81c");
    int isSquare() const __asm__("FUN_0820e834");
    int isComplete() const __asm__("FUN_0820e87c");
    int isRamp() const __asm__("FUN_0820e8bc");
    int hasSegment() const __asm__("FUN_0820e8f4");
    const SPositionBlock *block() const __asm__("FUN_0820e1e6");
    const SSearchPoint *position() const __asm__("FUN_0820e1f8");
    const CAddressName *address() const __asm__("FUN_0820e208");
    const CAddressList *addresses() const __asm__("FUN_0820e21a");
    int distance() const __asm__("FUN_0820e22e");
    int isLocated() const __asm__("FUN_0820e864");

private:
    SSearchPoint m_position;
    SPositionBlock m_block;
    int m_80;
    int m_segment;
    CAddressName m_address;
    CAddressList m_list;
    int m_changed;
};

int isValidPosition(const SSearchPoint *position) __asm__("FUN_0820e15e");
int isValidId(int id) __asm__("FUN_08282790");
int guidanceLanguage() __asm__("FUN_08edb268");

class CRoadList {
public:
    CRoadList(int positionId);
    ~CRoadList();

private:
    int m_data[246];
};

struct SVicinityTexts {
    int m_0;
    struct SVicinityText {
        CSignPostText m_text;
        int m_1020[264];
    } m_texts[3];
};

class CWhereAmIOptions {
public:
    void set(const short &options) __asm__("FUN_0820ecec");

private:
    short m_options;
};

class CEngineControl;
class CWhereAmIRequest;
class CWhereAmIListener;
class CPlaceName;
class CNodeArray;
class CNodeList;

class CWhereAmI {
public:
    int isOptionSet(int option) const __asm__("FUN_0820ecfe");
    int isLastAccessOk() const __asm__("FUN_08210a9c");
    void find(const SCandidate *candidate, CAddressName *address) __asm__("FUN_0820ed60");
    int search(const SCandidate *candidate, CDirectionSearch *search) __asm__("FUN_0820f2e8");
    void addRoads(const CRoadList &roads, int isLast, CSignPostText &text) __asm__("FUN_0820f168");
    void addCriterionWithNid(int criterion, int nameId, CSelectionCriteria &criteria) __asm__("FUN_0820fc4c");
    void addEntry(int type, int nameId, CSelectionCriteria &criteria, CSignPostText &text) __asm__("FUN_0820fce0");
    void addRoad(const CVicinityDescription &vicinity, int direction, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_0820fe08");
    void addExit(const CVicinityDescription &vicinity, int direction, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_0820fefc");
    void addText(const CAddressName *address, int isLast, int id, CSignPostText &text) __asm__("FUN_08210048");
    void addName(const CAddressName *address, const int &criterion, CSelectionCriteria &criteria)
        __asm__("FUN_082100a0");
    void addAddress(const CAddressName *address, int isLast, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_08210144");
    void addDirection(const SPositionBlock *block, int isLast, CDirectionSearch *search, CSelectionCriteria &criteria,
                      CSignPostText &text) __asm__("FUN_08210394");
    void addJunction(const CVicinityDescription &vicinity, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_08210408");
    void addCountryText(const CAddressName *address, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_082104f4");
    void addAddresses(const CVicinityDescription &vicinity, int direction, CSelectionCriteria &criteria,
                      CSignPostText &text, int *isRoadAdded) __asm__("FUN_08210514");
    void addRoadCriterion(const CAddressName *address, const SCandidate *candidate, CSelectionCriteria &criteria)
        __asm__("FUN_08210670");
    void addCountry(const int &country, CSelectionCriteria &criteria) __asm__("FUN_082107fc");
    void addSegment(const SCandidate *candidate, CSelectionCriteria &criteria) __asm__("FUN_08210890");
    void addNearest(const SSearchPoint *position, CSelectionCriteria &criteria) __asm__("FUN_082108dc");
    void addPosition(const SSearchPoint *position, CSelectionCriteria &criteria) __asm__("FUN_08210938");
    void addDistance(int distance, CSelectionCriteria &criteria) __asm__("FUN_082109c4");
    void addDrivingSide(const SPositionBlock *block, CSelectionCriteria &criteria) __asm__("FUN_08210a34");

    int parentId(const CAddressName *address, const SPositionBlock *block, int *id) __asm__("FUN_082105f0");
    void collectNodes(int nodeId, CNodeArray &nodes) __asm__("FUN_082106ec");
    int findNid(const SSearchPoint *position, int *vid) __asm__("FUN_08210ac4");
    int collectCities(const CVicinityDescription &vicinity, CNodeList &cities) __asm__("FUN_082113a8");

    void useMinorRoads() __asm__("FUN_08210e94");
    void useMainRoads() __asm__("FUN_08210f08");
    int describe(int segment, const SSearchPoint &position, CVicinityDescription &vicinity) __asm__("FUN_08210fa0");

    unsigned findVid(const SSearchPoint &position, const CPlaceName &name) __asm__("FUN_08211d44");
    int drivingDirection(unsigned segment, SHeading heading) __asm__("FUN_0820fae8");
    int describeCurrentPosition(CVicinityDescription &vicinity) __asm__("FUN_08211e80");
    int describeRequestedPosition(const CWhereAmIRequest &request, CVicinityDescription &vicinity)
        __asm__("FUN_08211f6c");
    void describeBehind(const SPositionBlock *block, const SSearchPoint *position, CVicinityDescription &vicinity)
        __asm__("FUN_0820f89c");
    void describeAhead(const SPositionBlock *block, const SSearchPoint *position, CVicinityDescription &vicinity)
        __asm__("FUN_0820f8e0");
    void updateAccess() __asm__("FUN_08210c1c");
    int prepare(const CWhereAmIRequest &request, SVicinityTexts *texts) __asm__("FUN_0821238c");
    void compute(CEngineControl *engine, const CWhereAmIRequest &request, CWhereAmIListener *listener)
        __asm__("FUN_08212564");

    void addCities(const CVicinityDescription &vicinity, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_082114f8");
    void addVicinity(const CVicinityDescription &vicinity, CSelectionCriteria &criteria, CSignPostText &text)
        __asm__("FUN_08211698");
    void addSide(const CVicinityDescription &vicinity, int direction, CSelectionCriteria &criteria)
        __asm__("FUN_08211754");
    void addCurrent(const CVicinityDescription &vicinity, CSelectionCriteria &criteria) __asm__("FUN_08211808");
    void addAll(const CVicinityDescription &current, const CVicinityDescription &ahead,
                const CVicinityDescription &behind, SVicinityTexts *texts, int mode) __asm__("FUN_08211970");

private:
    CWhereAmIOptions m_options;
    int m_4[3];
    SVicinityTexts m_texts;
    short m_maximum;
    int m_6252[8];
    int m_speed;
    int m_6288[81];
    CEngineControl *m_engine;
};

#endif
