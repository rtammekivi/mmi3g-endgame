/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SNavOption {
    int m_0[4];
};

struct SWayPlan {
    int m_0[3];
    SNavOption m_options[27];
};

extern char isAccessChecked __asm__("d_09874999");
extern char isAccessKnown __asm__("d_0987498d");

extern const char s_cartrain[] __asm__("s_094638e4");
extern const char s_ferry[] __asm__("s_094638f0");
extern const char s_border[] __asm__("s_094638f8");
extern const char s_ipd[] __asm__("s_09463900");
extern const char s_toll[] __asm__("s_09463904");
extern const char s_motorway[] __asm__("s_0946390c");
extern const char s_timeDomain[] __asm__("s_09463918");
extern const char s_limitedAccess[] __asm__("s_09463924");
extern const char s_tunnel[] __asm__("s_09463934");
extern const char s_unpaved[] __asm__("s_0946393c");
extern const char s_vignette[] __asm__("s_09463944");
extern const char s_noRoute[] __asm__("s_09463950");
extern const char s_avoided[] __asm__("s_09463960");
extern const char s_excluded[] __asm__("s_09463984");

int isWarningDue(const char *name, unsigned int threshold, const SNavOption *option) __asm__("FUN_082b2c7c");
unsigned int planWarnings(int distance, const SWayPlan *plan) __asm__("FUN_082b2efc");

unsigned int planWarnings(int distance, const SWayPlan *plan)
{
    unsigned int warnings = 0;
    if (isWarningDue(s_cartrain, 16, &plan->m_options[9]))
        warnings = 4;
    if (isWarningDue(s_ferry, 16, &plan->m_options[8]))
        warnings |= 2;
    if (isWarningDue(s_border, 32, &plan->m_options[16]))
        warnings |= 8;
    if (isWarningDue(s_ipd, 32, &plan->m_options[15]))
        warnings |= 16;
    if (isWarningDue(s_toll, 32, &plan->m_options[10]))
        warnings |= 32;
    if (isWarningDue(s_motorway, 32, &plan->m_options[13]))
        warnings |= 64;
    if (isWarningDue(s_timeDomain, 32, &plan->m_options[17]))
        warnings |= 128;
    if ((!isAccessChecked || !isAccessKnown) && isWarningDue(s_limitedAccess, 16, &plan->m_options[18]))
        warnings |= 4096;
    if (isWarningDue(s_tunnel, 32, &plan->m_options[14]))
        warnings |= 256;
    if (isWarningDue(s_unpaved, 32, &plan->m_options[12]))
        warnings |= 512;
    if (isWarningDue(s_vignette, 32, &plan->m_options[11]))
        warnings |= 1024;
    if (isWarningDue(s_noRoute, 32, &plan->m_options[19]))
        warnings |= 2048;
    if (isWarningDue(s_avoided, 32, &plan->m_options[24]))
        warnings |= 0x40000000;
    if (isWarningDue(s_excluded, 64, &plan->m_options[25]))
        warnings |= 0x80000000;
    return warnings;
}
