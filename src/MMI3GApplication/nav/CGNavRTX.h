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
    int m_tile;
    int m_segment;
    int m_level;
    int m_offset;
    int m_count;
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

    SNavSegmentRange m_range;
    bool m_isToll;
    int m_firstIndex;
    int m_lastIndex;
    int m_length;
    int m_type;
};

class CNavSegmentCards {
public:
    CNavSegmentCards();
    ~CNavSegmentCards();

private:
    int m_data[23];
};

class CNavRoadSegment {
public:
    CNavRoadSegment();
    ~CNavRoadSegment();

private:
    int m_data[12];
};

class CNavRoadSegments {
public:
    CNavRoadSegment at(int index) const __asm__("FUN_08165428");
    SNavSegmentPosition positionAt(int index) const __asm__("FUN_08164fa8");
    int count() const __asm__("FUN_08164f2c");
    CNavSegmentCards toCards() const __asm__("FUN_081655ec");

private:
    int m_data[12];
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

class CNavWaySegment {
public:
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

class CNavWaySegmentList {
public:
    const CNavWaySegment &at(int index) const __asm__("FUN_08162c94");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[94];
};

class CNavIntersection {
public:
    CNavIntersection();
    ~CNavIntersection();
    CNavIntersection &operator=(const CNavIntersection &other) __asm__("FUN_0833be90");

private:
    int m_data[92];
};

class CNavIntersections {
public:
    const CNavIntersection &operator[](int index) const __asm__("FUN_08162d44");
    const CNavIntersection &last() const __asm__("FUN_08162e0c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[94];
};

class CNavWaySegments {
public:
    CNavSegmentCard card(int index) const __asm__("FUN_08163b44");
    int find(int distance) const __asm__("FUN_08162cd0");
    int lengthAt(int index) const __asm__("FUN_08162d10");
    CNavIntersection firstIntersection() const __asm__("FUN_08162d80");
    CNavIntersection lastIntersection() const __asm__("FUN_08162e24");
    CNavSegmentCard at(int index) const __asm__("FUN_08163c6c");
    int count() const __asm__("FUN_08162b3c");
    void clear() __asm__("FUN_08164134");
    CNavSegmentCards toCards() const __asm__("FUN_08164338");

private:
    CNavWaySegmentList m_segments;
    CNavIntersections m_arrivals;
    CNavIntersections m_departures;
    int m_1140[3];
    bool m_isDrivenLeft;
};

class CNavRoadCursor {
public:
    CNavRoadSegment next() __asm__("FUN_0815e0e4");
    CNavRoadSegment previous() __asm__("FUN_0815e238");
    CNavRoadSegment seek(int index) __asm__("FUN_0815e1f4");
    SNavSegmentPosition position() const __asm__("FUN_0815da58");
    CNavRoadSegmentId segmentId() const __asm__("FUN_0815da08");
    void setIndex(int index) __asm__("FUN_0815df88");
    int index() const __asm__("FUN_0815d3c4");
    int count() const __asm__("FUN_0815da9c");

private:
    CNavRoadSegments *m_segments;
    int m_index;
};

class CNavWayCursor {
public:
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
    int isSelected() const __asm__("FUN_08d65f70");
    int length() const __asm__("FUN_08d65f60");

    int m_data[7];
    int m_first;
    int m_last;
};

class CNavSelectionRanges {
public:
    CNavSelectionRanges(const CNavSelectionRanges &other);
    ~CNavSelectionRanges();
    CNavSelectionRange &operator[](int index) __asm__("FUN_08112224");
    void remove(int first, int last) __asm__("FUN_0815e544");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[18];
};

class CNavSelection {
public:
    CNavSelection();
    ~CNavSelection();

private:
    int m_data[184];
};

class CNavSelectionCursor {
public:
    void setRanges(const CNavSelectionRanges &ranges) __asm__("FUN_0815dff8");

private:
    int m_data[2];
};

class CNavRoadSegmentInfo {
public:
    int m_0;
    int m_isUnnamed;
    int m_8;
    CNavRoadSegmentId m_id;
};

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

class CGNavRTXBase {
public:
    virtual void a0();
    virtual void a1();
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
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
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
    virtual void onSegmentationLevel(const int &result, int level, int type, const int &index);
    virtual void onSegmentSelected(const int &index, const int &result, const int &count);
    virtual void onPosition(const int &index);

    int getStatus() const { return m_status; }

private:
    int m_data[240];
    int m_status;
    int m_968[10];
};

class CGNavRTX : public CGNavRTXBase, public CSGNavRTXStub, public CSGNavAppEventListener {
public:
    void deselectAll() __asm__("FUN_0815fd40");
    void setSegmentationLevel(int level, int type) __asm__("FUN_08161e20");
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
    int setStartPosition() __asm__("FUN_0815e2cc");
    int removeSelectionFrom(const int &index) __asm__("FUN_0815e5bc");
    int findCurrentSegment(const CNavRoadSegmentInfos &segments) __asm__("FUN_0815e124");
    void requestClear() __asm__("FUN_0815fd88");
    void requestDeselectAll() __asm__("FUN_0815fe84");
    int onSegmentation(CHBInputStream &stream) __asm__("FUN_08160858");
    void selectRouteMode(const int &mode, const int &isActive) __asm__("FUN_08161a38");
    void requestSegmentationLevel(int level, int type) __asm__("FUN_08162594");

private:
    int m_1044[4];
    CNavRoadCursor m_nextRoads;
    CNavWayCursor m_nextWays;
    CNavSelectionCursor m_selectionCursor;
    int m_1084[25];
    CSGNavAppProxy *m_proxy;
    int m_isMoreAvailable;
    int m_level;
    int m_type;
    int m_1200;
    CNavRoadSegments m_roads;
    CNavWaySegments m_ways;
    CNavRoadSegmentId m_currentId;
    CNavRoadCursor m_road;
    CNavWayCursor m_way;
    int m_2444[20];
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
