/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN5CNodeC1Eii=0x0820e1b8 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN12CAddressNameC1Ev=0x08227294 _ZN12CAddressListC1Ev=0x0820e580 _ZN12CAddressListD1Ev=0x0820e5a4 _ZN11CSegmentIdsC1Ev=0x08210e60 _ZN11CSegmentIdsD1Ev=0x0820ec78 _ZN8CTypeSetC1ERK11CSegmentIds=0x08226848 _ZN10CNodeArrayC1Ev=0x0821137c _ZN10CNodeArrayD1Ev=0x08210784 _ZN9CNodeListC1Ev=0x08210d9c _ZN8CNodeIdsD1Ev=0x0820eae0 _ZN13CSegmentClassC1EPK10SCandidate=0x08229752 _ZN14CRoutePositionC1EPKi=0x08208230 */
#include "CWhereAmI.h"

int nextNode(int nodeId, int *parentId) __asm__("FUN_0827a864");
int readNodeType(int nodeId, int *type) __asm__("FUN_0827a0f0");
int readParent(const SPositionBlock *block, int *id, int option) __asm__("FUN_082748e0");
int nodeName(int nodeId, int level, int language, int option) __asm__("FUN_08eda128");
int nodeText(int nodeId, int language, int option) __asm__("FUN_08eda050");
int readBlock(unsigned segment, int direction, SPositionBlock *block) __asm__("FUN_082731a4");
void addLimits(int *speed, int countryId, CSignPostText *text) __asm__("FUN_08289cdc");

class CNode {
public:
    CNode(int id, int type);
    CNode(const CNode &other);

    int m_id;
    int m_type;
};

class CNodeArray {
public:
    CNodeArray();
    ~CNodeArray();

    void append(const CNode &node) __asm__("FUN_082106b4");
    unsigned size() const __asm__("FUN_082107d0");
    CNode &operator[](unsigned index) __asm__("FUN_082107e2");

private:
    int m_data[22];
};

class CNodeIds {
public:
    ~CNodeIds();

private:
    int m_data[6];
};

class CNodeList {
public:
    CNodeList();

    int contains(int id) const __asm__("FUN_0820eba8");
    void append(int id) __asm__("FUN_0820e2dc");
    unsigned size() const __asm__("FUN_0820e30c");
    int at(unsigned index) const __asm__("FUN_0820eb68");

    int m_name;

private:
    CNodeIds m_ids;
};

class CSegmentIds {
public:
    CSegmentIds();
    ~CSegmentIds();

    int append(const int &id) __asm__("FUN_0820ecc4");

private:
    int m_data[13];
};

class CTypeSet {
public:
    CTypeSet(const CSegmentIds &ids);

private:
    int m_types;
};

class CRoadFilter {
public:
    void set(const CTypeSet &types, short maximum) __asm__("FUN_082268e4");
    int describe(const SPositionBlock *block, CAddressName *address, CAddressList *list) __asm__("FUN_082270cc");
};

class CSegmentClass {
public:
    CSegmentClass(const SCandidate *candidate);

    int isRamp() const __asm__("FUN_0822977c");
    int isMainRoad() const __asm__("FUN_082297b0");
    int isHighway() const __asm__("FUN_0822985c");

private:
    int m_class;
};

class CRoutePosition {
public:
    CRoutePosition(const int *coordinates);

    int m_x;
    int m_y;
    int m_z;
};

int isPositionUnset(const SSearchPoint *position) __asm__("FUN_082099c4");

int CWhereAmI::parentId(const CAddressName *address, const SPositionBlock *block, int *id)
{
    *id = 0x3ffff;
    int nodeId = address->streetId();
    if (!isValidId(nodeId))
        readParent(block, &nodeId, 0);
    if (isValidId(nodeId))
        *id = nodeName(nodeId, 9, guidanceLanguage(), 1);
    return isValidId(*id) != 0;
}

void CWhereAmI::collectNodes(int nodeId, CNodeArray &nodes)
{
    int result = nextNode(nodeId, &nodeId);
    while (result == 0 && isValidId(nodeId)) {
        int type = result;
        if (readNodeType(nodeId, &type) == 0) 
            nodes.append(CNode(nodeId, type));
        result = nextNode(nodeId, &nodeId);
    }
}

int CWhereAmI::collectCities(const CVicinityDescription &vicinity, CNodeList &cities)
{
    int found = 0;
    int nid = vicinity.address()->streetId();
    int vid = vicinity.address()->positionId();
    if (!isValidId(nid))
        nid = findNid(vicinity.position(), &vid);
    if (isValidId(nid)) {
        CNodeArray nodes;
        collectNodes(nid, nodes);
        for (unsigned i = 0; i < nodes.size(); i++) {
            if (nodes[i].m_type > 0) {
                if (!cities.contains(nodes[i].m_id))
                    cities.append(nodes[i].m_id);
            } else if (nodes[i].m_type == 0) {
                int language = guidanceLanguage();
                cities.m_name = nodeText(nodes[i].m_id, language, 0);
            }
        }
        found = cities.size() != 0;
    }
    return found;
}

void CWhereAmI::useMinorRoads()
{
    CSegmentIds ids;
    ids.append(7);
    m_maximum = 7;
    ((CRoadFilter *)m_6252)->set(CTypeSet(ids), m_maximum);
}

void CWhereAmI::useMainRoads()
{
    CSegmentIds ids;
    ids.append(2);
    ids.append(4);
    ids.append(6);
    ids.append(7);
    m_maximum = 5;
    ((CRoadFilter *)m_6252)->set(CTypeSet(ids), m_maximum);
}

int CWhereAmI::describe(int segment, const SSearchPoint &point, CVicinityDescription &vicinity)
{
    int result = 1;
    SPositionBlock block;
    CAddressName address;
    CAddressList list;
    SSearchPoint position = point;
    vicinity.init();
    if (segment && readBlock(segment & 0xffff7ffe, segment & 1, &block) == 0) {
        if (isPositionUnset(&position)) {
            CRoutePosition start(block.m_0);
            position = *(const SSearchPoint *)&start;
        }
        find(&block.m_candidate, &address);
        CSegmentClass road(&block.m_candidate);
        if (road.isHighway() || road.isRamp() || road.isMainRoad())
            useMainRoads();
        else
            useMinorRoads();
        ((CRoadFilter *)m_6252)->describe(&block, &address, &list);
        vicinity.set(position, &block, 0, &address, list);
    } else if (isValidPosition(&position)) {
        vicinity.reset(position);
    } else {
        result = 0;
    }
    return result;
}

void CWhereAmI::addCities(const CVicinityDescription &vicinity, CSelectionCriteria &criteria, CSignPostText &text)
{
    CNodeList cities;
    if (collectCities(vicinity, cities)) {
        addCriterionWithNid(1, cities.m_name, criteria);
        for (unsigned i = 0; i < cities.size(); i++) {
            if (i == 0)
                addCriterionWithNid(2, cities.at(0), criteria);
            else
                addCriterionWithNid(126, cities.at(i), criteria);
        }
    } else if (vicinity.address()->isCountry()) {
        addCountry(vicinity.address()->countryId(), criteria);
        addRoadCriterion(vicinity.address(), (const SCandidate *)vicinity.block()->m_candidate.m_segment, criteria);
    } else if (vicinity.hasSegment()) {
        addSegment(&vicinity.block()->m_candidate, criteria);
    } else if (isValidPosition(vicinity.position())) {
        addNearest(vicinity.position(), criteria);
    }
    if (isOptionSet(0x1000))
        addLimits(&m_speed, vicinity.address()->countryId(), &text);
}
