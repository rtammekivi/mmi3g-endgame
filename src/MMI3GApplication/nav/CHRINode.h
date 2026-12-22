#ifndef CHRINODE_H
#define CHRINODE_H

#pragma interface

#include "CHRISegmentId.h"
#include "CNavCoordinate.h"

extern char hriInfo[] __asm__("d_09b0dac8");
extern char hriError[] __asm__("d_09b0dad8");
extern char hriWarning[] __asm__("d_09b0dae8");
extern int isTreeChanged __asm__("d_09a32a0c");

enum { eChangedWay = 8, eRemoved = 16, eChangedState = 32, eChangedExpansion = 64, eChangedNode = 128 };

class CHRIChangeStatus {
public:
    CHRIChangeStatus();
    void set(int change) __asm__("FUN_08218f64");

    char m_changes;
    int m_distance;
    int m_8;
};

class CHRITrip;
class CHRITrailSet;
class CHRINodeSpecial;
class CHRIPendingNode;
class CHRINodeWithWay;
class CHRIDirectoryNode;

class CRouteHandle;
struct SGrmDestinationInfo;

class CHRINodeRequest {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void visitDirectory(CHRIDirectoryNode *node);
    virtual void visitSpecial(CHRINodeSpecial *node);
    virtual void visitTrip(CHRITrip *node);
    virtual void pad5();
    virtual void visitTrailSet(CHRITrailSet *node);
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual void visitPending(CHRIPendingNode *node);

    int m_selection;
};

class CHRINode {
public:
    CHRINode();
    virtual ~CHRINode();
    virtual void visit(CHRINodeRequest *request);
    virtual int routeHandle();
    virtual int childCount();
    virtual int expansion() __asm__("FUN_08217c2a");
    virtual void dump();
    virtual int checkChildren();
    virtual int findChild(const CHRISegmentId &id);
    virtual CHRIChangeStatus changeStatus();
    virtual void update();
    virtual void changed();
    virtual void printName(const char *name);

    int isValid() const __asm__("FUN_08217baa");
    void setParent(const CHRISegmentId &parent) __asm__("FUN_08217b68");
    void validate() __asm__("FUN_08217b80");
    void invalidate() __asm__("FUN_08217b98");
    void sendChangeStatus(const CHRIChangeStatus &status) __asm__("FUN_08217c3c");
    void sendRemoved() __asm__("FUN_08217d1c");
    void sendChangedWay() __asm__("FUN_08217d58");
    int find(const CHRISegmentId &id) __asm__("FUN_08217bbc");
    int check() __asm__("FUN_08217dd0");
    void print(const char *name) __asm__("FUN_08217e48");
    const CHRISegmentId &id() const __asm__("FUN_081fd2f0");

    CHRISegmentId m_id;
    CHRISegmentId m_parent;
    int m_isValid;
};


class CHRIWay {
public:
    void set(int first, int last, unsigned short options) __asm__("FUN_08228818");
    void setRange(int number, int start, int startOffset, int end, int endOffset) __asm__("FUN_08228560");
    void setWay(int number, int start, int startOffset, int end, int endOffset) __asm__("FUN_08228bcc");
    void setWay(int number, int type, const CNavCoordinate &start, const CNavCoordinate &end, int option)
        __asm__("FUN_08228bcc");
    void setNumber(int number) __asm__("FUN_0822871c");
    void setState(int state) __asm__("FUN_082286e8");
    void setExpansion(int expansion) __asm__("FUN_08212c0c");
    void clear() __asm__("FUN_08228630");
    void clearDistances() __asm__("FUN_08228c98");
    void refresh() __asm__("FUN_082290f4");
    void release() __asm__("FUN_08228cf8");

    int number() const __asm__("FUN_08228526");
    int state() const __asm__("FUN_08212c1c");
    int tripNumber() const __asm__("FUN_081fd05a");
    int segmentNumber() const __asm__("FUN_081fd06a");
    int wayId() const __asm__("FUN_081fd07a");
    int level() const __asm__("FUN_081fd08a");
    int expansion() const __asm__("FUN_08228e64");
    int isActive() const __asm__("FUN_08228ab0");
    int isExpanded() const __asm__("FUN_08228ad4");
    int isUsed() const __asm__("FUN_08228bac");
    int isAvailable() const __asm__("FUN_08228d22");
    int open(CRouteHandle *handle) const __asm__("FUN_0822889c");
    int destination(CNavCoordinate *position) const __asm__("FUN_08228f04");
    int isAlternative() const __asm__("FUN_08228a5c");
    int isChanged(int *isNew) __asm__("FUN_08228b0c");
    int isStateChanged() __asm__("FUN_08228cb8");
    void setDestinationInfo(const SGrmDestinationInfo &info) __asm__("FUN_08228cc8");
    void setNodeId(const CHRISegmentId &id) __asm__("FUN_08212c2c");
    unsigned usedVectors() const __asm__("FUN_08229328");
    unsigned allVectors() const __asm__("FUN_08229394");
    int isCurrent() const __asm__("FUN_08228d38");
    int *data() const __asm__("FUN_082289e4");

private:
    int m_data[52];
};

class CHRINodeWithWay : public CHRINode {
public:
    CHRINodeWithWay();
    virtual ~CHRINodeWithWay();

    void setIndex(const CHRISegmentId &parent, int index, int isVisible) __asm__("FUN_082147c0");
    CHRIWay *way() __asm__("FUN_08214880");
    int wayNumber() const __asm__("FUN_08214868");
    int isVisible() const __asm__("FUN_082148d8");
    int hasWay() const __asm__("FUN_08214894");

    void init(const CHRISegmentId &parent, int first, int last, short options) __asm__("FUN_08214760");
    void reset() __asm__("FUN_08214814");
    void collectChanges(CHRIChangeStatus &status, int wayId) __asm__("FUN_082148fc");
    int deleteWay() __asm__("FUN_08214988");
    int removeWay() __asm__("FUN_08214a18");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_08214660");
    virtual void dump() __asm__("FUN_08214a64");
    virtual int isFree();
    virtual int clearWay();

    CHRIWay m_way;
    int m_isVisible;
};

class CHRIGroupNode : public CHRINode {
public:
    CHRIGroupNode();
    virtual ~CHRIGroupNode();
    virtual int expansion() __asm__("FUN_08214c52");
    CHRIGroupNode &operator=(const CHRIGroupNode &other) __asm__("FUN_082165b4");

    int m_64;
};

class CHRIPendingNode : public CHRIGroupNode {
public:
    CHRIPendingNode();
    virtual ~CHRIPendingNode();
    virtual void visit(CHRINodeRequest *request) __asm__("FUN_08214498");
    virtual void update() __asm__("FUN_082144da");
    virtual void dump() __asm__("FUN_08214504");

    void init(const CHRISegmentId &parent) __asm__("FUN_08214450");
    int findWay(const CHRISegmentId &id) __asm__("FUN_0821456c");
    int size() const __asm__("FUN_082144f4");
};

class CGrmRouteInfo;

class CHRITemporaryNode : public CHRINodeWithWay {
public:
    CHRITemporaryNode();
    virtual ~CHRITemporaryNode();

    void assign(const CHRISegmentId &id, int number) __asm__("FUN_08214620");
    void setSegment(const CHRISegmentId &id) __asm__("FUN_08214638");
};

struct STripSegmentInfo;

class CHRITripSegment : public CHRINodeWithWay {
public:
    CHRITripSegment();
    virtual ~CHRITripSegment();

    void init(const CHRISegmentId &parent, int trip, int segment) __asm__("FUN_08212cb8");
    void assign(int type, const CGrmRouteInfo *info) __asm__("FUN_08212df4");
    void assignWay(int number) __asm__("FUN_08212fbc");
    void removeTrip() __asm__("FUN_08213510");
    int readInfo(STripSegmentInfo *info) __asm__("FUN_08212d14");
    virtual void update() __asm__("FUN_08212d68");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_0821309c");

    int m_journeyId;
};

struct STripInfo {
    int isActive() const { return m_flags & 1; }

    struct SSegment {
        int m_type;
        int m_4[3];
    };

    int m_segmentCount;
    int m_segment;
    int m_8;
    int m_lastSegment;
    int m_16;
    int m_flags;
    int m_24[3];
    SSegment m_segments[59];
    int m_980;
    int m_changeCount;
};

int readTrip(int trip, STripInfo *info) __asm__("FUN_08ed0c8c");
int isInRange(int index, int size) __asm__("FUN_08213858");

class CHRITrip : public CHRINode {
public:
    enum { eSegments = 60 };

    CHRITrip();
    virtual ~CHRITrip();

    void init(const CHRISegmentId &parent, int trip) __asm__("FUN_082135b8");
    void setChangeCount(int count) __asm__("FUN_0821362c");
    void visitSegments(CHRINodeRequest *request) __asm__("FUN_08213644");
    virtual void visit(CHRINodeRequest *request) __asm__("FUN_08213694");
    CHRITripSegment *findSegment(int selection) __asm__("FUN_08213798");
    CHRITripSegment *segment(int index) __asm__("FUN_08213874");
    void assign(int type, const CGrmRouteInfo *info) __asm__("FUN_082138c4");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_0821393c");
    void setSegmentCount(int count) __asm__("FUN_08213a6c");
    virtual void update() __asm__("FUN_08213b04");
    virtual void dump() __asm__("FUN_08213bec");

private:
    int m_segmentCount;
    CHRITripSegment m_segments[eSegments];
};

struct SNavPosition {
    int m_longitude;
    int m_latitude;
    int m_height;
};

struct SUnblockInfo {
    int hasTrip() const { return (m_mode == 1) | (m_mode == 3); }

    int m_mode;
    int m_distance;
    SNavPosition m_position;
    int m_trip;
    int m_segment;
    int m_changeCount;
};

class CHRIBlockedRoute : public CHRINodeWithWay {
public:
    CHRIBlockedRoute();
    virtual ~CHRIBlockedRoute();

    int isHidden() __asm__("FUN_08218fd0");
    int isShown() __asm__("FUN_0821900c");
    int usage() __asm__("FUN_08219084");
    int isBlocked() __asm__("FUN_082190b0");
    virtual void update() __asm__("FUN_082190ec");
    void checkUnblock() __asm__("FUN_0821915c");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_082192bc");
    void setUnblockInfo(int distance, const SNavPosition &position, int trip, int segment, int changeCount)
        __asm__("FUN_08219344");
    int adopt(int number, int usage, int option, int trip, int segment, int changeCount) __asm__("FUN_0821949c");
    int blockSegmentsInKDV(int flags, const CRouteHandle &handle, int start, int end, int distance,
                           const CNavCoordinate &position, int trip, int segment, int changeCount)
        __asm__("FUN_08219568");
    int blockByLength(int flags, CHRINodeWithWay *node, int length) __asm__("FUN_082196ec");
    int blockByDistance(int flags, CHRINodeWithWay *node, int start, int end) __asm__("FUN_082198b8");
    int blockByIndex(int flags, CHRINodeWithWay *node, int start, int end) __asm__("FUN_08219a6c");
    virtual void dump() __asm__("FUN_08219c00");
    int isForTrip(int trip, int segment, int changeCount) __asm__("FUN_08219d00");
    virtual int clearWay() __asm__("FUN_08219d70");

    int m_usage;
};

class CHRIMarkedWay : public CHRINodeWithWay {
public:
    CHRIMarkedWay();
    virtual ~CHRIMarkedWay();

    void setWayId(int id) __asm__("FUN_08219ed0");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_08219ee8");
};

class CHRIAlternativeWay : public CHRINodeWithWay {
public:
    CHRIAlternativeWay();
    virtual ~CHRIAlternativeWay();

    void checkState() __asm__("FUN_0822bdec");

    int m_276;
};

class CHRINodeSpecial : public CHRIGroupNode {
public:
    enum { eBlocked = 16, eMarked = 20, eAlternatives = 1, eNodes = eBlocked + eMarked + eAlternatives, eFirstFree = 2 };

    CHRINodeSpecial();
    virtual ~CHRINodeSpecial();

    void init(const CHRISegmentId &parent) __asm__("FUN_08216bcc");
    void visitAlternative(CHRINodeRequest *request) __asm__("FUN_08216c80");
    void visitMarked(CHRINodeRequest *request) __asm__("FUN_08216cc4");
    void visitBlocked(CHRINodeRequest *request) __asm__("FUN_08216d1c");
    virtual void visit(CHRINodeRequest *request) __asm__("FUN_08216d74");
    void assign(int type, int option, const CGrmRouteInfo *info) __asm__("FUN_08216e28");
    int removeNode(CHRINodeWithWay *node) __asm__("FUN_08216ec8");
    int remove(const CHRISegmentId &id) __asm__("FUN_08216f00");
    int removeId(const CHRISegmentId &id) __asm__("FUN_08216f7c");
    int clearMarked() __asm__("FUN_08216f90");
    int clearBlocked() __asm__("FUN_08216fe8");
    int clearFirst() __asm__("FUN_0821704c");
    int clearPreferred() __asm__("FUN_0821708c");
    int clearAlternative() __asm__("FUN_082170c8");
    int clearNodes(int selection) __asm__("FUN_08217104");
    CHRIBlockedRoute *freeBlocking() __asm__("FUN_082171f8");
    CHRIBlockedRoute *blockByIndex(int flags, CHRINodeWithWay *node, int start, int end) __asm__("FUN_08217260");
    CHRIBlockedRoute *blockByDistance(int flags, CHRINodeWithWay *node, int start, int end) __asm__("FUN_082172b4");
    CHRIBlockedRoute *blockByLength(int flags, CHRINodeWithWay *node, int length) __asm__("FUN_082171a4");
    CHRIBlockedRoute *findBlocked(int flags, const CHRISegmentId &id) __asm__("FUN_08217308");
    CHRIBlockedRoute *preferredWay() __asm__("FUN_08217378");
    CHRIBlockedRoute *adoptAsMarkedWay(int number, int usage, int option, int trip, int segment, int changeCount)
        __asm__("FUN_0821738c");
    int removeForTrip(int trip, int segment, int usage) __asm__("FUN_08217440");
    int hasForTrip(int trip, int segment, int changeCount, int usage) __asm__("FUN_082174d4");
    virtual void update() __asm__("FUN_08217554");
    void checkNode(CHRINodeWithWay *node, CHRIChangeStatus &status) __asm__("FUN_08217570");
    void checkAlternative(CHRIChangeStatus &status) __asm__("FUN_082175e0");
    void checkBlocked(CHRIChangeStatus &status) __asm__("FUN_0821762c");
    CHRINodeWithWay *findVisible(const CHRISegmentId &id) __asm__("FUN_082176ec");
    int hasVisible() __asm__("FUN_08217760");
    virtual void dump() __asm__("FUN_082177c4");
    void updateGuidedTourBlocking() __asm__("FUN_08217814");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_082179f8");

private:
    CHRIBlockedRoute m_blocked[eBlocked];
    CHRIMarkedWay m_marked[eMarked];
    CHRIAlternativeWay m_alternatives[eAlternatives];
    CHRINodeWithWay *m_nodes[eNodes];
};

class CNTMTrail;
class CTrailInfo;

class CHRINodeTrail : public CHRIGroupNode {
public:
    CHRINodeTrail(const CNTMTrail &trail);
    CHRINodeTrail(const CHRINodeTrail &other);
    virtual ~CHRINodeTrail();
    CHRINodeTrail &operator=(const CHRINodeTrail &other) __asm__("FUN_082165e4");

    int removeTrail() __asm__("FUN_08216a18");
    int storeMetaInfo(const CTrailInfo &info) __asm__("FUN_08216a60");
    void setVisibility(int visibility) __asm__("FUN_08216abc");

private:
    short m_trailId;
    int m_visibility;
};

class CHRITrails {
public:
    enum { eMaximum = 15 };

    virtual ~CHRITrails();

    unsigned size() const __asm__("FUN_08215f40");
    CHRINodeTrail *at(unsigned index) __asm__("FUN_08215f54");
    const CHRINodeTrail *at(unsigned index) const __asm__("FUN_08216258");
    void append(const CHRINodeTrail &trail) __asm__("FUN_0821661c");
    void clear() __asm__("FUN_08216318");
    void remove(unsigned index) __asm__("FUN_08216700");

private:
    CHRINodeTrail m_trails[eMaximum];
    unsigned m_count;
};

class CNodeListMsg;

class CHRITrailSet : public CHRINode {
public:
    CHRITrailSet();
    virtual ~CHRITrailSet();

    void init(const CHRISegmentId &parent) __asm__("FUN_08215ef8");
    void visitTrails(CHRINodeRequest *request) __asm__("FUN_08215f6c");
    virtual void visit(CHRINodeRequest *request) __asm__("FUN_08215fd8");
    void collect(int selection, CNodeListMsg *message) __asm__("FUN_0821603c");
    CHRINodeTrail *findTrail(const CHRISegmentId &id, unsigned *index) __asm__("FUN_082160b0");
    CHRINodeTrail *trail(const CHRISegmentId &id) __asm__("FUN_08216144");
    void storeMetaInfo(const CHRISegmentId &id, const CTrailInfo &info) __asm__("FUN_08216164");
    void setVisibility(const CHRISegmentId &id, int visibility) __asm__("FUN_082161f0");
    virtual int findChild(const CHRISegmentId &id) __asm__("FUN_08216270");
    int removeAll() __asm__("FUN_08216330");
    int removeTrails() __asm__("FUN_082163d4");
    int size() const __asm__("FUN_0821642c");
    int removeTrail(const CHRISegmentId &id) __asm__("FUN_082167b0");
    virtual void dump() __asm__("FUN_0821644c");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_082164c4");
    virtual void update() __asm__("FUN_08216658");

private:
    CHRITrails m_trails;
};

class CGuidedTourSource {
public:
    virtual int isAvailable();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual int deletedTours(unsigned *count, int *ids);
    virtual int currentTour();
    virtual int count();
    virtual int seek(int id);
    virtual int first();
    virtual int next();
    virtual int contains(int id);
    virtual void pad11();
    virtual const void *record();
    virtual int firstDestination();
    virtual int nextDestination();
    virtual int seekDestination(int index);
    virtual int extra();
};

class CDestinationListMsg;

class CHRIGuidedTour : public CHRINode {
public:
    CHRIGuidedTour();
    virtual ~CHRIGuidedTour();

    int tourId() const __asm__("FUN_081fd302");
    void set(CGuidedTourSource *source) __asm__("FUN_08215900");
    void setId(int id) __asm__("FUN_0821597c");
    void setGuidedTour(const CHRISegmentId &id, CGuidedTourSource *source) __asm__("FUN_082159d8");
    int destinations(unsigned start, unsigned end, int selection, CDestinationListMsg *message)
        __asm__("FUN_08215ab4");
    const CHRISegmentId &destinationId() __asm__("FUN_08215bac");

private:
    struct SRecord {
        int m_index;
        int m_id;
        int m_8[261];
    };

    CGuidedTourSource *m_source;
    SRecord m_record;
    CHRISegmentId m_destinationId;
};

class CHRIGuidedTourSet : public CHRINode {
public:
    CHRIGuidedTourSet();
    virtual ~CHRIGuidedTourSet();

    void init(const CHRISegmentId &parent) __asm__("FUN_08214edc");
    virtual void visit(CHRINodeRequest *request) __asm__("FUN_08215210");
    virtual int expansion() __asm__("FUN_08217c2a");
    virtual void dump() __asm__("FUN_08215388");
    virtual void update() __asm__("FUN_08215728");
    void collect(const void *selection, CNodeListMsg *message, const CHRISegmentId &previous, int option)
        __asm__("FUN_08214f58");
    void destinations(const CHRISegmentId &id, int selection, CDestinationListMsg *message) __asm__("FUN_08215154");
    int isExpandable(int option) __asm__("FUN_082152f8");

private:
    struct STourNames {
        STourNames();

        char m_text[2000];
    };

    CGuidedTourSource *m_source;
    CHRIGuidedTour m_tour;
    CHRIGuidedTour m_previous;
    int m_count;
    STourNames m_names;
    int m_next;
    int m_4372;
    CHRISegmentId m_lastId;
};

class CHRIDirectoryNode : public CHRIGroupNode {
public:
    enum { eTrips = 8 };

    CHRIDirectoryNode();
    virtual ~CHRIDirectoryNode();

    void visitTrips(CHRINodeRequest *request) __asm__("FUN_08217f8c");
    virtual void visit(CHRINodeRequest *request) __asm__("FUN_08217fdc");
    CHRITripSegment *findTripSegment(int selection) __asm__("FUN_0821817c");
    CHRITripSegment *tripSegment(int trip, int segment) __asm__("FUN_08218228");
    void getNodes(int criterion, int selection, CNodeListMsg *message, int option) __asm__("FUN_0821828c");
    CHRINodeWithWay *findNodeWithWay(const CHRISegmentId &id) __asm__("FUN_082184f8");
    virtual int findChild(const CHRISegmentId &id) __asm__("FUN_082185ec");
    void setVisibility(const CHRISegmentId &id, int visibility) __asm__("FUN_082186b8");
    void storeMetaInfo(const CHRISegmentId &id, const CTrailInfo &info) __asm__("FUN_08218728");
    void assignTrip(int type, const CGrmRouteInfo *info) __asm__("FUN_08218798");
    void assign(int type, int option, const CGrmRouteInfo *info) __asm__("FUN_08218810");
    CHRIBlockedRoute *blockCurrent(int flags, int selection, int length) __asm__("FUN_0821886c");
    CHRIBlockedRoute *block(int flags, const CHRISegmentId &id) __asm__("FUN_082188bc");
    CHRIBlockedRoute *blockByDistance(int flags, const CHRISegmentId &id, int start, int end) __asm__("FUN_082189b0");
    CHRIBlockedRoute *block(int flags, const CHRISegmentId &from, const CHRISegmentId &to) __asm__("FUN_08218a5c");
    int remove(const CHRISegmentId &id) __asm__("FUN_08218bec");
    int clearNodes(unsigned selection) __asm__("FUN_08218c60");
    virtual CHRIChangeStatus changeStatus() __asm__("FUN_08218ce0");
    virtual void dump() __asm__("FUN_08218e00");

private:
    CHRITrip m_trips[eTrips];
    CHRINodeSpecial m_special;
    CHRITrailSet m_trails;
    CHRIPendingNode m_pending;
    CHRIGuidedTourSet m_guidedTours;
};

#endif
