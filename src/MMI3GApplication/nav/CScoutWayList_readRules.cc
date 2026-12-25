/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CScoutOptionC1EiP10IScoutRule10ScoutLimit=0x0823a8c0 */
#pragma interface
#include "scoutError.h"

extern const char s_wayListError[] __asm__("s_094270d4");

enum { RULE_REQUIRED = 1, RULE_AVOIDED, RULE_ALLOWED };
enum { VIEWPOINT_IGNORED = 5, VIEWPOINT_NEAR = 7, VIEWPOINT_FAR };

class IScoutRule {
public:
    virtual ~IScoutRule();
};

struct ScoutLimit {
    int m_minimum;
    int m_maximum;
};

class CScoutOption {
public:
    CScoutOption(int id, IScoutRule *rule, ScoutLimit limit);

    CScoutOption &operator=(const CScoutOption &other)
    {
        m_id = other.m_id;
        m_rule = other.m_rule;
        m_limit = other.m_limit;
        return *this;
    }

private:
    int m_id;
    IScoutRule *m_rule;
    ScoutLimit m_limit;
};

struct ScoutSettings {
    char m_0[7];
    char m_motorway;
    char m_ferry;
    char m_toll;
    char m_tunnel;
    char m_carTrain;
    char m_seasonal;
    char m_unpaved;
    char m_closed;
    char m_viewpoint;
    char m_viewpointRange;
    char m_snow;
};

class CScoutWayList {
public:
    void readRules(const ScoutSettings *settings) __asm__("FUN_0823a954");

private:
    int m_mode;
    int m_state;
    CScoutOption m_options[16];
    int m_count;
    int m_minimum;
    int m_maximum;
    short m_flags;
};

extern IScoutRule *motorwayRule __asm__("d_09a32abc");
extern IScoutRule *ferryRule __asm__("d_09a32ab8");
extern IScoutRule *carTrainRule __asm__("d_09a32ab4");
extern IScoutRule *tunnelRule __asm__("d_09a32ab0");
extern IScoutRule *tollRule __asm__("d_09a32aac");
extern IScoutRule *seasonalRule __asm__("d_09a32aa0");
extern IScoutRule *unpavedRule __asm__("d_09a32aa8");
extern IScoutRule *snowRule __asm__("d_09a32aa4");
extern IScoutRule *closedRule __asm__("d_09a32a9c");
extern IScoutRule *viewpointRule __asm__("d_09a32a98");
extern short scoutRuleCount __asm__("d_09c41d04");
extern ScoutLimit s_penalties9[3] __asm__("d_09c453a8");
extern ScoutLimit s_penalties8[3] __asm__("d_09c453c0");
extern ScoutLimit s_penalties7[3] __asm__("d_09c453d8");
extern ScoutLimit s_penalties6[3] __asm__("d_09c453f0");
extern ScoutLimit s_penalties5[3] __asm__("d_09c45408");
extern ScoutLimit s_penalties4[3] __asm__("d_09c45420");
extern ScoutLimit s_penalties3[3] __asm__("d_09c45438");
extern ScoutLimit s_penalties2[3] __asm__("d_09c45450");
extern ScoutLimit s_penalties1[3] __asm__("d_09c45468");

void setViewpointRange(IScoutRule *rule, int range) __asm__("FUN_0823a8b0");

void CScoutWayList::readRules(const ScoutSettings *settings)
{
    if (!settings) {
        SCOUT_ERROR(s_wayListError, 25, 482);
        return;
    }
    m_mode = 0;
    m_flags = 0;
    m_count = 0;
    int isRequired = 0;
    int isAvoided = 0;
    switch (settings->m_motorway) {
    case RULE_REQUIRED:
        isRequired = 1;
        scoutRuleCount = isRequired;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, motorwayRule, s_penalties1[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, motorwayRule, s_penalties1[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, motorwayRule, s_penalties1[2]);
        break;
    }
    switch (settings->m_ferry) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, ferryRule, s_penalties2[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, ferryRule, s_penalties2[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, ferryRule, s_penalties2[2]);
        break;
    }
    switch (settings->m_carTrain) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, carTrainRule, s_penalties2[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, carTrainRule, s_penalties2[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, carTrainRule, s_penalties2[2]);
        break;
    }
    switch (settings->m_tunnel) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, tunnelRule, s_penalties9[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, tunnelRule, s_penalties9[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, tunnelRule, s_penalties9[2]);
        break;
    }
    switch (settings->m_toll) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, tollRule, s_penalties3[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, tollRule, s_penalties3[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, tollRule, s_penalties3[2]);
        break;
    }
    switch (settings->m_seasonal) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, seasonalRule, s_penalties4[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, seasonalRule, s_penalties4[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, seasonalRule, s_penalties4[2]);
        break;
    }
    switch (settings->m_unpaved) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, unpavedRule, s_penalties7[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, unpavedRule, s_penalties7[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, unpavedRule, s_penalties7[2]);
        break;
    }
    switch (settings->m_snow) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, snowRule, s_penalties8[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, snowRule, s_penalties8[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, snowRule, s_penalties8[2]);
        break;
    }
    switch (settings->m_closed) {
    case RULE_REQUIRED:
        isRequired = 1;
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, closedRule, s_penalties5[0]);
        break;
    case RULE_AVOIDED:
        isAvoided = 1;
        m_options[m_count++] = CScoutOption(RULE_AVOIDED, closedRule, s_penalties5[1]);
        break;
    case RULE_ALLOWED:
        m_options[m_count++] = CScoutOption(RULE_ALLOWED, closedRule, s_penalties5[2]);
        break;
    }
    if (settings->m_viewpoint != VIEWPOINT_IGNORED) {
        m_options[m_count++] = CScoutOption(RULE_REQUIRED, viewpointRule, s_penalties6[0]);
        switch (settings->m_viewpointRange) {
        case VIEWPOINT_NEAR:
            setViewpointRange(viewpointRule, 1);
            break;
        case VIEWPOINT_FAR:
            setViewpointRange(viewpointRule, 2);
            break;
        default:
            setViewpointRange(viewpointRule, 0);
            break;
        }
    }
    if (isRequired)
        m_state = 1;
    else if (isAvoided)
        m_state = 2;
    else
        m_state = 0;
}
