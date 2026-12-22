/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SNavOption {
    int m_0;
    unsigned char m_violation;
    char m_5[3];
    int m_warned;
    int m_pending;
};

struct SRouteBasket {
    int m_0;
    int m_state;
};

extern SRouteBasket jamBasket __asm__("d_09cb7e54");
extern signed char isInitialized __asm__("d_09cb88be");
extern signed char previousDynapsLevel __asm__("d_09cb7e18");
extern int dynapsStart __asm__("d_09cb7e14");

extern const char s_cleared[] __asm__("s_094637fc");
extern const char s_alreadyWarned[] __asm__("s_09463824");
extern const char s_warn[] __asm__("s_09463870");
extern const char s_noWarning[] __asm__("s_094638a8");
extern const char s_init[] __asm__("s_094631ec");
extern const char s_default[] __asm__("s_094631f4");
extern const char s_restart[] __asm__("s_094631fc");
extern const char s_readFailed[] __asm__("s_09463288");

struct SProfile {
    signed char m_kind;
    char m_1[3];
    signed char m_dynaps;
};

int isJamInputPending() __asm__("FUN_082acdd0");
int readJamBasket(SRouteBasket *basket) __asm__("FUN_082acd8c");
void *currentProfile() __asm__("FUN_0829b208");
SProfile *profileData(void *profile) __asm__("FUN_0829b24c");
void resetDynaps() __asm__("FUN_082b1968");
void setDynaps(const char *cause, int level) __asm__("FUN_082b1e10");
void setDynapsActive(int active) __asm__("FUN_082b1908");
void setDynapsTimer(int active) __asm__("FUN_082b1938");

void initDynaps(unsigned int level) __asm__("FUN_082b1e7c");
int zf_test_zf_new_input(int *distance, signed char *lane) __asm__("FUN_082b20b4");
int updateViolation(int violated, int kind, SNavOption *option) __asm__("FUN_082b2c2c");
int isWarningDue(const char *name, unsigned int threshold, SNavOption *option) __asm__("FUN_082b2c7c");
int profileKind() __asm__("FUN_082b9460");

void initDynaps(unsigned int level)
{
    resetDynaps();
    if (isInitialized) {
        if (level <= 2)
            setDynaps(s_init, (signed char)level);
        else
            setDynaps(s_default, profileData(currentProfile())->m_dynaps);
    } else {
        setDynaps(s_restart, profileData(currentProfile())->m_dynaps);
    }
    setDynapsActive(0);
    previousDynapsLevel = 0;
    setDynapsTimer(0);
    dynapsStart = 0;
}

int zf_test_zf_new_input(int *distance, signed char *lane)
{
    int input = -1;
    if (isJamInputPending()) {
        if (readJamBasket(&jamBasket) < 0) {
            rgTrace(&traceSpeech, s_readFailed);
        } else {
            switch (jamBasket.m_state) {
            default:
                input = 0;
                break;
            case 100:
            case 105:
                input = 1;
                break;
            case 200:
            case 205:
                input = 2;
                break;
            }
            if (input) {
                if (distance)
                    *distance = 0;
                if (lane)
                    *lane = -1;
            }
        }
    }
    return input;
}

int updateViolation(int violated, int kind, SNavOption *option)
{
    int violation = 3;
    if (option) {
        if (violated) {
            violation = 16;
            if (kind == 2)
                violation = 32;
            else if (kind == 1)
                violation = 64;
        }
        option->m_pending = 0;
        if (violation != 3 && violation > option->m_violation)
            option->m_pending = 1;
        option->m_violation = violation;
        return violation;
    }
    return 3;
}

int isWarningDue(const char *name, unsigned int threshold, SNavOption *option)
{
    if (option->m_violation == 3) {
        if (option->m_warned)
            rgTrace(&traceInfo, s_cleared, name);
        option->m_warned = 0;
    } else if (option->m_violation >= threshold) {
        if (option->m_warned) {
            rgTrace(&traceInfo, s_alreadyWarned, name, option->m_violation, threshold);
            return 0;
        } else {
            rgTrace(&traceInfo, s_warn, name, option->m_violation, threshold);
            option->m_warned = 1;
            return 1;
        }
    } else {
        rgTrace(&traceInfo, s_noWarning, name, option->m_violation, threshold);
    }
    return 0;
}

int profileKind()
{
    switch (profileData(currentProfile())->m_kind) {
    case 1:
        return 0;
    case 3:
        return 0;
    case 0:
        return 1;
    case 2:
        return 2;
    default:
        return 0;
    }
}
