#ifndef SOTWAYPOINTTRACER_H
#define SOTWAYPOINTTRACER_H

#include "SotWayPoint.h"

extern "C" void *memset(void *target, int value, unsigned int size);

struct SNavPoint {
    int m_x;
    int m_y;
    short m_direction;
    unsigned short m_scale;
};

struct SNavPosition {
    SNavPosition() __asm__("FUN_08f3e364");
    SNavPosition &operator=(const SNavPosition &other) __asm__("FUN_08f3e3c8");
    int number() const __asm__("FUN_08f3aafa");
    int isSimulated() const __asm__("FUN_08f42510");
    int isPredicted() const __asm__("FUN_08f3b99c");
    void countUp() __asm__("FUN_08f3aae4");

    int m_longitude;
    int m_latitude;
    int m_direction;
    int m_time;
    int m_segment;
    char m_isReverse;
    SNavPoint m_matched;
    int m_matchedSegment;
    int m_ticks;
    int m_rightTicks;
    int m_leftTicks;
    int m_52;
    short m_country;
    short m_region;
    int m_60;
    short m_heading;
    short m_speed;
    short m_68;
    char m_flags;
    int m_number;
    int m_isSimulated;
    int m_isReversed;
};

struct SotStatistics {
    int m_firstTime;
    int m_lastTime;
    int m_count;
    int m_12;
};

class SotOperatingMode {
public:
    enum { Inactive, Automatic, Equidistant };

    SotOperatingMode() __asm__("FUN_08f37ed8");
    void setTracer(class SotWayPointTracer *tracer) __asm__("FUN_08f35b6a");
    int isAutomatic() const __asm__("FUN_08f35b42");
    int isEquidistant() const __asm__("FUN_08f35b56");
    int mode() const __asm__("FUN_08f35b7a");
    int spacing(int inMetres) const __asm__("FUN_08f37ebc");
    void setInactive() __asm__("FUN_08f37efc");
    void suspend() __asm__("FUN_08f37fd4");
    void resume() __asm__("FUN_08f3800c");
    void setAutomatic() __asm__("FUN_08f37f10");
    void setEquidistant(int spacing) __asm__("FUN_08f37f68");

private:
    SotWayPointTracer *m_tracer;
    int m_mode;
    int m_spacing;
    int m_12;
};

class SotTimeSpan {
public:
    void clear() __asm__("FUN_08f38140");
    void set(int first, int last) __asm__("FUN_08f38158");
    void begin(int time) __asm__("FUN_08f3816e");
    void extend(int time) __asm__("FUN_08f381b8");
    int isSet() const __asm__("FUN_08f411c4");
    int first() const __asm__("FUN_08f411d4");
    int last() const __asm__("FUN_08f411e4");

private:
    int m_first;
    int m_last;
    int m_isSet;
};

struct SotTracerState {
    enum { ListStart = 24248, ListSize = 24004 };

    char m_track[ListStart];
    char m_list[ListSize];
    int m_count;
    SotWayPoint m_last;
    SotWayPoint m_start;
    SotWayPoint m_current;
    int m_minDistance;
    int m_tolerance;
    int m_lengthLimit;
    int m_timeLimit;
    int m_spacing;
    int m_isRecording;
    short m_mode;
};

class SotWayPointMarker {
public:
    SotWayPointMarker(int isActive) __asm__("FUN_08f35b32");
    SotWayPointMarker(const SotWayPointMarker &other);
    void markPosition(const SNavPosition *position, int color) __asm__("FUN_08f3c550");
    void mark(const SNavPosition *position, const char *text, int color) __asm__("FUN_08f3c598");
    void markMatch(const SNavPosition *from, const SNavPosition *to, int color) __asm__("FUN_08f3c63c");
    void markPoint(const SotWayPoint *point, int color) __asm__("FUN_08f3c68c");
    void markText(const SotWayPoint *point, const char *text, int color) __asm__("FUN_08f3c720");
    void markLine(const SotWayPoint *from, const SotWayPoint *to, int color) __asm__("FUN_08f3c818");

private:
    const char *colorName(int color) const __asm__("FUN_08f3c4c0") __attribute__((pure));

    int m_isActive;
};

class SotTrack {
public:
    void init(void *state) __asm__("FUN_08f38058");
    int load(const void *state) __asm__("FUN_08f3806c");
    void save(void *state) const __asm__("FUN_08f38084");

protected:
    SotWayPoint *m_track;
    int m_trackSize;
};

class SotWayPointTracer : public SotTrack {
public:
    enum { LengthLimit = 1, TimeLimit = 2 };

    void init(SotTracerState *state) __asm__("FUN_08f36fc4");
    int load(const SotTracerState *state) __asm__("FUN_08f36dc4");
    void save(SotTracerState *state) const __asm__("FUN_08f35d74");
    void clear() __asm__("FUN_08f35fbc");
    void convertTrack() __asm__("FUN_08f35f6c");
    void clearHistory() __asm__("FUN_08f35c74");
    void resetTrack() __asm__("FUN_08f35b9a");
    void traceWayPoint(const SotWayPoint *point) const __asm__("FUN_08f35ee8");
    void getSizes(int *capacity, int *count, int *trackCount, int *mode, int *spacing) const __asm__("FUN_08f36044");
    void getSwitches(int *isRecording, int *isMarking) const __asm__("FUN_08f360b4");
    int getStatistics(SotStatistics *statistics, int size) __asm__("FUN_08f36148");
    int acceptPosition(const SNavPosition *position) __asm__("FUN_08f362a8");
    void setLimit(int limit, int kind) __asm__("FUN_08f36410");
    int limit(int kind) const __asm__("FUN_08f3643a");
    void toPoint(const SotWayPoint *from, SNavPoint *to) const __asm__("FUN_08f36478");
    void addToTrack(SotWayPoint *point) __asm__("FUN_08f364e8");
    int isFarEnough(const SotWayPoint *point) const __asm__("FUN_08f36588");
    int isSamePlace(const SotWayPoint *left, const SotWayPoint *right) const __asm__("FUN_08f36658");
    int isNear(const SotWayPoint *left, const SotWayPoint *right) const __asm__("FUN_08f365fc");
    int distanceBetween(const SotWayPoint *from, const SotWayPoint *to) const __asm__("FUN_08f3669c");
    int keepAll() __asm__("FUN_08f3f298");
    int reduceByLength() __asm__("FUN_08f3f95c");
    int reduceByTime() __asm__("FUN_08f456f4");
    int isStraight(int first, int last) __asm__("FUN_08f3f2f0");
    void removeBetween(int first, int last, int kind) __asm__("FUN_08f3f7e8");
    void traceInfo() __asm__("FUN_08f3fdd4");
    int countMarked() __asm__("FUN_08f400f4");
    void flushTrack() __asm__("FUN_08f408f8");
    int enterEquidistant(const SotWayPoint *point) __asm__("FUN_08f40a0c");
    int isBendReached() __asm__("FUN_08f36700");
    void closeTrack() __asm__("FUN_08f36a9c");
    void setRecording(int isRecording) __asm__("FUN_08f36d0c");
    int isRecording() const __asm__("FUN_08f411f4");
    void addExamples() __asm__("FUN_08f41128");
    int isMarking() const __asm__("FUN_08f35ba8");
    void setMarking(int isMarking) __asm__("FUN_08f3730e");
    int trackSize() const __asm__("FUN_08f35b8a");
    SotWayPoint *trackPoint(int index) __asm__("FUN_08f38094");
    int setTrackPoint(int index, const SotWayPoint *point) __asm__("FUN_08f380d4");
    int maxDeviation() const __asm__("FUN_08f45918");
    void setMinDistance(int metres) __asm__("FUN_08f372e6");
    void setTolerance(int metres) __asm__("FUN_08f372fc");
    int modeKind() __asm__("FUN_08f37320");
    void setMode(int isActive, int spacing) __asm__("FUN_08f37338");
    int modeSpacing() __asm__("FUN_08f37350");
    void extendRemoved(int time) __asm__("FUN_08f45900");
    int reorganize(int kind) __asm__("FUN_08f3fb00");
    int notify(int kind) __asm__("FUN_08f3fc58");
    void notifyAll() __asm__("FUN_08f35bbc");
    SotWayPoint *createPoint(int *isChanged, int *removedCount) __asm__("FUN_08f404c8");
    void markExtract() __asm__("FUN_08f3fb58");
    void flushPending() __asm__("FUN_08f40cb0");
    void getRange(int *first, int *last) __asm__("FUN_08f40168");
    int publish(int first, int last) __asm__("FUN_08f3fd80");
    int process(const SNavPosition *position) __asm__("FUN_08f40e74");
    SotWayPointList *points() __asm__("FUN_08f3829a");
    SotWayPointList *extract() __asm__("FUN_08f382ac");
    SotOperatingMode &mode() { return m_mode; }
    SotTimeSpan &removedSpan() { return m_removed; }

private:
    void restart()
    {
        SNavPosition position;
        memset(&position, 0, sizeof(position));
        position.m_longitude = m_current.longitude();
        position.m_latitude = m_current.latitude();
        position.m_time = m_current.time();
        process(&position);
    }

    SotWayPointList m_points;
    SotWayPointList m_extract;
    SotOperatingMode m_mode;
    int m_count;
    SotWayPoint m_last;
    int m_minDistance;
    int m_tolerance;
    int m_lengthLimit;
    int m_timeLimit;
    int m_isMarking;
    int m_bendDistance;
    int m_isRecording;
    int m_120;
    SotTimeSpan m_removed;
    SotWayPoint m_start;
    SotWayPoint m_current;
    int m_reduceTime;
    int m_isTimeReduced;
    int m_192;
    int m_acceptTime;
    short m_futureCount;
};

int distanceX(const SNavPoint *from, const SNavPoint *to) __asm__("FUN_0827c670");
int distanceY(const SNavPoint *from, const SNavPoint *to) __asm__("FUN_0827c450");
int squaredDistance(const SNavPoint *from, const SNavPoint *to) __asm__("FUN_08f3c968");
int squareRoot(int value) __asm__("FUN_09382ed8");
int magnitude(int value) __asm__("FUN_08f366e4");

#endif
