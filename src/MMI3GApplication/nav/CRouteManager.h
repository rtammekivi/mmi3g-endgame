#ifndef CROUTEMANAGER_H
#define CROUTEMANAGER_H

#pragma interface

#include "CObjectPool.h"
#include "CRouteSegment.h"

extern CNavLog routeLogInfo __asm__("d_09b0dac8");
extern CNavLog routeLogWarning __asm__("d_09b0dad8");
extern CNavLog routeLogError __asm__("d_09b0dae8");
void logMessage(CNavLog &log, const char *format, ...) __asm__("FUN_08e832b0");

class CNavMarkLog {
public:
    void mark(const char *text) __asm__("FUN_08e89ac0");
};
extern CNavMarkLog *const navMarkLog __asm__("d_09874e68");

struct SMostStringList;
typedef CObjectPool<SMostStringList, 1> CMostStringListPool;

class CRouteList {
public:
    virtual ~CRouteList();
    virtual void release();
    virtual void v3();
    virtual void setStatus(int status);
    virtual void reset();
    int count() const __asm__("FUN_081fd184");
    int append(int kind, unsigned distance) __asm__("FUN_08204414");
    void finish() __asm__("FUN_08207488");
    int addRoute(class CRoute *route, int parent) __asm__("FUN_082056d0");
    int addSegment(const CRouteSegment *segment, int parent, int distance, int time) __asm__("FUN_08205aa8");
};

class CRouteDescription {
public:
    int isChecked() const __asm__("FUN_081fd09a");
    int target() const __asm__("FUN_081fd05a");
    int alternative() const __asm__("FUN_081fd04a");
    int index() const __asm__("FUN_081fd06a");
    int distance() const __asm__("FUN_081fd07a");
    int isActive() const __asm__("FUN_081fd08a");
    int destinationTime() const __asm__("FUN_08229134");
    int destination(struct SRouteName *to, struct SRouteName *from, int *distance, int *time) const __asm__("FUN_08228fb8");

private:
    int m_0[52];
};

class CRoute {
public:
    virtual ~CRoute();
    virtual int v2();
    virtual int handle();
    virtual int distance();
    virtual int time();
    int isValid() const __asm__("FUN_08217baa");
    const CRouteSegment *segment() const __asm__("FUN_081fd2f0");
    int distanceToEnd() const __asm__("FUN_08214868");
    CRouteDescription *description() __asm__("FUN_08214880");

private:
    int m_4[4216];
};

class CNavRequester;
struct SNavOrderKey {
    int m_orderNumber;
    int m_deviceId;
};

class CRouteReporter {
public:
    int startDeviation(int distance, int time) __asm__("FUN_082085d8");
    int isIdle(int kind) __asm__("FUN_08208660");
    int work(class CRouteManager *manager) __asm__("FUN_0820923c");
    void sendStrings(CNavRequester *client, const SNavOrderKey &order, SMostStringList *list, int type) __asm__("FUN_08208bd0");
    void sendSectionEntered(CNavRequester *client, const SNavOrderKey &order, int handle, int distance, int time)
        __asm__("FUN_08208da4");
    void sendAcknowledge(CNavRequester *client, int handle) __asm__("FUN_08208c88");
    void sendChange(int handle, int first, int count) __asm__("FUN_08208e00");
    void sendInfoChange(int handle, int change, int count, int index) __asm__("FUN_08208c48");
};

class CRouteDatabaseJob {
public:
    int prepare(unsigned char target, int alternative, unsigned char first, unsigned char last) __asm__("FUN_0820ba40");

private:
    int m_0[35];
};

class CRouteScoutJob {
public:
    int prepare(int kind, int a, int b, unsigned char target, int mode) __asm__("FUN_08209d80");
    int prepareRemaining(int kind, int mode, int handle, int reason, int index, int last, int time, const struct SRouteName *to,
                         const struct SRouteName *from) __asm__("FUN_0820a9d0");

private:
    int m_0[94];
};

class CRouteCalculation {
public:
    int isActive() const __asm__("FUN_0820abd8");
    void stop() __asm__("FUN_0820aca0");
    void cancel() __asm__("FUN_0820aea0");
    void start() __asm__("FUN_0820afc4");

    virtual ~CRouteCalculation();
    CRouteDatabaseJob *m_database;
    class CRouteScoutJob *m_scout;
    int m_12[4];
    CRouteDatabaseJob m_databaseJob;
    CRouteScoutJob m_scoutJob;
};

class CRoutePreview : public CRouteCalculation {
public:
    CRoutePreview(class CRouteManager *manager);

private:
    int m_544;
};

class CRouteDeviation : public CRouteCalculation {
public:
    CRouteDeviation(class CRouteManager *manager);

private:
    int m_544;
};

class CRouteRemaining : public CRouteCalculation {
public:
    CRouteRemaining(class CRouteManager *manager);
};

class CRouteCalcTask : public CRouteCalculation {
};

class CRouteWatcher {
public:
    virtual ~CRouteWatcher();
    CRouteWatcher(class CRouteManager *manager);

private:
    class CRouteManager *m_manager;
};

struct CRouteJobRef {
    CRouteJobRef(CRouteCalcTask *task);

    CRouteCalcTask *m_task;
};

class CRouteJob {
public:
    CRouteJob(CRouteJob &other);
    CRouteJob(CRouteJobRef ref);
    ~CRouteJob();
    int isEmpty() const __asm__("FUN_081fd5c8");
    CRouteCalcTask *get() const __asm__("FUN_081fd5dc");
    void reset(CRouteCalcTask *task) __asm__("FUN_081fd4cc");
    CRouteJob(CRouteCalcTask *task);
    CRouteCalcTask *release() __asm__("FUN_081ffe3c");
    operator CRouteJobRef();
    CRouteJob &operator=(CRouteJob &other);
    CRouteJob &operator=(CRouteJobRef ref);

private:
    CRouteCalcTask *m_task;
};

class CRouteJobQueue {
public:
    CRouteJob exchange(CRouteJob job) __asm__("FUN_082028e8");
    CRouteJobQueue(class CRouteManager *manager);

private:
    int m_0[9];
};

class CRouteBase {
public:
    virtual ~CRouteBase();
    int time() const __asm__("FUN_08214c52");
    const CRouteSegment *segment() const __asm__("FUN_081fd2f0");

private:
    int m_4[16];
};

class CDeviatedRoute {
public:
    ~CDeviatedRoute();

private:
    int m_0[2624];
};

class CRouteBlocks {
public:
    ~CRouteBlocks();

private:
    int m_0[303];
};

class CRouteHistory {
public:
    ~CRouteHistory();

private:
    int m_0[17];
};

class CRouteTrails {
public:
    ~CRouteTrails();

private:
    int m_0[1094];
};

class CDeviationFlags {
public:
    CDeviationFlags();
    void operator=(const unsigned short &value) __asm__("FUN_081fdbb2");
    int isSet(unsigned short mask) const __asm__("FUN_081fdbc4");

private:
    unsigned short m_value;
};

enum { ROUTE_ACTIVE = 1 };

class CRouteContainer : public CRouteBase {
public:
    virtual ~CRouteContainer();
    CRoute *route(int kind) __asm__("FUN_0821817c");
    CRoute *findRoute(const CRouteSegment &segment) __asm__("FUN_08217bbc");
    CRoute *subRoute(int target, int index) __asm__("FUN_08218228");
    int addRoutes(int kind, int parent, CRouteList *list, int isActive) __asm__("FUN_0821828c");
    int removeSegment(const CRouteSegment &segment) __asm__("FUN_08218bec");
    int clear(int kind) __asm__("FUN_08218c60");
    int blockAhead(const CDeviationFlags &flags, int kind, int distance) __asm__("FUN_0821886c");
    int blockSegment(const CDeviationFlags &flags, const CRouteSegment &segment) __asm__("FUN_082188bc");
    int blockDistance(const CDeviationFlags &flags, const CRouteSegment &segment, int start, int length) __asm__("FUN_082189b0");
    int blockFromTo(const CDeviationFlags &flags, const CRouteSegment &from, const CRouteSegment &to) __asm__("FUN_08218a5c");
    void storeTrailInfo(const CRouteSegment &segment, const class CTrailData &data) __asm__("FUN_08218728");
    int hasChanges() __asm__("FUN_08217dd0");
    int hasTimeout() __asm__("FUN_08218e98");
    void sendChanges() __asm__("FUN_08218e00");
    CRouteContainer();
    void restore() __asm__("FUN_08217b80");

    CRoute m_routes[8];
    CDeviatedRoute m_deviatedRoute;
    CRouteBlocks m_blocks;
    CRouteHistory m_history;
    CRouteTrails m_trails;
};

class CTrailData {
public:
    CTrailData(const void *data, unsigned short size);
    const short *size() const __asm__("FUN_081fd174");

private:
    short m_size;
    char m_data[6];
};

class CTrailFile {
public:
    int store(const CTrailData &data) __asm__("FUN_0820cec4");
};

class CTrailDirectory {
public:
    CTrailFile *file(int id) __asm__("FUN_0820ca98");
    int nextId() __asm__("FUN_0820c7f8");
};

CTrailDirectory *trailDirectory() __asm__("FUN_0820c9d8");

class CTrailRoute {
public:
    CTrailRoute(CTrailFile *file);
    ~CTrailRoute();
    const CRouteSegment *segment() const __asm__("FUN_081fd2f0");

private:
    int m_0[19];
};

struct STrailName {
    int m_size;
    char m_text[1];
};

struct STrailMetaInfo {
    int m_0[4];
    int m_size;
    char m_data[1];
};

void *routeCalculator() __asm__("FUN_082015b8");
CRouteReporter *routeReporter() __asm__("FUN_08208448");

struct SRouteEngine {
    int m_0[7];
    void *m_calculator;
    CRouteReporter *m_reporter;
    SRouteEngine();
};

inline SRouteEngine::SRouteEngine() : m_calculator(routeCalculator()), m_reporter(routeReporter())
{
}

extern "C" void *memset(void *target, int value, unsigned size);

struct SReorderDefinition {
    int m_0;
    SNavOrderKey m_key;
    int m_handle;
    int m_count;
    int m_criterion;
    int m_mode;
    int m_deviation;
    int m_flags;
    int m_jobId;
};

struct SVicinityInput {
    CNavRequester *m_client;
    const SNavOrderKey *m_order;
    SNavOrderKey m_key;
    int m_size;
    char m_data[1];
};

struct SReorderRequest {
    int m_values[10];
    SReorderRequest() { memset(this, 0, sizeof(*this)); }
};

class CRouteInfoState {
public:
    int first() const __asm__("FUN_081fd194");
    int last() const __asm__("FUN_081fd1a4");
    CRouteInfoState(int value);
    int update(CRoute *route) __asm__("FUN_082026dc");

private:
    int m_0[3];
};

extern "C" void *memset(void *target, int value, unsigned size);

struct SRouteTimes {
    int m_first;
    int m_second;
};

class CNonHriState {
public:
    CNonHriState();
    int count() const __asm__("FUN_081fd274");
    int index() const __asm__("FUN_081fd284");
    int lastTarget() const __asm__("FUN_081fd294");
    int lastIndex() const __asm__("FUN_081fd2a4");
    int isComplete() const __asm__("FUN_081fd2b4");
    int hasCount() const __asm__("FUN_081fd2ca");
    void setDistance(int distance) __asm__("FUN_081fd1e4");
    void start(int count, const CRouteSegment *segment) __asm__("FUN_081fd23c");
    void advance(const CRouteSegment *segment) __asm__("FUN_081fd258");

private:
    int m_0[5];
};

class CRouteManager {
public:
    CRouteManager();
    void checkCalculations() __asm__("FUN_081fd5ec");
    int fillDistances(CRouteList *list, unsigned max, unsigned skip, int mode, CNavRequester *client, void *error, unsigned short code)
        __asm__("FUN_081fda30");
    int getDeviationStrings(CNavRequester *client, const SNavOrderKey &order, unsigned max, unsigned skip, int type, int mode,
                            void *error, unsigned short code) __asm__("FUN_081fdab8");
    int getDeviationCalculation(const struct SDeviationRequest &request) __asm__("FUN_081fddec");
    void calcDeviationPreview(const CRouteSegment &segment, int mode, int kind) __asm__("FUN_081fdbdc");
    void calcDeviationInactiveRouteGuidance(const CRouteSegment &segment, int mode, int kind) __asm__("FUN_081fdce4");
    int getRoutes(CNavRequester *client, int parent, CRouteList *list, int isActive) __asm__("FUN_081fe1e4");
    int getRoot(int parent, CRouteList *list) __asm__("FUN_081fe288");
    int getRootNode(const CRouteSegment &segment, int parent, CRouteList *list) __asm__("FUN_081fe300");
    int getNewRouteSectionEntered(CNavRequester *client, const SNavOrderKey &order, int handle) __asm__("FUN_081fe44c");
    int acknowledgeRoute(CNavRequester *client, int handle) __asm__("FUN_081fe578");
    int trailStoreMetaInfo(SRouteSegmentId *target, const STrailMetaInfo &info) __asm__("FUN_081fea60");
    int trailDeleteStart(SRouteSegmentId *target, const SRouteSegmentId &id) __asm__("FUN_081feb6c");
    int storeTrailName(int id, const STrailName &name, SRouteSegmentId *target) __asm__("FUN_081fec14");
    int trailRename(SRouteSegmentId *id, const STrailName &name) __asm__("FUN_081fecb4");
    int getNextDestination(int offset, int *distance) __asm__("FUN_081fee40");
    void checkRouteAfterInterDestination() __asm__("FUN_081fef64");
    int getReorderTripdefinition(CNavRequester *client, const SNavOrderKey *order, const SReorderDefinition &definition)
        __asm__("FUN_081fe65c");
    int getVicinityDescription(const SVicinityInput *input) __asm__("FUN_081fe950");
    struct SRouteSectionList *acquireSectionList(int kind) __asm__("FUN_081ff2bc");
    int checkNonHri(CRoute *route, int *change) __asm__("FUN_081ff440");
    void checkRouteForChanges() __asm__("FUN_081ff740");
    void exchangeJobs() __asm__("FUN_081ffed4");
    int work(unsigned count) __asm__("FUN_081fff44");
    void checkRemaining() __asm__("FUN_081fd70c");

private:
    CRouteContainer m_routes;
    SRouteEngine m_engine;
    CRoutePreview m_preview;
    CRouteDeviation m_deviation;
    CRouteRemaining m_remaining;
    CRouteWatcher m_watcher;
    CRouteJob m_job;
    CRouteJobQueue m_jobs;
    int m_25538;
    int m_2553c;
    int m_25540;
    SReorderRequest m_reorder;
    CRouteInfoState m_infoState;
    int m_isNonHriActive;
    CNonHriState m_nonHri;
};

#endif
