/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SNavOption {
    int m_0;
    unsigned char m_violation;
    char m_5[11];
};

struct SWayPlan {
    int m_0[3];
    SNavOption m_options[27];
};

struct SProfile {
    char m_0[7];
    signed char m_avoided[9];
};

class CRouteOption;

SProfile *profileData(const CRouteOption *option) __asm__("FUN_0829b24c");
int describeOption(int isUsed, int setting, SNavOption *option) __asm__("FUN_082b2c2c");
int isOffroadShown() __asm__("FUN_082b458c");
void describePlan(const unsigned int *flags, const CRouteOption *option, SWayPlan *plan) __asm__("FUN_082b2d14");

void describePlan(const unsigned int *flags, const CRouteOption *option, SWayPlan *plan)
{
    plan->m_options[24].m_violation = 3;
    plan->m_options[25].m_violation = 3;
    unsigned int violations = describeOption((*flags >> 6) & 1, profileData(option)->m_avoided[4], &plan->m_options[9]);
    violations |= describeOption((*flags >> 3) & 1, profileData(option)->m_avoided[1], &plan->m_options[8]);
    violations |= describeOption(0, profileData(option)->m_avoided[7], &plan->m_options[16]);
    violations |= describeOption((*flags >> 11) & 1, 0, &plan->m_options[15]);
    violations |= describeOption((*flags >> 4) & 1, profileData(option)->m_avoided[2], &plan->m_options[10]);
    violations |= describeOption((*flags >> 2) & 1, profileData(option)->m_avoided[0], &plan->m_options[13]);
    violations |= describeOption((*flags >> 7) & 1, profileData(option)->m_avoided[8], &plan->m_options[17]);
    violations |= describeOption((*flags >> 12) & 1, 0, &plan->m_options[18]);
    violations |= describeOption((*flags >> 9) & 1, profileData(option)->m_avoided[3], &plan->m_options[14]);
    violations |= describeOption((*flags >> 10) & 1, profileData(option)->m_avoided[6], &plan->m_options[12]);
    violations |= describeOption((*flags >> 5) & 1, profileData(option)->m_avoided[5], &plan->m_options[11]);
    violations |= describeOption(isOffroadShown(), 0, &plan->m_options[19]);
    if ((violations >> 5) & 1)
        plan->m_options[24].m_violation = 32;
    if ((violations >> 6) & 1)
        plan->m_options[25].m_violation = 64;
}
