#ifndef CGNAVRTX_H
#define CGNAVRTX_H

#pragma interface

#include "CHBTrace.h"
#include "CHBList.h"
#include "CSGNavProxies.h"
#include "CSGNavEvents.h"
#include "CSPHNavTraceCtrl.h"

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

struct SNavSegmentPosition {
    SNavSegmentPosition()
    {
        m_side = -18;
        m_tile = 0;
        m_segment = 0;
        m_level = 0;
        m_offset = 0;
    }

    int m_tile;
    int m_segment;
    int m_level;
    int m_offset;
    signed char m_side;
};

class CNavRoadSegmentId {
public:
    CNavRoadSegmentId();
    CNavRoadSegmentId(const CNavRoadSegmentId &other);
    virtual ~CNavRoadSegmentId();
    CNavRoadSegmentId &operator=(const CNavRoadSegmentId &other) __asm__("FUN_081b03bc");
    bool operator==(const CNavRoadSegmentId &other) const __asm__("FUN_081b029c");
    void set(int tile, int segment, int level, int offset) __asm__("FUN_081b047c");
    int toString(CHBString &text) const __asm__("FUN_081b060c");
    void get(int &tile, int &segment, int &level, int &offset) const __asm__("FUN_081b045c");

private:
    int m_data[4];
};

struct SNavSegmentRange {
    SNavSegmentRange &operator=(const SNavSegmentRange &other)
    {
        m_firstTile = other.m_firstTile;
        m_firstSegment = other.m_firstSegment;
        m_lastTile = other.m_lastTile;
        m_lastSegment = other.m_lastSegment;
        return *this;
    }

    int m_firstTile;
    int m_firstSegment;
    int m_lastTile;
    int m_lastSegment;
};

class CNavSegmentCard {
public:
    CNavSegmentCard();
    CNavSegmentCard(const CNavRoadSegmentId &id, bool isDrivenLeft, int index, int firstIndex, int lastIndex, int type);
    CNavSegmentCard &operator=(const CNavSegmentCard &other) __asm__("FUN_0815d168");
    virtual ~CNavSegmentCard();
    int getLastIndex() const { return m_lastIndex; }
    int getType() const { return m_type; }
    int getFirstIndex() const { return m_firstIndex; }
    int getLength() const { return m_length; }
    const SNavSegmentRange &getRange() const { return m_range; }

    SNavSegmentRange m_range;
    bool m_isToll;
    int m_firstIndex;
    int m_lastIndex;
    int m_length;
    int m_type;
};

class CNavWayDetails;

class CNavSegmentCards {
public:
    CNavSegmentCards();
    CNavSegmentCards &operator=(const CNavSegmentCards &other) __asm__("FUN_08164038");
    void resize(int count) __asm__("FUN_081632f0");
    void append(const CNavWayDetails &details) __asm__("FUN_0816431c");
    ~CNavSegmentCards();

private:
    int m_data[23];
};

class CNavRoadPositions;

class CNavRoadSegment {
public:
    CNavRoadSegment();
    CNavRoadSegment(const CNavRoadPositions &positions);
    ~CNavRoadSegment();
    CNavRoadSegment &operator=(const CNavRoadSegment &other) __asm__("FUN_08115058");

    int m_0;
    SNavSegmentRange m_range;

private:
    int m_20[7];
};

class CNavRoadSegmentInfos;

class CNavRoadPosition : public SNavSegmentPosition {
public:
    CNavRoadPosition();
    CNavRoadPosition(CNavRoadSegmentId id, bool isDrivenLeft, int time, int direction, int type);
    ~CNavRoadPosition();
    SNavSegmentPosition position() const __asm__("FUN_08164ee0");
    CNavRoadPosition &operator=(const CNavRoadPosition &other) __asm__("FUN_0810f4ca");

    int m_type;
    int m_time;
    int m_direction;
};

class CNavRoadPositions {
public:
    CNavRoadPositions();
    ~CNavRoadPositions();
    CNavRoadSegment segmentAt(int index) const __asm__("FUN_08165378");
    const CNavRoadPosition &at(int index) const __asm__("FUN_08164f70");
    void append(const CNavRoadPosition &position) __asm__("FUN_0816535c");
    void resize(int count) __asm__("FUN_0816502c");
    void clear() __asm__("FUN_0816517c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[10];
};

class CNavRoadSegments {
public:
    CNavRoadSegments();
    void build(const CNavRoadSegmentInfos &segments) __asm__("FUN_08165448");
    void clear() __asm__("FUN_081651b8");
    CNavRoadSegment at(int index) const __asm__("FUN_08165428");
    SNavSegmentPosition positionAt(int index) const __asm__("FUN_08164fa8");
    int count() const __asm__("FUN_08164f2c");
    CNavSegmentCards toCards() const __asm__("FUN_081655ec");

private:
    CNavRoadPositions m_positions;
    bool m_isDrivenLeft;
};

class CNavWayPosition {
public:
    CNavWayPosition(const CNavWayPosition &other);
    ~CNavWayPosition();

private:
    int m_data[2];
};

class CNavWaySigns {
public:
    CNavWaySigns(const CNavWaySigns &other);
    ~CNavWaySigns();
    bool operator==(const CNavWaySigns &other) const __asm__("FUN_08341394");

private:
    int m_data[6];
};

class CNavWayIcons {
public:
    CNavWayIcons(const CNavWayIcons &other);
    ~CNavWayIcons();
    bool operator==(const CNavWayIcons &other) const __asm__("FUN_0833fcec");

private:
    int m_data[6];
};

class CNavWayDetails {
public:
    CNavWayDetails();
    CNavWayDetails(const CNavWayDetails &other);
    virtual ~CNavWayDetails();
    bool operator==(const CNavWayDetails &other) const __asm__("FUN_08162918");

    int m_type;
    CHBString m_name;
    CNavWayPosition m_position;
    int m_length;
    int m_time;
    CNavWaySigns m_signs;
    int m_direction;
    CNavWayIcons m_icons;
};

class CNavIntersection;

class CNavWaySegment {
public:
    CNavWaySegment();
    CNavWaySegment &operator=(const CNavWaySegment &other) __asm__("FUN_08162998");
    CNavWaySegment &operator=(const CNavIntersection &intersection) __asm__("FUN_08162a20");
    CNavWaySegment(const CNavWaySegment &other);
    virtual ~CNavWaySegment();
    bool operator==(const CNavWaySegment &other) const __asm__("FUN_08162a84");

    CNavRoadSegmentId m_id;
    int m_index;
    CNavRoadSegmentId m_firstId;
    CNavRoadSegmentId m_lastId;
    int m_type;
    int isToll() const { return m_isToll; }

    signed char m_isToll;
    int m_firstIndex;
    int m_lastIndex;
    int m_distance;
    int m_remaining;
    CNavWayDetails m_details;
};

class CNavWaySegmentItems {
public:
    CNavWaySegmentItems();
    CNavWaySegmentItems(const CNavWaySegmentItems &other);
    ~CNavWaySegmentItems();
    const CNavWaySegment &at(int index) const __asm__("FUN_08162c94");
    void append(const CNavWaySegment &segment) __asm__("FUN_08163848");
    void reserve(int capacity) __asm__("FUN_08163430");
    void remove(int first, int last) __asm__("FUN_08163668");
    void clear() __asm__("FUN_081635d8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[45];
};

class CNavWaySegmentList {
public:
    void clear() { m_items.clear(); }
    void reserve(int capacity) { m_items.reserve(capacity); }
    void remove(int index) { m_items.remove(index, index); }
    const CNavWaySegmentItems &items() const { return m_items; }
    CNavWaySegmentList() : m_firstLoaded(-1), m_lastLoaded(-1) { m_blockCount = 0; }
    const CNavWaySegment &at(int index) const __asm__("FUN_08162c94");
    void append(const CNavWaySegment &segment) __asm__("FUN_08163848");
    void insert(int index, int count, const CNavWaySegment &segment) __asm__("FUN_081636dc");
    int count() const { return m_items.count(); }

private:
    CNavWaySegmentItems m_items;
    CNavWaySegmentItems m_loaded;

public:
    int m_blockCount;
    int m_firstLoaded;
    int m_lastLoaded;
};

class CNavIntersection {
public:
    int m_type;
    int m_isUnnamed;
    int m_8;
    CNavRoadSegmentId m_id;
    CNavRoadSegmentId m_nextId;

    CNavIntersection();
    ~CNavIntersection();
    CNavIntersection &operator=(const CNavIntersection &other) __asm__("FUN_0833be90");
    int m_time;
    int m_direction;

private:
    int m_60[30];

public:
    CHBString m_areaName;
    CHBString m_maneuverName;
    CHBString m_roadName;

private:
    int m_192[12];

public:
    CHBString m_signs;

private:
    int m_244[31];
};

class CNavIntersections {
public:
    CNavIntersections();
    CNavIntersections(const CNavIntersections &other);
    ~CNavIntersections();
    const CNavIntersection &operator[](int index) const __asm__("FUN_08162d44");
    const CNavIntersection &last() const __asm__("FUN_08162e0c");
    void append(const CNavIntersection &intersection) __asm__("FUN_08164530");
    void removeLast() __asm__("FUN_08162c78");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[94];
};

class CNavWaySegments {
public:
    CNavWaySegments();
    void trace(int position) const __asm__("FUN_08162f70");
    CNavSegmentCard card(int index) const __asm__("FUN_08163b44");
    CNavRoadSegmentId segmentId(const int &index, const int &isFirst) const __asm__("FUN_081630b4");
    int checkIntersections(int direction, int index, int isForward) const __asm__("FUN_08162b4c");
    int find(int distance) const __asm__("FUN_08162cd0");
    int update(const CNavIntersections &intersections, int index, const CNavRoadSegmentId &id, int direction, const unsigned &level, int rangeCount) __asm__("FUN_08164814");
    int add(const CNavWaySegment &segment, int index) __asm__("FUN_08163864");
    int lengthAt(int index) const __asm__("FUN_08162d10");
    CNavIntersection firstIntersection() const __asm__("FUN_08162d80");
    CNavIntersection lastIntersection() const __asm__("FUN_08162e24");
    CNavSegmentCard at(int index) const __asm__("FUN_08163c6c");
    int count() const __asm__("FUN_08162b3c");
    void clear() __asm__("FUN_08164134");
    CNavSegmentCards toCards() const __asm__("FUN_08164338");
    int buildPseudoManeuvers() __asm__("FUN_08163da0");
    CHBString formatSigns(const CHBString &name, const CHBString &signs, int type) const __asm__("FUN_0816471c");

private:
    CNavWaySegmentList m_segments;
    CNavIntersections m_arrivals;
    CNavIntersections m_departures;
    int m_level;
    int m_1144[2];
    bool m_isDrivenLeft;
};

class CNavRoadRange {
public:
    CNavRoadRange(const CNavRoadSegment &segment, int level, int isSelected, int isExcluded, int firstOffset, int lastOffset);
    ~CNavRoadRange();

    CNavRoadSegment m_segment;
    int m_48[5];
};

class CNavRoadRanges {
public:
    CNavRoadRanges();
    CNavRoadRange &operator[](int index) __asm__("FUN_081122cc");
    void remove(int first, int last) __asm__("FUN_0815edc4");
    void append(const CNavRoadRange &range) __asm__("FUN_08117334");
    int count() const { return m_count; }
    void clear() __asm__("FUN_0811562c");
    CNavRoadRanges(const CNavRoadRanges &other);
    ~CNavRoadRanges();

private:
    int m_count;
    int m_data[19];
};

class CNavRoadCursor {
public:
    CNavRoadCursor();
    CNavRoadCursor(CNavRoadSegments *segments);
    CNavRoadSegment next() __asm__("FUN_0815e0e4");
    CNavRoadSegment previous() __asm__("FUN_0815e238");
    CNavRoadSegment seek(int index) __asm__("FUN_0815e1f4");
    SNavSegmentPosition position() const __asm__("FUN_0815da58");
    CNavRoadSegmentId segmentId() const __asm__("FUN_0815da08");
    void setIndex(int index) __asm__("FUN_0815df88");
    int index() const __asm__("FUN_0815d3c4");
    int count() const __asm__("FUN_0815da9c");
    int isAtBegin() const __asm__("FUN_0815d304");
    int isAtEnd() const __asm__("FUN_0815dfbc");
    void setRanges(const CNavRoadRanges &ranges) __asm__("FUN_0815ed84");

private:
    CNavRoadSegments *m_segments;
    int m_index;
};

class CNavWayCursor {
public:
    CNavWayCursor();
    CNavWayCursor(CNavWaySegments *segments);
    CNavSegmentCard at(int index) const __asm__("FUN_0815e268");
    CNavSegmentCard next() __asm__("FUN_0815e398");
    CNavSegmentCard previous() __asm__("FUN_0815e368");
    CNavSegmentCard seek(int index) __asm__("FUN_0815e288");
    void setIndex(int index) __asm__("FUN_0815d4f8");
    int index() const __asm__("FUN_0815d2f4");
    int count() const __asm__("FUN_0815d4e0");
    int isAtEnd() const __asm__("FUN_0815d52c");
    int isAtBegin() const __asm__("FUN_0815d318");

private:
    CNavWaySegments *m_segments;
    int m_index;
};

class CNavSelectionRange {
public:
    CNavSelectionRange();
    CNavSelectionRange(const SNavSegmentRange &range, int index, int first, int last, int level, int type, int isForward, int isRemoved, int firstOffset, int lastOffset, int length);
    ~CNavSelectionRange();
    CNavSelectionRange &operator=(const CNavSelectionRange &other) __asm__("FUN_08d65f90");
    int isExcluded() const __asm__("FUN_08d65f80");
    int getFirst() const { return m_first; }
    int getLast() const { return m_last; }
    int isSelected() const __asm__("FUN_08d65f70");
    int length() const __asm__("FUN_08d65f60");

    int m_data[7];
    int m_first;
    int m_last;
    int m_36[7];
};

class CNavSelectionRanges {
public:
    CNavSelectionRanges();
    CNavSelectionRanges(int capacity);
    void clear() __asm__("FUN_081156ec");
    CNavSelectionRanges(const CNavSelectionRanges &other);
    ~CNavSelectionRanges();
    CNavSelectionRange &operator[](int index) __asm__("FUN_08112224");
    void remove(int first, int last) __asm__("FUN_0815e544");
    void append(const CNavSelectionRange &range) __asm__("FUN_081174b8");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[18];
};

class CNavSelection {
public:
    CNavSelection();
    CNavSelection(const CNavRoadSegmentId &first, const CNavRoadSegmentId &last);
    CNavSelection &operator=(const CNavSelection &other) __asm__("FUN_08d66e9c");
    ~CNavSelection();

private:
    int m_data[184];
};

class CNavSelectionCursor {
public:
    CNavSelectionCursor();
    void setRanges(const CNavSelectionRanges &ranges) __asm__("FUN_0815dff8");

private:
    int m_data[2];
};

typedef CNavIntersection CNavRoadSegmentInfo;

class CNavRoadSegmentInfos {
public:
    const CNavRoadSegmentInfo &at(int index) const __asm__("FUN_08132548");
    int count() const { return m_count; }

private:
    int m_count;
};

class CHBInputStream;
class CMostPayload;
class CMostStream;

CMostStream &writeStatus(CMostStream &stream, const int &status) __asm__("FUN_0815d246");

CHBInputStream &readLevel(CHBInputStream &stream, int &level) __asm__("FUN_0815d1b0");
CHBInputStream &readType(CHBInputStream &stream, int &type) __asm__("FUN_0815d1ec");

class CGNavRTX;
class CMostPayload;

struct SNavRequestHandler {
    int m_function;
    int m_offset;
};

class CNavRequest;
class CHBEvent;

class CNavRequests {
public:
    CNavRequest &operator[](int index) __asm__("FUN_0815ee3c");
    void remove(int first, int last) __asm__("FUN_0815ffd0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[6];
};

class CNavRequestTimer {
public:
    void start(int milliseconds, int isSingleShot) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_data[3];
    int m_id;
};

class CNavRequestQueue {
public:
    CNavRequestQueue(CGNavRTX *target, int timeout);
    void startTimer(int milliseconds) __asm__("FUN_0815ee74");
    void process() __asm__("FUN_08160048");
    void onTimer(const CHBEvent &event) __asm__("FUN_081627bc");
    void onReply(int type, int id, int mask) __asm__("FUN_08160128");
    void lock() __asm__("FUN_0815da7c");
    void append(const CNavRequest &request) __asm__("FUN_0816040c");

private:
    int m_0[4];
    char *m_target;
    CNavRequestTimer m_timer;
    CNavRequests m_requests;
    int m_64[7];
    int m_timeout;
    int m_isLocked;
};

class CGNavRTXBase {
public:
    CGNavRTXBase();
    virtual ~CGNavRTXBase();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void reset();

private:
    int m_data[4];
};

class CSGNavRTXStub {
public:
    CSGNavRTXStub();
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void setCurrentLevel(const int &level);
    virtual void setCurrentType(const int &type);
    virtual void setRouteMode(int mode);
    virtual void setStartIndex(int index);
    virtual void setCurrentIndex(int index);
    virtual void setSelection(const CNavSelection &selection);
    virtual void setSelectedLength(int length);
    virtual void setSegmentCards(const CNavSegmentCards &cards);
    virtual void setSelectedCount(int count);
    virtual void setStatus(const int &status);
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void onSegmentationLevel(const int &result, const int &level, const int &type, const int &index);
    virtual void onSegmentSelected(const int &index, const int &result, const int &count);
    virtual void onPosition(const int &index);
    virtual void s29();
    virtual void s30();

    int getStatus() const { return m_status; }
    const int &getCurrentIndex() const { return m_currentIndex; }

private:
    int m_data[29];
    int m_currentIndex;
    int m_124[210];
    int m_status;
    int m_968[10];
};

class CGNavComponent {
public:
    CGNavComponent(int id, unsigned char role);
    virtual ~CGNavComponent();

private:
    int m_4[3];
};

class CGNavRTX : public CGNavRTXBase,
                 public CSGNavRTXStub,
                 public CSGNavAppEventListener,
                 public CGNavComponent {
public:
    CGNavRTX();
    void deselectAll() __asm__("FUN_0815fd40");
    void setSegmentationLevel(const int &level, const int &type) __asm__("FUN_08161e20");
    void sendSegmentation() __asm__("FUN_0816042c");
    void requestSegments() __asm__("FUN_081615a8");

    int setLevel(CHBInputStream &stream) __asm__("FUN_0815d3d4");
    int countSelected() __asm__("FUN_0815d588");
    void onRouteState(const int &state) __asm__("FUN_0815d838");
    void sendRoadSegments() __asm__("FUN_0815d8b4");
    int sendSelection(CMostPayload &stream) __asm__("FUN_0815e038");
    int selectSegment(int direction, int &index, int isForward, int isRemoved) __asm__("FUN_0815f370");
    int selectPrevious(CMostPayload &stream) __asm__("FUN_0815f5c8");
    int selectNext(CMostPayload &stream) __asm__("FUN_0815f72c");
    void requestBackward() __asm__("FUN_0815fa94");
    void updateSelection() __asm__("FUN_0815d5e4");
    int sendSegmentCards() __asm__("FUN_0815d7f4");
    int prepareRoads(CHBInputStream &stream) __asm__("FUN_0815de0c");
    int selectRoadSegment(int direction, int index, int isSelected, int isExcluded) __asm__("FUN_0815eeb4");
    void modifySelection(int direction, int index, int isSelected, int isUnique, int isExcluded) __asm__("FUN_08160eb4");
    void requestPreview(const int &isSelected, const int &isUnique, const int &isExcluded) __asm__("FUN_081612d4");
    void requestNext(const int &isSelected, const int &isUnique, const int &isExcluded) __asm__("FUN_081613c4");
    void requestSegmentationLevelById(const CNavRoadSegmentId &id, const int &type) __asm__("FUN_081624d4");
    virtual void onEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08161aa0");
    void appendRequest(const CNavRequest &request) { m_queue.append(request); }
    int applySegmentation(CHBInputStream &stream) __asm__("FUN_081618d4");
    int prepareSiblings(CHBInputStream &stream) __asm__("FUN_0815dab4");
    int prepareIntersections(CHBInputStream &stream) __asm__("FUN_0815dca4");
    int adjustPosition(CHBInputStream &stream) __asm__("FUN_0815fbbc");
    int startSelection(CMostPayload &payload) __asm__("FUN_0815f04c");
    void requestBoltToIndex(const int &index, const int &isSkipping) __asm__("FUN_08160cfc");
    void skipToSegment(int &index) __asm__("FUN_0815e3d8");
    int updateRanges(const CNavSelectionRange &range) __asm__("FUN_0815f238");
    int onSelectSegment(CHBInputStream &stream) __asm__("FUN_0815f848");
    void requestForward() __asm__("FUN_08160b1c");
    void loadIntersections(int direction, int isSelecting, int index, int isForced) __asm__("FUN_08160920");
    int setStartPosition() __asm__("FUN_0815e2cc");
    int removeSelectionFrom(const int &index) __asm__("FUN_0815e5bc");
    int findCurrentSegment(const CNavRoadSegmentInfos &segments) __asm__("FUN_0815e124");
    void requestClear() __asm__("FUN_0815fd88");
    void requestDeselectAll() __asm__("FUN_0815fe84");
    int onSegmentation(CHBInputStream &stream) __asm__("FUN_08160858");
    void selectRouteMode(const int &mode, const int &isActive) __asm__("FUN_08161a38");
    void requestSegmentationLevel(const int &level, const int &type) __asm__("FUN_08162594");

private:
    CNavRoadCursor m_nextRoads;
    CNavWayCursor m_nextWays;
    CNavSelectionCursor m_selectionCursor;
    CNavRequestQueue m_queue;
    CSGNavAppProxy *m_proxy;
    int m_isMoreAvailable;
    int m_level;
    int m_type;
    unsigned m_1200;
    CNavRoadSegments m_roads;
    CNavWaySegments m_ways;
    CNavRoadSegmentId m_currentId;
    CNavRoadCursor m_road;
    CNavWayCursor m_way;
    CNavRoadRanges m_roadRanges;
    CNavSelectionRanges m_ranges;
    CNavSelection m_selection;
    int m_selectedLength;
    int m_3340;
    int m_3344;
    int m_isUpdatePending;
    int m_isBandFixed;
    int m_3356;
    int m_startPosition;
    int m_3364;
    int m_3368;
    int m_3372;
    int m_isSelecting;
    int m_mode;
};

#endif
