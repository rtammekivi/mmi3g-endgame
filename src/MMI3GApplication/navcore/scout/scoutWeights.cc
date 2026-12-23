/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti */

struct ScoutPenalty {
    int m_pace;
    int m_fixed;
};

struct ScoutState {
    int m_kind;
};

struct ScoutVariant {
    int m_reserved0[2];
    int m_region;
};

enum { MIX_SHORT, MIX_FAST, MIX_CUSTOM = 3 };
enum { START_TURN_NEVER = 4, START_TURN_STRONG = 6, REGION_JAPAN = 2, HIGHEST_PENALTY = 0xfffffff };

extern signed char s_mixKind __asm__("d_09c43f43");
extern unsigned char s_customMix __asm__("d_09c43f44");
extern int s_economy __asm__("d_09c43f64");
extern char s_isMixed __asm__("d_0987498c");
extern char s_isStrongAvoid __asm__("d_09a5b279");
extern const ScoutVariant *s_variant __asm__("d_09874968");
extern const ScoutState *s_state __asm__("d_09c452c4");
extern int s_startNode __asm__("d_09c4251c");

extern ScoutPenalty s_shortPenalty __asm__("d_09c4535c");
extern ScoutPenalty s_middlePenalty __asm__("d_09c45364");
extern ScoutPenalty s_ferryPenalty __asm__("d_09c4536c");
extern ScoutPenalty s_tollPenalty __asm__("d_09c45374");
extern ScoutPenalty s_tunnelPenalty __asm__("d_09c4537c");
extern ScoutPenalty s_motorwayPenalty __asm__("d_09c45384");
extern int s_blockedPenalty __asm__("d_09c4538c");
extern ScoutPenalty s_restrictedPenalty __asm__("d_09c45390");
extern ScoutPenalty s_wrongWayPenalty __asm__("d_09c45398");
extern ScoutPenalty s_trainPenalty __asm__("d_09c453a0");
extern ScoutPenalty s_penalties9[3] __asm__("d_09c453a8");
extern ScoutPenalty s_penalties8[3] __asm__("d_09c453c0");
extern ScoutPenalty s_penalties7[3] __asm__("d_09c453d8");
extern ScoutPenalty s_penalties6[3] __asm__("d_09c453f0");
extern ScoutPenalty s_penalties5[3] __asm__("d_09c45408");
extern ScoutPenalty s_penalties4[3] __asm__("d_09c45420");
extern ScoutPenalty s_penalties3[3] __asm__("d_09c45438");
extern ScoutPenalty s_penalties2[3] __asm__("d_09c45450");
extern ScoutPenalty s_penalties1[3] __asm__("d_09c45468");
extern int s_basePenalty __asm__("d_09c45480");
extern int s_nearLimit __asm__("d_09c45484");
extern int s_farLimit __asm__("d_09c45488");
extern int s_searchLimit __asm__("d_09c4548c");
extern int s_searchStep __asm__("d_09c45490");
extern int s_turnPenalty __asm__("d_09c45494");
extern int s_sharpTurnPenalty __asm__("d_09c45498");
extern int s_uTurnPenalty __asm__("d_09c4549c");
extern int s_crossingPenalty __asm__("d_09c454a0");
extern int s_avoidPenalty __asm__("d_09c454a4");
extern short s_isStartTurnFixed __asm__("d_09c454a8");
extern int s_startTurnFar __asm__("d_09c454ac");
extern int s_startTurnNear __asm__("d_09c454b0");
extern int s_startPenalty __asm__("d_09c454b4");
extern int s_paceLimit __asm__("d_09c454b8");
extern int s_paceStep __asm__("d_09c454bc");
extern int s_lowerPace __asm__("d_09c454c0");
extern int s_upperPace __asm__("d_09c454c4");

extern int s_scoutTrace __asm__("d_09bf0114");
extern int s_turnTrace __asm__("d_09c41614");
extern const char s_name[] __asm__("s_09427528");
extern const char s_file[] __asm__("s_09427534");
extern const char s_mix[] __asm__("s_09427590");
extern const char s_strongAvoid[] __asm__("s_0942759c");
extern const char s_startTurn[] __asm__("s_094275b4");

void scoutTrace(int *channel, const char *format, ...) __asm__("FUN_08e832b0");
void scoutFail(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
int scaleTime(int time) __asm__("FUN_0823f514");
int mixCost(int time, int length) __asm__("FUN_0823f4b4");
int connectionTime(int length, unsigned lanes, unsigned roadClass, unsigned speed) __asm__("FUN_082400f4");
int scoutHasHeading(const int *node) __asm__("FUN_0823cb5c");
void scoutInitWeights() __asm__("FUN_0823f57c");

void scoutInitWeights()
{
    scoutTrace(&s_scoutTrace, s_name);
    switch (s_mixKind) {
    case MIX_CUSTOM:
        s_economy = s_customMix;
        break;
    case MIX_FAST:
        s_economy = 205;
        break;
    default:
        scoutFail(0, s_file, 85);
    case MIX_SHORT:
        s_economy = s_isMixed ? 51 : 0;
        break;
    }
    scoutTrace(&s_scoutTrace, s_mix, s_economy);
    s_upperPace = 100;
    s_lowerPace = 100;
    s_paceStep = 200;
    s_paceLimit = 1680;
    s_startPenalty = scaleTime(0);
    s_farLimit = scaleTime(424320);
    s_nearLimit = scaleTime(141420);
    s_basePenalty = mixCost(1200, 0);

    s_penalties1[0].m_pace = scaleTime(300) / 1000;
    s_penalties1[0].m_fixed = s_penalties1[0].m_pace * 1000;
    s_penalties1[1].m_pace = scaleTime(180) / 1000;
    s_penalties1[1].m_fixed = s_penalties1[1].m_pace * 1000;
    s_penalties1[2].m_pace = scaleTime(-20) / 1000;
    s_penalties1[2].m_fixed = scaleTime(0);

    s_penalties2[0].m_pace = scaleTime(900) / 1000;
    s_penalties2[0].m_fixed = scaleTime(7200);
    s_penalties2[1].m_pace = scaleTime(300) / 1000;
    s_penalties2[1].m_fixed = scaleTime(900);
    s_penalties2[2].m_pace = scaleTime(-40) / 1000;
    s_penalties2[2].m_fixed = scaleTime(0);

    s_penalties3[0].m_pace = scaleTime(300) / 1000;
    s_penalties3[0].m_fixed = s_penalties3[0].m_pace * 1000;
    s_penalties3[1].m_pace = scaleTime(180) / 1000;
    s_penalties3[1].m_fixed = s_penalties3[1].m_pace * 1000;
    s_penalties3[2].m_pace = scaleTime(0);
    s_penalties3[2].m_fixed = scaleTime(0);

    s_penalties4[0].m_pace = scaleTime(300) / 1000;
    s_penalties4[0].m_fixed = s_penalties4[0].m_pace * 1000;
    s_penalties4[1].m_pace = scaleTime(180) / 1000;
    s_penalties4[1].m_fixed = s_penalties4[1].m_pace * 1000;
    s_penalties4[2].m_pace = scaleTime(0);
    s_penalties4[2].m_fixed = scaleTime(0);

    s_penalties5[0].m_pace = scaleTime(0);
    s_penalties5[0].m_fixed = scaleTime(7200);
    s_penalties5[1].m_pace = scaleTime(0);
    s_penalties5[1].m_fixed = scaleTime(1800);
    s_penalties5[2].m_pace = scaleTime(0);
    s_penalties5[2].m_fixed = scaleTime(0);

    s_penalties6[0].m_pace = scaleTime(900) / 1000;
    s_penalties6[0].m_fixed = scaleTime(7200);
    s_penalties6[1].m_pace = scaleTime(0);
    s_penalties6[1].m_fixed = scaleTime(0);
    s_penalties6[2].m_pace = scaleTime(0);
    s_penalties6[2].m_fixed = scaleTime(0);

    s_penalties7[0].m_pace = scaleTime(900) / 1000;
    s_penalties7[0].m_fixed = scaleTime(7200);
    s_penalties7[1].m_pace = scaleTime(0);
    s_penalties7[1].m_fixed = scaleTime(1800);
    s_penalties7[2].m_pace = scaleTime(0);
    s_penalties7[2].m_fixed = scaleTime(0);

    s_penalties8[0].m_pace = scaleTime(900) / 1000;
    s_penalties8[0].m_fixed = scaleTime(7200);
    s_penalties8[1].m_pace = scaleTime(900) / 1000;
    s_penalties8[1].m_fixed = scaleTime(900);
    s_penalties8[2].m_pace = scaleTime(-60) / 1000;
    s_penalties8[2].m_fixed = scaleTime(0);

    s_penalties9[0].m_pace = scaleTime(900) / 1000;
    s_penalties9[0].m_fixed = scaleTime(7200);
    s_penalties9[1].m_pace = scaleTime(900) / 1000;
    s_penalties9[1].m_fixed = scaleTime(900);
    s_penalties9[2].m_pace = scaleTime(0);
    s_penalties9[2].m_fixed = scaleTime(0);

    s_middlePenalty.m_pace = (s_penalties1[0].m_pace + s_penalties1[1].m_pace) / 2;
    s_middlePenalty.m_fixed = (s_penalties1[0].m_fixed + s_penalties1[1].m_fixed) / 2;
    s_shortPenalty.m_pace = connectionTime(1, 4, 1, 1);
    s_shortPenalty.m_fixed = s_shortPenalty.m_pace * 2000;
    s_ferryPenalty.m_pace = scaleTime(3600) / 1000;
    s_ferryPenalty.m_fixed = scaleTime(7200) * 3 / 2;
    s_tollPenalty.m_pace = scaleTime(900) / 1000;
    s_tollPenalty.m_fixed = s_ferryPenalty.m_fixed * 3 / 2;
    s_tunnelPenalty.m_pace = scaleTime(900) / 1000;
    s_tunnelPenalty.m_fixed = s_tollPenalty.m_fixed * 3 / 2;
    s_motorwayPenalty.m_pace = scaleTime(3600) / 1000;
    s_motorwayPenalty.m_fixed = s_tunnelPenalty.m_fixed * 3 / 2;
    s_blockedPenalty = s_motorwayPenalty.m_fixed * 3 / 2;
    s_restrictedPenalty.m_pace = scaleTime(900) / 1000;
    s_restrictedPenalty.m_fixed = s_blockedPenalty * 3 / 2;
    s_wrongWayPenalty.m_pace = scaleTime(3600) / 1000;
    s_wrongWayPenalty.m_fixed = s_restrictedPenalty.m_fixed * 3 / 2;
    s_trainPenalty.m_pace = scaleTime(3600) / 1000;
    s_trainPenalty.m_fixed = s_wrongWayPenalty.m_fixed * 3 / 2;
    if (s_trainPenalty.m_fixed > HIGHEST_PENALTY)
        scoutFail(0, s_file, 241);

    s_turnPenalty = scaleTime(70);
    s_searchStep = 500;
    s_searchLimit = 200000;
    scoutTrace(&s_turnTrace, s_strongAvoid, s_isStrongAvoid != 0);
    s_crossingPenalty = s_variant->m_region == REGION_JAPAN ? mixCost(30, 60) : mixCost(70, 200);
    s_sharpTurnPenalty = mixCost(70, 280);
    s_uTurnPenalty = mixCost(900, 4500);
    if (s_isStrongAvoid)
        s_avoidPenalty = mixCost(200, 400);
    else
        s_avoidPenalty = mixCost(70, 140);

    scoutTrace(&s_turnTrace, s_startTurn, s_state->m_kind);
    int kind;
    if (scoutHasHeading(&s_startNode))
        kind = START_TURN_NEVER;
    else
        kind = s_state->m_kind;
    switch (kind) {
    case START_TURN_NEVER:
        if (s_isStrongAvoid) {
            s_startTurnNear = mixCost(270, 1050);
            s_startTurnFar = mixCost(350, 1400);
        } else {
            s_startTurnNear = mixCost(175, 700);
            s_startTurnFar = mixCost(350, 1400);
        }
        s_isStartTurnFixed = 1;
        break;
    case START_TURN_STRONG:
        s_startTurnFar = s_startTurnNear = mixCost(2880, 15000);
        s_isStartTurnFixed = 1;
        break;
    default:
        if (s_isStrongAvoid) {
            s_startTurnNear = mixCost(180, 360);
            s_startTurnFar = mixCost(350, 1400);
        } else {
            s_startTurnNear = mixCost(60, 120);
            s_startTurnFar = mixCost(350, 1400);
        }
        s_isStartTurnFixed = 0;
        break;
    }
}
