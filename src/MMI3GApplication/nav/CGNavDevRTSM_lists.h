#ifndef CGNAVDEVRTSM_LISTS_H
#define CGNAVDEVRTSM_LISTS_H

#pragma interface

#include "CGRouteSegment.h"

class CGNavDevCommand;
class CGRouteAttributeList;
class CGRouteTreeNode;

struct CGNavAppAttributeK {
    CGNavAppAttributeK();
    ~CGNavAppAttributeK();
    int count() const { return m_count; }
    CGRouteSegment &operator[](int index) { return segment(index); }
    CGRouteSegment &segment(int index) __asm__("FUN_08162d44");
    void append(const CGRouteSegment &segment) __asm__("FUN_08164530");

    int m_count;
    int m_data[94];
};

typedef CHBList<CGRouteTreeNode *> CGRouteNodeList;
typedef CHBList<CGSegmentId> CGSegmentIdList;

template <> CGRouteTreeNode *&CHBList<CGRouteTreeNode *>::operator[](int i);
template <> void CHBList<CGRouteTreeNode *>::remove(int first, int last);
template <> void CHBList<CGRouteTreeNode *>::insert(int index, int n, CGRouteTreeNode *const *values);
template <> CGSegmentId &CHBList<CGSegmentId>::operator[](int i);
template <> void CHBList<CGSegmentId>::remove(int first, int last);

class CGRouteNodeVisitor {
public:
    virtual int visit(CGRouteTreeNode *node);

    int m_isFinished;
};

class CGRouteTreeNode {
public:
    CGRouteTreeNode(int level);
    CGRouteTreeNode(const CGRouteSegment &segment, int level);
    virtual ~CGRouteTreeNode();
    virtual void v8();
    virtual int traverse(CGRouteNodeVisitor &visitor);
    virtual CHBString toString() const;
    virtual void clearChildren();
    virtual void removeChild(CGRouteTreeNode *child);
    virtual void addChild(CGRouteTreeNode *child);
    virtual int childLevel() const;
    CGRouteTreeNode *at(int index) __asm__("FUN_08d87b80");
    int accept(CGRouteNodeVisitor &visitor) __asm__("FUN_08d87918");
    void append(CGRouteTreeNode *child) __asm__("FUN_08d87fe0");
    void clear() __asm__("FUN_08d87c70");
    const CGSegmentId &id() const { return m_segment.segmentId(); }
    CGRouteSegment &segment() { return m_segment; }
    CGRouteTreeNode *child(int index) { return m_children[index]; }
    void removeLast() { m_children.remove(m_children.count() - 1, m_children.count() - 1); }
    int isExpandable() const { return m_segment.m_isExpandable; }
    void setExpandable(int isExpandable) { m_segment.m_isExpandable = isExpandable; }
    void setId(const CGSegmentId &id) { m_segment.setId(id); }
    int distance() const { return m_segment.m_distance; }
    int remainingDistance() const { return m_segment.m_remainingDistance; }

    int m_level;
    CGRouteSegment m_segment;
    CGRouteNodeList m_children;
    CGRouteTreeNode *m_parent;
};

class CGRouteLevel3List : public CGRouteTreeNode {
public:
    CGRouteLevel3List();
};

class CGRouteLevelList : public CGRouteTreeNode {
public:
    CGRouteLevelList(int level);
};

class CGRouteTrailCollector : public CGRouteNodeVisitor {
public:
    CGRouteTrailCollector();
    ~CGRouteTrailCollector();

    CGNavAppAttributeK m_segments;
    int m_isFound;
    int m_isExpandable;
};

class CGRouteSectionCollector : public CGRouteNodeVisitor {
public:
    CGRouteSectionCollector();
    ~CGRouteSectionCollector();

    CGNavAppAttributeK m_segments;
};

class CGRouteStreetCollector : public CGRouteNodeVisitor {
public:
    CGRouteStreetCollector(int level);
    ~CGRouteStreetCollector();

    CGNavAppAttributeK m_segments;
    int m_level;
};

class CGRouteCollector : public CGRouteNodeVisitor {
public:
    CGRouteCollector();
    ~CGRouteCollector();

    CGNavAppAttributeK m_segments;
};

class CGRouteAlternativeCollector : public CGRouteNodeVisitor {
public:
    CGRouteAlternativeCollector();
    ~CGRouteAlternativeCollector();

    CGNavAppAttributeK m_segments;
};

class CGRouteBlockCollector : public CGRouteNodeVisitor {
public:
    CGRouteBlockCollector();
    ~CGRouteBlockCollector();

    CGNavAppAttributeK m_segments;
};

class CGRoutePreviousCollector : public CGRouteNodeVisitor {
public:
    CGRoutePreviousCollector();
    ~CGRoutePreviousCollector();

    CGNavAppAttributeK m_segments;
};

class CGRouteGuidedTourCollector : public CGRouteNodeVisitor {
public:
    CGRouteGuidedTourCollector();
    ~CGRouteGuidedTourCollector();

    CGNavAppAttributeK m_segments;
    int m_isFound;
    int m_isExpandable;
};

class CGRouteTreeDumper : public CGRouteNodeVisitor {
public:
    CGRouteTreeDumper();
    ~CGRouteTreeDumper();
};

class CGRouteDestinationCollector : public CGRouteNodeVisitor {
public:
    CGRouteDestinationCollector();
    ~CGRouteDestinationCollector();

    CGNavAppAttributeK m_segments;
};

class CGRouteUnloadedFinder : public CGRouteNodeVisitor {
public:
    CGRouteUnloadedFinder(int level);
    ~CGRouteUnloadedFinder();

    int m_isFound;
    CGRouteTreeNode *m_node;
};

class CGRouteUnexpandedFinder : public CGRouteNodeVisitor {
public:
    CGRouteUnexpandedFinder(int level);
    ~CGRouteUnexpandedFinder();

    int m_isFound;
    CGRouteTreeNode *m_node;
};

class CGRouteLevel3Finder : public CGRouteNodeVisitor {
public:
    CGRouteLevel3Finder();
    ~CGRouteLevel3Finder();

    CGRouteTreeNode *m_node;
};

class CGRouteLevelFinder : public CGRouteNodeVisitor {
public:
    CGRouteLevelFinder(int level);
    ~CGRouteLevelFinder();

    CGRouteTreeNode *m_node;
    int m_level;
};

class CGRouteNodeFinder : public CGRouteNodeVisitor {
public:
    CGRouteNodeFinder(const CGSegmentId &id);
    ~CGRouteNodeFinder();

    CGSegmentId m_id;
    int m_isFound;
    int m_index;
    CGRouteTreeNode *m_node;
};

class CGRouteDistanceFinder : public CGRouteNodeVisitor {
public:
    CGRouteDistanceFinder(int remainingDistance);
    ~CGRouteDistanceFinder();

    int m_remainingDistance;
    int m_destinationIndex;
    int m_sectionIndex;
    CGRouteTreeNode *m_section;
    CGRouteTreeNode *m_street;
};

class CGRouteActualDestinationFinder : public CGRouteNodeVisitor {
public:
    CGRouteActualDestinationFinder(int isActual);
    ~CGRouteActualDestinationFinder();

    int m_isFound;
    int m_12;
    int m_index;
};

class CNavManeuverElements;

void navManeuver(const CNavManeuverElements &elements, CGManeuverDescriptor &maneuver) __asm__("FUN_08d89d34");

class CNavManeuverElements {
public:
    explicit CNavManeuverElements(int capacity);
    ~CNavManeuverElements();
    void copyTo(CGManeuverDescriptor &maneuver) const { navManeuver(*this, maneuver); }

private:
    int m_0[11];
};

class CGMostRouteSection {
public:
    int isExpandable() const __asm__("FUN_08e34ce8");
    int level(int &level) const __asm__("FUN_08e35b68");
    int value(int kind, int &value) const __asm__("FUN_08e357d4");
    int turnToStreet(CHBString &street) const __asm__("FUN_08e35908");
    int intersection(CHBString &intersection, int options) const __asm__("FUN_08e35bf0");
    int icon(CHBMemoryStream &icon) const __asm__("FUN_08e356b8");
};

class CGMostRouteSectionEntry {
public:
    int eta(int &eta, int &time) const __asm__("FUN_08d6b414");
    void status(CHBString &street, int &distance, int &remainingDistance, int &status, int &isExpandable) const
        __asm__("FUN_08d6b3fc");
    int maneuver(unsigned char &direction, unsigned char &angle, CNavManeuverElements &elements) const
        __asm__("FUN_08d6b42c");
    int boundingBox(int &west, int &south, int &east, int &north) const __asm__("FUN_08d6b444");
    int position(int kind, int &longitude, int &latitude) const __asm__("FUN_08d6b470");

    int m_0;
    CGSegmentId m_id;
    CGMostRouteSection m_section;
};

class CGMostRouteSectionList {
public:
    int count() const __asm__("FUN_08e371b4");
    CGMostRouteSectionEntry &operator[](int index) __asm__("FUN_08e37648");

    int m_data[49];
};

class CGMostRouteSectionFunction {
public:
    int receive(int session, int &total, int &index, CGMostRouteSectionList *sections, int isRemoved)
        __asm__("FUN_08e2bdd0");
    int request(int first, int count, int depth, const CGRouteAttributeList &attributes, const CGSegmentId &id, int flags,
                const CGSegmentId &last) __asm__("FUN_08e2ca1c");
    int session(int &session) __asm__("FUN_08e2c274");
    int changedSection(int &index, CGSegmentId &id, int &flags) __asm__("FUN_08e2bef8");
};

class CGMostDistanceValue {
public:
    int value() const __asm__("FUN_0809d630");
};

class CGMostDistanceFunction {
public:
    const CGMostDistanceValue &distance() const { return m_distance; }

private:
    int m_0[112];
    CGMostDistanceValue m_distance;
};

class CGMostOperationStateValue {
public:
    int value() const __asm__("FUN_0809d03c");
};

class CGMostOperationStateFunction {
public:
    const CGMostOperationStateValue &state() const { return m_state; }

private:
    int m_0[106];
    CGMostOperationStateValue m_state;
};

class CGMostNavigationProxy {
public:
    const CGMostOperationStateFunction *operationState() __asm__("FUN_081a8b50");
    const CGMostDistanceFunction *distanceToDestination() __asm__("FUN_081a8d94");
    const CGMostDistanceFunction *newRouteSection() __asm__("FUN_081a942c");
};

class CGNavDevMostClient {
public:
    CGMostNavigationProxy *m_navigation;
    int m_4[140];
    CGMostRouteSectionFunction m_routeSections;
};

class CGNavDevApplication {
public:
    CGNavDevMostClient &most() { return m_most; }
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v32();
    virtual void v36();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v52();
    virtual void v56();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v72();
    virtual void v76();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v92();
    virtual void v96();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v112();
    virtual void v116();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v132();
    virtual void v136();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v152();
    virtual void v156();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v172();
    virtual void v176();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v192();
    virtual void v196();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v212();
    virtual void v216();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual void v232();
    virtual void v236();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v252();
    virtual void v256();
    virtual void v260();
    virtual void v264();
    virtual void sendRouteCommand(const CGNavDevCommand &command, int priority);
    virtual void v272();
    virtual void v276();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v292();
    virtual void v296();
    virtual void v300();
    virtual void v304();
    virtual void v308();
    virtual void v312();
    virtual void v316();
    virtual void v320();
    virtual void v324();
    virtual void v328();
    virtual void v332();
    virtual void v336();
    virtual void v340();
    virtual void v344();
    virtual void v348();
    virtual void v352();
    virtual void v356();
    virtual void v360();
    virtual void v364();
    virtual void v368();
    virtual void v372();
    virtual void v376();
    virtual void v380();
    virtual void v384();
    virtual void v388();
    virtual void v392();
    virtual void v396();
    virtual void v400();
    virtual void v404();
    virtual void v408();
    virtual void v412();
    virtual void v416();
    virtual void v420();
    virtual void v424();
    virtual void v428();
    virtual void v432();
    virtual void v436();
    virtual void v440();
    virtual void v444();
    virtual void v448();
    virtual void v452();
    virtual void v456();
    virtual void v460();
    virtual void v464();
    virtual void v468();
    virtual void v472();
    virtual void v476();
    virtual void v480();
    virtual void v484();
    virtual void v488();
    virtual void v492();
    virtual void v496();
    virtual void v500();
    virtual void v504();
    virtual void onSpecialSegments(const int &result, const CGNavAppAttributeK &segments);
    virtual void onSegmentation(const int &result, const CGNavAppAttributeK &segments, int handle, int count);
    virtual void onDestinations(const CGNavAppAttributeK &segments);
    virtual void onActualDestination(int index);
    virtual void onDistanceToDestination(int distance);
    virtual void onSections(const CGNavAppAttributeK &segments);
    virtual void onActualDestinationIndex(int index);
    virtual void onDistanceToSection(int distance);
    virtual void onStreetSegments(const CGNavAppAttributeK &segments);
    virtual void onActualSectionIndex(int index);
    virtual void onDistanceToStreet(int distance);
    virtual void onRoute(const CGNavAppAttributeK &segments);
    virtual void onAlternatives(const CGNavAppAttributeK &segments);
    virtual void onBlocks(const CGNavAppAttributeK &segments);
    virtual void onPreviousRoute(const CGNavAppAttributeK &segments);
    virtual void onGuidedTours(const CGNavAppAttributeK &segments);
    virtual void v572();
    virtual void v576();
    virtual void v580();
    virtual void v584();
    virtual void v588();
    virtual void v592();
    virtual void v596();
    virtual void onTrails(const CGNavAppAttributeK &segments);

    int m_4[1298];
    CGNavDevMostClient m_most;
};

struct CGNavDevEventMessage {
    int m_0;
    short m_4;
    unsigned short m_function;
    int m_8[2];
    int m_value;
};

struct CGNavDevEvent {
    int m_0[5];
    CGNavDevEventMessage m_message;
};

const char *mostFunctionName(int function) __asm__("FUN_08d883f8");

enum CGNavDevRTState {
    STATE_DISCONNECTED,
    STATE_INIT,
    STATE_IDLE,
    STATE_GET_ROOT_NODE,
    STATE_ROOT_NODE_AVAILABLE,
    STATE_UPDATE_ROOT_NODE,
    STATE_GET_LEVEL0,
    STATE_LEVEL0_AVAILABLE,
    STATE_GET_TRAILS,
    STATE_GET_LEVEL1,
    STATE_LEVEL1_AVAILABLE,
    STATE_GET_LEVEL3,
    STATE_LEVEL3_AVAILABLE,
    STATE_GET_LEVEL4,
    STATE_LEVEL4_AVAILABLE,
    STATE_GET_SPECIAL_LIST,
    STATE_UPDATE_NODE
};

enum CGRouteRequestState { REQUEST_NONE, REQUEST_PENDING, REQUEST_SENT };

class CGRouteAttributeList {
public:
    void append(const unsigned char &attribute) __asm__("FUN_08066ae0");
    void clear() { resize(0, 0); }

private:
    void resize(int count, const unsigned char &value) __asm__("FUN_08066840");

    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CGNavDevMachine {
public:
    CGNavDevMachine(const CHBString &name, CGNavDevApplication *application);
    virtual void v0();
    virtual void v4();
    virtual void onStatus(const CGNavDevEvent &event);
    virtual void onError(const CGNavDevEvent &event);
    virtual CHBString name() const;
    virtual CHBString stateText() const;
    virtual int state() const;
    virtual void v28();
    virtual ~CGNavDevMachine();
    virtual void v40();
    virtual void init();
    virtual void v48();
    virtual void v52();
    virtual void v56();
    virtual void setState(short state);

private:
    int m_4[4];
};

class CGNavDevRTSM : public CGNavDevMachine {
public:
    CGNavDevRTSM(const CHBString &name, CGNavDevApplication *application);
    virtual void onStatus(const CGNavDevEvent &event);
    virtual void onError(const CGNavDevEvent &event) __asm__("FUN_08d6ccd8");
    virtual ~CGNavDevRTSM();
    virtual void v64();
    virtual void v68();
    virtual void getSpecialSegments();
    virtual void requestSegmentation(const CGRouteSegment &segment, int detail, const int &maximumSize, const int &maximumDistance,
                                     const int &kind, const int &handle);
    virtual const char *stateName() const __asm__("FUN_08d6c5a4");
    virtual void clearLevels(int level) __asm__("FUN_08d6fe68");
    virtual void sendNewRouteArrived();
    virtual void onRouteSectionChanged();
    virtual CGRouteTreeNode *findNode(CGSegmentId id) __asm__("FUN_08d6c688");
    virtual void receiveRootNode() __asm__("FUN_08d6bbd0");
    virtual void receiveLevel0() __asm__("FUN_08d6bcd4");
    virtual int receiveTrails() __asm__("FUN_08d6d9a8");
    virtual int receiveLevel1() __asm__("FUN_08d6d644");
    virtual int receiveLevel3() __asm__("FUN_08d6d1e4");
    virtual int receiveLevel4() __asm__("FUN_08d6f8b8");
    virtual int receiveSpecialList() __asm__("FUN_08d6f2b0");
    virtual int receiveUpdateNode() __asm__("FUN_08d6be9c");
    virtual int updateNextNode() __asm__("FUN_08d6ded8");
    virtual void requestSections(int level, CGRouteTreeNode *node, int maximumCount, int isSingle, int withParent, int withLists,
                                 int isDirect) __asm__("FUN_08d6c384");
    virtual void sendStreetSegments() __asm__("FUN_08d6e284");
    virtual void sendSpecialSegments() __asm__("FUN_08d6e038");
    virtual int levelDistance(int from, int to, int maximumCount, int isSingle) const __asm__("FUN_08d6c500");
    virtual void onDistanceToDestination() __asm__("FUN_08d6b824");
    virtual void onRouteSections() __asm__("FUN_08d6c9e8");
    virtual void onTrailSections() __asm__("FUN_08d6dd28");
    virtual void onNewRouteSection() __asm__("FUN_08d6b9f0");
    virtual void refreshList(int nodeType) __asm__("FUN_08d6c868");
    virtual int isExpectedSession(int session) __asm__("FUN_08d6c784");

    CGNavDevApplication *application() const __asm__("FUN_08d6889c");
    int registerFunction(unsigned short function, int isOnce) __asm__("FUN_08d68860");
    int unregisterFunction(unsigned short function) __asm__("FUN_08d68880");
    void requestStreetSegments(const CGRouteSegment &segment, const int &maximumSize, const int &maximumDistance)
        __asm__("FUN_08d6b5d0");
    void requestSpecialSegments(const CGRouteSegment &segment, const int &maximumSize, const int &maximumDistance)
        __asm__("FUN_08d6b6ec");
    void getSegmentationResult(const CGRouteSegment &segment, int detail, const int &maximumSize,
                               const int &maximumDistance, const int &kind, const int &handle) __asm__("FUN_08d6cef8");

protected:
    CGRouteTreeNode m_root;
    int m_416;
    int m_isOperable;
    CGRouteAttributeList m_attributes;
    CGMostRouteSectionList m_sections;
    int m_636[7];
    int m_session;
    CGSegmentId m_trailId;
    CGSegmentId m_listId;
    CGSegmentId m_updateId;
    CGSegmentId m_trailsId;
    CGSegmentIdList m_updateQueue;
    int m_distanceToDestination;
    CGRouteSegment m_streetSegment;
    int m_streetMaximumSize;
    int m_streetMaximumDistance;
    CGRouteTreeNode m_specialNode;
    int m_streetRequest;
    int m_streetDistance;
    CGRouteSegment m_specialSegment;
    int m_specialMaximumSize;
    int m_specialMaximumDistance;
    int m_specialRequest;
    int m_specialDistance;
    int m_specialLevel;
    int m_specialReturnState;
    int m_areStreetsRequested;
};

#endif
