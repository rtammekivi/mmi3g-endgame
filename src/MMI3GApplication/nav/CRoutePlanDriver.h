#ifndef CROUTEPLANDRIVER_H
#define CROUTEPLANDRIVER_H

#pragma interface

class CRouteTrace {
public:
    void print(const char *format, ...) __asm__("FUN_08e832b0");
};

extern CRouteTrace routeTrace __asm__("d_09cb7b44");

struct SRouteFlags {
    bool isUnplanned() const { return !m_isPlanned; }

    unsigned char m_isPlanned : 1;
    unsigned char m_rest : 7;
};

union SRouteOptions {
    bool isUnplanned() const { return m_flags.isUnplanned(); }

    SRouteFlags m_flags;
    unsigned m_value;
};

struct SRouteStep {
    int m_0;
    SRouteOptions m_options;
};

struct SRouteProgress {
    int m_0;
    SRouteOptions m_options;
    int m_distance;
};

struct SRouteLaneArrow {
    void add(int arrow) __asm__("FUN_082ef8cc");

    char m_arrow;
};

struct SRouteLane {
    enum State {
        UNKNOWN = 0,
        FORBIDDEN = 1,
        ALTERNATIVE = 2,
        RECOMMENDED = 3
    };
    enum Flag { CLOSED = 0x8000 };

    int hasFlag(int flag) const { return m_flags & flag; }

    int m_flags;
    int m_state;
    SRouteLaneArrow m_arrow;
};

class CRouteLaneList {
public:
    unsigned size() const __asm__("FUN_08286a0c");
};

typedef int (*FRouteLaneTest)(const SRouteLane &lane);

int isRecommendedLane(const SRouteLane &lane) __asm__("FUN_08287034");
int isAlternativeLane(const SRouteLane &lane) __asm__("FUN_08287048");
int isConnectedLane(const SRouteLane &lane) __asm__("FUN_0828705c");

class CRouteCorridor {
public:
    void start() __asm__("FUN_08286c84");
    void clearStates() __asm__("FUN_08286bf4");
    void reset() __asm__("FUN_08286abc");
    int isComplete() __asm__("FUN_08286d08");
    int isActive() const __asm__("FUN_08286cf0");
    int count(FRouteLaneTest test) const __asm__("FUN_08286bdc");
    CRouteLaneList &lanes() __asm__("FUN_082e72de");
    SRouteLane &lane(int index) __asm__("FUN_082e72f0");
    unsigned laneCount() { return lanes().size(); }

private:
    char m_0[236];
};

class CRouteMatcher : public CRouteCorridor {
public:
    int match(CRouteCorridor &corridor) __asm__("FUN_0829dac0");
};

struct SLaneConnection {
    unsigned vector() const __asm__("FUN_082bc1dc");

    int m_vector;
    char m_isReverse;
    unsigned char m_lane;
};

class CLaneConnections {
public:
    unsigned size() const __asm__("FUN_082bc3f0");
    SLaneConnection &at(unsigned index) __asm__("FUN_082bc3c4");
};

class CDatabaseLane {
public:
    CLaneConnections &connections() __asm__("FUN_082e72cc");
    int isBlocked() const __asm__("FUN_082e8b74");
};

struct SRouteSpan {
    int m_0[13];
    int m_end;
    int m_start;
};

struct SRouteCross {
    int m_0[799];
    SRouteSpan m_span;
};

struct SRoutePosition {
    int m_0[4];
    SRouteCross *m_cross;
};

class CRoutePlan {
public:
    CRoutePlan();
    ~CRoutePlan();
    int nextStep(int event) __asm__("FUN_082e93ec");
    void advance() __asm__("FUN_082e9504");
    unsigned laneCount() const __asm__("FUN_082e74f8");
    CDatabaseLane &lane(unsigned index) __asm__("FUN_082e8878");
    int isInterrupted() __asm__("FUN_082e74dc");
    int link(CRouteCorridor &corridor, unsigned vector, CRouteCorridor &next) __asm__("FUN_082e91a0");

    char m_0[2364];
    SRoutePosition m_position;
    CRouteCorridor m_corridor;
    SRouteStep m_step;
    CRouteMatcher m_matcher;
    SRouteProgress m_progress;
};

unsigned routeVector(int event, int distance) __asm__("FUN_08298b58");
int isRouteEnd(int event, int distance) __asm__("FUN_0829865c");
int isRouteBranch(int event, int distance) __asm__("FUN_0829869c");
int isRouteTurn(int event, int distance) __asm__("FUN_08298714");

class CRoutePlanDriver {
public:
    virtual ~CRoutePlanDriver();
    virtual int drive(CRoutePlan &plan, int event, int &distance) __asm__("FUN_082f0a38");
    virtual void driver3();
    virtual bool isLoaded(CRoutePlan &plan, int event, int &distance);
    virtual int isRepeated(CRoutePlan &plan, int event, int &distance);

private:
    int load(CRoutePlan &plan, int event, int &distance) __asm__("FUN_082f0540");
    int evaluate(CRoutePlan &plan) __asm__("FUN_082f0810");
    int classify(CRoutePlan &plan) __asm__("FUN_082f0700");
};

class CRouteCrossDriver : public CRoutePlanDriver {
public:
    virtual bool isLoaded(CRoutePlan &plan, int event, int &distance) __asm__("FUN_082f0430");
    virtual int isRepeated(CRoutePlan &plan, int event, int &distance) __asm__("FUN_082f03d8");
};

class CRouteLaneDriver : public CRoutePlanDriver {
public:
    virtual bool isLoaded(CRoutePlan &plan, int event, int &distance) __asm__("FUN_082f0680");
    virtual int isRepeated(CRoutePlan &plan, int event, int &distance) __asm__("FUN_082f05c4");
};

#endif
