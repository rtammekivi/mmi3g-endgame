/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface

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

struct SRouteProgress {
    int m_0[14];
    SRouteOptions m_options;
    int m_distance;
};

class CRouteCorridor {
public:
    void start() __asm__("FUN_08286c84");
    void reset() __asm__("FUN_08286abc");
    int isComplete() __asm__("FUN_08286d08");

private:
    char m_0[240];
};

class CRouteMatcher {
public:
    int match(CRouteCorridor &corridor) __asm__("FUN_0829dac0");

private:
    char m_0[184];
};

class CRoutePlan {
public:
    int nextStep(int event) __asm__("FUN_082e93ec");
    void advance() __asm__("FUN_082e9504");
    int isInterrupted() __asm__("FUN_082e74dc");

    char m_0[2384];
    CRouteCorridor m_corridor;
    SRouteOptions m_options;
    CRouteMatcher m_matcher;
    SRouteProgress m_progress;
};

class CRoutePlanDriver {
public:
    virtual ~CRoutePlanDriver();
    virtual int drive(CRoutePlan &plan, int event, const int &distance) __asm__("FUN_082f0a38");
    virtual void driver3();
    virtual void driver4();
    virtual int isRepeated(CRoutePlan &plan, int event, const int &distance);

private:
    int load(CRoutePlan &plan, int event, const int &distance) __asm__("FUN_082f0540");
    int evaluate(CRoutePlan &plan) __asm__("FUN_082f0810");
};

int CRoutePlanDriver::drive(CRoutePlan &plan, int event, const int &distance)
{
    int step = plan.nextStep(event);
    switch (step) {
    case 0:
    case 1:
        return step;
    case 2:
        if (plan.m_options.isUnplanned())
            plan.m_corridor.start();
        plan.m_corridor.reset();
        break;
    }
    do {
        plan.m_matcher.match(plan.m_corridor);
        plan.m_progress.m_options = plan.m_options;
        if (!load(plan, event, distance))
            return 0;
        plan.advance();
        if (plan.isInterrupted())
            return 0;
        int result = evaluate(plan);
        if (result != 2)
            return result;
        plan.m_progress.m_distance = distance;
    } while (!isRepeated(plan, event, distance));
    if (!plan.m_corridor.isComplete())
        return 1;
    return 2;
}
